#ifndef TDMA_FRAME_H
#define TDMA_FRAME_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

//definition of the data structure of the TDMA frame
typedef struct tdma_frame {
    float beacon; //beacon for the synchronization of nodes
    uint8_t *node_ordering; //array of node ordering
} tdma_frame_t;

//function to build the TDMA frame
bool tdma_frame_build(tdma_frame_t* frame, int number_of_nodes, float beacon, uint8_t *node_ordering);


void tdma_frame_destroy(tdma_frame_t *frame);

#endif /* TDMA_FRAME_H */
