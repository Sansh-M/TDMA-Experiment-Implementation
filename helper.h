#ifndef HELPER_H
#define HELPER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "controller.h"

/*
Contains external helper functions for controller and TDMA as well as data structures shared between controller and sensor nodes 
*/

//definition of struct of controller packets 
typedef struct controller_packet {
    uint8_t node_id;
    int queue_length; 
    float sensor_data;  //sensor data is now a single float 
} controller_packet_t;

//function to compute new node orderings using queue legths of each node
uint8_t *helper_mergesort(int* node_queue_lengths);

#endif /* HELPER_H */
