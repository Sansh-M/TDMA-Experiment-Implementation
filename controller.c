#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "controller.h"
#include "tdma_frame.h"
#include "main.c"
#include "helper.h"


/*
Function to create a new TDMA frame when requested
*/
tdma_frame_t* controller_new_TDMA_frame(controller_packet_t *node_outputs) {
    if (node_outputs == NULL) {
        return NULL; //error handling
    }
    int *node_queue_lengths = (int *)malloc(sizeof(int)*NUMBER_OF_NODES);
    for (int i = 0; i < 2*NUMBER_OF_NODES; i++) {
        node_queue_lengths[(int)node_outputs[i].node_id] += node_outputs[i].queue_length;    //index in node_queue_lengths is node_id
    }

    uint8_t *sorted_nodes = helper_mergesort(node_queue_lengths);

    uint8_t *node_orderings = (uint8_t *)malloc(sizeof(uint8_t) * 2 * NUMBER_OF_NODES); //initialize the frame queue

    for (int id = 0; id < 2*NUMBER_OF_NODES; id++) {
        //if statement ensures we loop back to node ordering second time to fill 2*N slots in frame
        uint8_t current_node = NULL; //init
        if (id > NUMBER_OF_NODES) {
            current_node = sorted_nodes[id - NUMBER_OF_NODES];
        } else {
            current_node = sorted_nodes[id];
        }
        
        if (node_queue_lengths[current_node] > 0) {
            node_orderings[id] = current_node;  //add to frame ordering if more than 0 packets waiting in Queue  
        }
    }

    int beacon = 0; //requires hardware implementation to check clock.
    tdma_frame_t *new_frame = malloc(sizeof *new_frame);
    if(!tdma_frame_build(new_frame, NUMBER_OF_NODES, beacon, node_orderings)) {
        free(node_orderings);
        free(new_frame);
        return NULL;
    }
    
    return new_frame;
}



/*
function that collects incoming packets and stores them in list of controller_packet

*/
controller_packet_t* controller_listening() {
    //TODO:: Implement the actual communication between nodes for the collection of packets
    controller_packet_t *node_outputs = (controller_packet_t *)malloc(2 * NUMBER_OF_NODES * sizeof(controller_packet_t));
    return node_outputs;
}

/*
function that checks if a new TDMA frame must be computed.  
*/
bool controller_new_frame_check(controller_packet_t *node_outputs, int packet_average) {
    //node_outputs is a list of controller packets which has been created from the packets received. 
    for (int i = 0; i < 2 * NUMBER_OF_NODES; i++) {
        if (node_outputs[i].queue_length > packet_average + MAX_PACKET_DEVIANCE 
            || node_outputs[i].queue_length < packet_average - MAX_PACKET_DEVIANCE) {
            return true;
        }
    }
    return false; 
}


void controller_transmit_tdma_frame(tdma_frame_t *frame) {
    //implement the transmission of the TDMA frame to the nodes, requires getting a time stamp for synchronization
}