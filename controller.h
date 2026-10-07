#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "tdma_frame.h" 

//definition of struct of controller packets 
typedef struct controller_packet {
    uint8_t node_id;
    int queue_length; 
    float sensor_data;
} controller_packet_t;

//computes the next TDMA frame using the number of packets in the queue of each node. 
tdma_frame_t* controller_new_TDMA_frame(controller_packet_t *node_outputs);

controller_packet_t* controller_listening();

bool controller_new_frame_check(controller_packet_t *node_queue, int packet_average);

//function to send the tdma frames over to nodes in the network
void controller_transmit_tdma_frame(tdma_frame_t *frame);

#endif /* CONTROLLER_H */

