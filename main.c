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
    tdma_frame_t *frame = (tdma_frame_t *)malloc(sizeof(tdma_frame_t));
    for (int i = 0; i < NUMBER_OF_NODES; i++) {
        frame->node_ordering[i] = i;
    }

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
            frame = controller_new_TDMA_frame(node_outputs); //function to compute new TDMA frame
        }
        free(node_outputs);

    }

    puts("Exiting the experiment");
    return 0;
}