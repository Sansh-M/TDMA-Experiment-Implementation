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

static data_packets_t *node_outputs[2 * NUMBER_OF_NODES]; 

PROCESS(controller_process, "Controller Process");
AUTOSTART_PROCESSES(&controller_process);

PROCESS_THREAD(controller_process, ev, data) {

    PROCESS_BEGIN();

    printf("Controller process started\n");
    nullnet_set_input_callback(controller_listening);

}


/*
Function to create a new TDMA frame when requested
*/
tdma_frame_t* controller_new_TDMA_frame(data_packets_t *node_outputs) {

    if (node_outputs == NULL) {
        return NULL; //error handling
    }
    int *node_queue_lengths = (int *)malloc(sizeof(int)*NUMBER_OF_NODES);
    for (int i = 0; i < 2*NUMBER_OF_NODES; i++) {
        node_queue_lengths[(int)node_outputs[i].node_id] += node_outputs[i].queue_length;    //index in node_queue_lengths is node_id
    }

    uint8_t *sorted_nodes = helper_mergesort(node_queue_lengths);

    uint8_t *node_orderings = (uint8_t *)malloc(sizeof(uint8_t) * 2 * NUMBER_OF_NODES); //initialize the frame queue

    int slot_position = 0;

    //gaurantee a slot in the schedule for every node in the first half of the schedule
    for (int i = 0; i < NUMBER_OF_NODES; ++i) {
        uint8_t id = sorted_nodes[i];
        node_orderings[slot_position++] = id;

        if (node_queue_lengths[id] > 0) {
            --node_queue_lengths[id];
        }
    }

    //for the remaining slots we add nodes that have the largest packet queue hence the msot demand. 
    while (slot_position < 2 * NUMBER_OF_NODES) {
        int best_id = -1;
        int best_remaining = 0;

        for (int i = 0; i < NUMBER_OF_NODES; ++i) {
            int id = sorted_nodes[i];

            if (node_queue_lengths[id] > 0 &&
                node_queue_lengths[id] >= best_remaining) {
                best_remaining = node_queue_lengths[id];
                best_id = id;
            }
        }

        if (best_id == -1) {
            best_id = sorted_nodes[
                (slot_position - NUMBER_OF_NODES) % NUMBER_OF_NODES
            ];
        }

        node_orderings[slot_position++] = (uint8_t)best_id;

        if (node_queue_lengths[best_id] > 0) {
            --node_queue_lengths[best_id];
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
function that collects incoming packets and stores them in list of data_packets structs. 
*/
static void controller_listening(const void *data, uint16_t len, const linkaddr_t *src, const linkaddr_t *dest) {
    //TODO:: Implement the actual communication between nodes for the collection of packets
    node_outputs = (data_packets_t *)data; //cast the incoming data to data_packet_t
    return node_outputs;
}

/*
function that checks if a new TDMA frame must be computed. Seperated into it's own function, to be called
based on the chosen policy, for example Event-based TDMA waits for an event before calling this line. 
*/
bool controller_new_frame_check(data_packets_t *node_outputs, int packet_average) {
    //node_outputs is a list of controller packets which has been created from the packets received. 
    for (int i = 0; i < 2 * NUMBER_OF_NODES; i++) {
        if (node_outputs[i].queue_length > packet_average + MAX_PACKET_DEVIANCE 
            || node_outputs[i].queue_length < packet_average - MAX_PACKET_DEVIANCE) {
            return true;
        }
    }
    return false; 
}


void controller_transmit_tdma_frame(tdma_frame_t* frame) {
    //implement the transmission of the TDMA frame to the nodes, requires getting a time stamp for synchronization
}