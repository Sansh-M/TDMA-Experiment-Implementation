
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "tdma_frame.h"
#include "controller.h"
#include "config.h"
#include "helper.h"


/*
 * Main loop for the coordinator node, initializes the communication and coordinates frame transmissions. 
 */


 int main() {
    /*
     The default ordering for the first tdma frame 
     */
    uint8_t* node_ordering = malloc(sizeof(uint8_t)*NUMBER_OF_NODES*2);
    tdma_frame_t *frame = malloc(sizeof *frame);

    /*
     Error handling for memory allocation
     */
    if(node_ordering == NULL || frame == NULL) {
        printf("Memory allocation failed for node_ordering or frame\n");
        free(node_ordering);
        free(frame);
        return EXIT_FAILURE;
    }

    /*
     Initialize the node ordering for the first TDMA frame
     */
    for (int i = 0; i < NUMBER_OF_NODES; i++) {
        node_ordering[i] = (uint8_t)i;
        node_ordering[i+NUMBER_OF_NODES] = (uint8_t)i;
    }

    float beacon = 0.0; //placeholder TODO:: Implement beaconing for synchronization of nodes.
    
    if(!tdma_frame_build(frame, NUMBER_OF_NODES, beacon, node_ordering)) {
        free(node_ordering); //no longer needed, freed to prevent mem leaks. 
        free(frame);
        return EXIT_FAILURE;
    } //default TDMA FRAME
    

    /*
    Main loop for the coordinator node runs indefinitely. 
    */
    while (true) {
        //conio functions used to check for user input to exit

        data_packets_t * node_outputs = controller_listening(); //function to listen for incoming packets from nodes
        if (controller_new_frame_check(node_outputs, NUMBER_OF_NODES)) {
            //must recompute TDMA frame 
            tdma_frame_t *candidate  = controller_new_TDMA_frame(node_outputs); //function to compute new TDMA frame
            
            if (candidate != NULL) {
                tdma_frame_t *old_frame = frame; //ensures that no memory is leaked and frame doesn't point to failed new frame creation
                frame = candidate;
                tdma_frame_destroy(old_frame);
            }
        }

        free(node_outputs);        
        controller_transmit_tdma_frame(frame);
    }
 }