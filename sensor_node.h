#ifndef SENSOR_NODE_H
#define SENSOR_NODE_H

#define SENSOR_NODE_ID 1 //unique id for each sensor node in the network. This is used to identify the node in the TDMA frame and in the controller's list of packets.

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
#include "lib/random.h"
#endif /* SENSOR_NODE_H */



//function to create the packet and add it to the sensor node's queue 
void sensor_node_create_packet(data_packets_t *packets, float sensor_data);


