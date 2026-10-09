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




//initiaize the queue of packets for the sensor nodes
static data_packets_t packet_queue[MAX_PACKETS_QUEUE];
static unsigned packet_count = 0; //counter to keep track of the number of packets in the queue
static tdma_frame_t *frame = malloc(sizeof(tdma_frame_t));



PROCESS(sensor_node_process, "Sensor Node Process");
PROCESS(sensor_node_transmit_process, "Sensor Node transmit Process");
AUTOSTART_PROCESSES(&sensor_node_process, &sensor_node_transmit_process);

PROCESS_THREAD(sensor_node_process, ev, data) {
    static struct etimer generation_timer;

    PROCESS_BEGIN();

    while(1) {
        etimer_set(&generation_timer, 
            ( 1 + random_rand() % 10)*CLOCK_SECOND); //set the timer to a random value between 1 and 10 seconds
        
        PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&generation_timer)); //wait for the timer to expire

        if (!sensor_node_create_packet((float)(random_rand() % 100))) {
            printf("Sensor queue full");
        } //create a new packet with random sensor data
    }

    PROCESS_END();
}




PROCESS_THREAD(sensor_node_transmit_process, ev, data) {
    
    PROCESS_BEGIN();
    nullnet_set_input_callback(sensor_node_receive_TDMA_frame);
    uint8_t node_rank = 0;
    //determine the node rank which is position of the current sensor node in the TDMA frame, used to calculate waiting time 
    for (int i = 0; i < 2*NUMBER_OF_NODES; i++) {
        if (frame->node_ordering[i] == SENSOR_NODE_ID) {
            node_rank = i;
            break;
        }
    }
    float waiting_time = (float)node_rank * TRANSMISSION_SLOT_DURATION; //determine waiting time until slot is reached
    nullnet_buf = packet_queue[0];
    nullnet_len = sizeof(packet_queue[0]);
    
    PROCESS_END();
}

/*
function that creates the packets that need to be transmitted and adds them to the sensor node's queue
*/
bool sensor_node_create_packet(float sensor_data) {
    data_packets_t *new_packet = malloc(sizeof(data_packets_t));

    if(new_packet == NULL) {
        printf("Error: Failed to allocate memory for new packet\n");
        return false;
    }

    new_packet->sensor_data = sensor_data;
    new_packet->node_id = SENSOR_NODE_ID;
    new_packet->queue_length = packet_count + 1; //update the queue length

    if (packet_count >= MAX_PACKETS_QUEUE) {
        printf("Packet queue is full for sensor node %d", SENSOR_NODE_ID);
        return false; //error for full queue
    }

    packet_queue[packet_count] = *new_packet; //add the new packet to the queue
    free(new_packet); //free the allocated memory for the new packet
    packet_count++;
    return true;
}



/*
function to receive a packet
*/
static void sensor_node_receive_TDMA_frame(const void *data, uint16_t len, const linkaddr_t *src, const linkaddr_t *dest) {
    if (data == NULL || len != sizeof(tdma_frame_t)) {
        printf("Error: Received data is NULL or length mismatch\n");
        free(frame);
        return; //error handling
    }
    *frame = *(tdma_frame_t *)data;
}
