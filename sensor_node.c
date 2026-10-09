#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "controller.h"
#include "tdma_frame.h"
#include "helper.h"
#include "config.h"
#include "contiki.h"
#include "net/netstack.h"
#include "net/nullnet/nullnet.h"
#include "lib/random.h"
#include "sensor_node.h"



#define DATA_SLOT_COUNT (2 * NUMBER_OF_NODES)
#define FRAME_SLOT_COUNT (DATA_SLOT_COUNT + 1)
#define PACKET_WIRE_SIZE (sizeof(float) + 2 * sizeof(uint8_t))
#define SCHEDULE_WIRE_SIZE (sizeof(float) + DATA_SLOT_COUNT * sizeof(uint8_t))
#define SLOT_TICKS ((clock_time_t)(((uint32_t)TRANSMISSION_SLOT_DURATION * CLOCK_SECOND) / 1000))

/* The queue and schedule own their storage; neither needs heap allocation. */
static data_packets_t packet_queue[MAX_PACKETS_QUEUE];
static unsigned packet_count = 0;
static uint8_t node_ordering[DATA_SLOT_COUNT];
static tdma_frame_t frame = { 0.0f, node_ordering };
static struct etimer generation_timer;
static struct etimer transmission_timer;
static linkaddr_t controller_addr;
static clock_time_t frame_start;
static bool schedule_received = false;
static bool schedule_updated = false;

static uint8_t *convert_to_uint8_array(const data_packets_t *packet);
static void sensor_node_transmit_packet(void);

PROCESS(sensor_node_process, "Sensor Node Process");
PROCESS(sensor_node_transmit_process, "Sensor Node transmit Process");
AUTOSTART_PROCESSES(&sensor_node_process, &sensor_node_transmit_process);

PROCESS_THREAD(sensor_node_process, ev, data) {

    PROCESS_BEGIN();

    while(1) {
        etimer_set(&generation_timer, 
            ( 1 + random_rand() % 10)*CLOCK_SECOND); //set the timer to a random value between 1 and 10 seconds
        
        PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&generation_timer)); //wait for the timer to expire

        if (!sensor_node_create_packet((float)(random_rand() % 100))) {
            printf("Sensor queue full\n");
        } //create a new packet with random sensor data
    }

    PROCESS_END();
}




PROCESS_THREAD(sensor_node_transmit_process, ev, data) {
    static clock_time_t elapsed;
    static unsigned slot_index;

    PROCESS_BEGIN();

    if (SLOT_TICKS == 0 || SENSOR_NODE_ID >= NUMBER_OF_NODES) {
        printf("Error: Invalid slot duration or sensor node ID\n");
        PROCESS_EXIT();
    }

    nullnet_set_input_callback(sensor_node_receive_TDMA_frame);
    PROCESS_WAIT_EVENT_UNTIL(schedule_received);

    while (1) {
        schedule_updated = false;
        elapsed = (clock_time_t)(clock_time() - frame_start);
        slot_index = (elapsed / SLOT_TICKS) % FRAME_SLOT_COUNT;

        /* Slot zero is reserved for the beacon; every owned data slot is used. */
        if (slot_index > 0 && frame.node_ordering[slot_index - 1] == SENSOR_NODE_ID) {
            sensor_node_transmit_packet();
        }

        /* Use the frame reference so send/processing delays do not accumulate. */
        elapsed = (clock_time_t)(clock_time() - frame_start);
        etimer_set(&transmission_timer, SLOT_TICKS - elapsed % SLOT_TICKS);
        PROCESS_WAIT_EVENT_UNTIL(schedule_updated || etimer_expired(&transmission_timer));
        etimer_stop(&transmission_timer);
    }

    PROCESS_END();
}

/*
function that creates the packets that need to be transmitted and adds them to the sensor node's queue
*/
bool sensor_node_create_packet(float sensor_data) {
    if (packet_count >= MAX_PACKETS_QUEUE) {
        return false;
    }

    packet_queue[packet_count].sensor_data = sensor_data;
    packet_queue[packet_count].node_id = SENSOR_NODE_ID;
    packet_queue[packet_count].queue_length = (int)packet_count + 1;
    packet_count++;
    return true;
}

/*
callback function 
*/
static void sensor_node_receive_TDMA_frame(const void *data, uint16_t len, const linkaddr_t *src, const linkaddr_t *dest) {
    const uint8_t *payload = data;
    unsigned i;

    if (data == NULL || src == NULL || dest == NULL || len != SCHEDULE_WIRE_SIZE) {
        printf("Error: Invalid schedule payload\n");
        return;
    }

    /* Learn the controller from the first valid schedule broadcast. */
    if (!linkaddr_cmp(dest, &linkaddr_null) || linkaddr_cmp(src, &linkaddr_node_addr) ||
        linkaddr_cmp(src, &linkaddr_null) ||
        (schedule_received && !linkaddr_cmp(src, &controller_addr))) {
        return;
    }

    for (i = 0; i < DATA_SLOT_COUNT; i++) {
        if (payload[sizeof(float) + i] >= NUMBER_OF_NODES) {
            printf("Error: Invalid node ID in schedule\n");
            return;
        }
    }

    memcpy(&frame.beacon, payload, sizeof(frame.beacon));
    memcpy(frame.node_ordering, payload + sizeof(float), sizeof(node_ordering));
    linkaddr_copy(&controller_addr, src);
    frame_start = clock_time();
    schedule_received = true;
    schedule_updated = true;
    process_poll(&sensor_node_transmit_process);
}

static void sensor_node_transmit_packet(void) {
    uint8_t *packet_to_send;

    if (packet_count == 0) {
        return;
    }

    /* Queue length is the number waiting before this transmission attempt. */
    packet_queue[0].queue_length = (int)packet_count;
    packet_to_send = convert_to_uint8_array(&packet_queue[0]);
    if (packet_to_send == NULL) {
        return;
    }

    nullnet_buf = packet_to_send;
    nullnet_len = PACKET_WIRE_SIZE;
    if (NETSTACK_NETWORK.output(&controller_addr)) {
        // Dequeue on submission 
        packet_count--;
        if (packet_count > 0) {
            memmove(packet_queue, packet_queue + 1, packet_count * sizeof(packet_queue[0]));
        }
    }

    // NullNet copied the payload; the static transmit buffer can be reused. 
    nullnet_buf = NULL;
    nullnet_len = 0;
}

static uint8_t *convert_to_uint8_array(const data_packets_t *packet) {
    // One sender uses  fixed-size buffer
    static uint8_t array[PACKET_WIRE_SIZE];

    if (packet == NULL) {
        printf("Error: Packet is NULL\n");
        return NULL;
    }
    if (packet->queue_length < 0 || packet->queue_length > UINT8_MAX) {
        printf("Error: Queue length does not fit in one byte\n");
        return NULL;
    }

    memcpy(array, &(packet->sensor_data), sizeof(float));
    array[sizeof(float)] = packet->node_id;
    array[sizeof(float) + sizeof(uint8_t)] = (uint8_t)packet->queue_length;
    return array;
}
