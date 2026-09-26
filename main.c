#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <conio.h>
#include "tdma_frame.h"
#include "controller.h"

const int NUMBER_OF_NODES = 4;  // currently hardcoding number of nodes to 4, later this needs to be done
                                //dynamically based on connected nxp modules/ cooja simulation
const int MAX_PACKET_DEVIANCE = 5; //maximum deviance of packets from the average packet length which triggers TDMA recomputation


/*
Main function, initializes the coordinater as well as the rest of the nodes in the network.
*/
int main() {
    bool EXIT = 0;
    puts("press N to exit the experiment");
    //initial default TDMA frame for first iteration
    
    /*
     The default ordering for the first tdma frame 
     */
    uint8_t* node_ordering = malloc(sizeof(uint8_t)*NUMBER_OF_NODES*2);
    tdma_frame_t *frame = malloc(sizeof(frame));

    if(node_ordering == NULL || frame == NULL) {
        free(node_ordering);
        free(frame);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < NUMBER_OF_NODES; i++) {
        node_ordering[i] = (uint8_t)i;
        node_ordering[i+NUMBER_OF_NODES] = (uint8_t)i;
    }

    float beacon = 0.0; //placeholder
    
    if(!tdma_frame_build(frame, NUMBER_OF_NODES, beacon, node_ordering)) {
        free(node_ordering); //no longer needed, freed to prevent mem leaks. 
        free(frame);
        return EXIT_FAILURE;
    } //default TDMA FRAME
    


    while (EXIT != 1) {
        //conio functions used to check for user input to exit
        if(_kbhit()) {
            int key = _getch();
            if (key == 'n' || key == 'N') {
                EXIT = 1;
            }
        }

        controller_packet_t * node_outputs = controller_listening(); //function to listen for incoming packets from nodes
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

    puts("Exiting the experiment");
    return 0;
}