#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "tdma_frame.h"
#include <string.h>

/** 
 * Builds a TDMA frame
 * @param frame Pointer to the TDMA frame 
 * @param number_of_nodes Number of nodes in the network
 * @param beacon Beacon for timing synchronization of nodes
 * @param node_ordering Array of node ordering
 */
bool tdma_frame_build(tdma_frame_t *frame, int number_of_nodes, float beacon, uint8_t *ordering) {
    if (frame == NULL || ordering == NULL || number_of_nodes <= 0) {
        return false; 
    }
    
    frame->beacon = beacon;
    frame->node_ordering = (uint8_t *)malloc(number_of_nodes * sizeof(uint8_t) * 2);
    memcpy(frame->node_ordering, ordering, number_of_nodes * sizeof(uint8_t) * 2);
    free(ordering); //free memory from the ordering that was passed to constructor function
    return true;
}


void tdma_frame_destroy(tdma_frame_t *frame) {
    if (frame == NULL) {
        return; // No frame to destroy
    }
    free(frame->node_ordering);
    free(frame);
}
