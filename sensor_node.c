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
#define SENSOR_NODE_ID 1 //unique id for each sensor node in the network. This is used to identify the node in the TDMA frame and in the controller's list of packets.

//initiaize the queue of packets for the sensor nodes
static data_packets_t *packet_queue = malloc(sizeof(data_packets_t)*MAX_PACKETS_QUEUE);
static unsigned packet_count = 0; //counter to keep track of the number of packets in the queue



PROCESS(sensor_node_process, "Sensor Node Process");
PROCESS(sensor_node_transmit_process, "Sensor Node transmit Process");
AUTOSTART_PROCESSES(&sensor_node_process, &sensor_node_transmit_process);

PROCESS_THREAD(sensor_node_process, ev, data) {
    
    

    PROCESS_BEGIN();
    static struct etimer send_timer;
    


    while(1) {
        e_timer_set(1 + random_rand() % 10); //set the timer to a random value between 1 and 10 seconds
        PROCESS_WAIT_EVENT_UNTIL(ev == PROCESS_EVENT_TIMER); //wait for the timer to expire
        sensor_node_create_packet(random_rand() % 100); //create a new packet with random sensor data
   
    }

    PROCESS_END();
}


/*
function that creates the packets that need to be transmitted and adds them to the sensor node's queue
*/
bool sensor_node_create_packet(float sensor_data) {
    
    if (packet_count >= MAX_PACKETS_QUEUE) {
        printf("Packet queue is full for sensor node %d", SENSOR_NODE_ID);
        return false; //error for full queue
    }

    packet_queue[packet_count].sensor_data = sensor_data;
    packet_queue[packet_count].node_id = SENSOR_NODE_ID;
    packet_queue[packet_count].queue_length = packet_count + 1; //update the queue length
    packet_count++;
    return true;
}


PROCESS_THREAD(sensor_node_transmit_process, ev, data) {
    
    PROCESS_BEGIN();
    tdma_frame_t *frame = malloc(sizeof(tdma_frame_t));
    nullnet_set_input_callback(sensor_node_receive_TDMA_frame);
    uint8_t node_rank = 0;
    for (int i = 0; i < 2*NUMBER_OF_NODES; i++) {
        if (frame->node_ordering[i] == SENSOR_NODE_ID) {
            uint8_t node_rank = i;
            break;
        }
    }
    float waiting_time = (float)node_rank * TRANSMISSION_SLOT_DURATION; //determine waiting time until slot is reached
    nullnet_buf = packet_queue[0];
    nullnet_len = sizeof(packet_queue[0]);
    
    PROCESS_END();
}

/*
function to receive a packet
*/
tdma_frame_t sensor_node_receive_TDMA_frame(const void *data, uint16_t len, const linkaddr_t *src, const linkaddr_t *dest, tdma_frame_t *frame) {
    if (data == NULL || len != sizeof(tdma_frame_t)) {
        printf("Error: Received data is NULL or length mismatch\n");
        free(frame);
        return; //error handling
    }
    *frame = *(tdma_frame_t *)data;
    return *frame;
}
