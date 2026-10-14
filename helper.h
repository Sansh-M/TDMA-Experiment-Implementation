#ifndef HELPER_H
#define HELPER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/*
Contains external helper functions for controller and TDMA as well as data structures shared between controller and sensor nodes 
*/

//definition of struct of controller packets 
typedef struct data_packets {
    uint8_t node_id;
    uint8_t queue_length; 
    float sensor_data;  //sensor data is now a single float 
} data_packets_t;


#endif /* HELPER_H */
