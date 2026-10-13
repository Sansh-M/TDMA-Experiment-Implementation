#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "tdma_frame.h" 
#include "helper.h"
#include "config.h"
#include "contiki.h"


//computes the next TDMA frame using the number of packets in the queue of each node. 
tdma_frame_t* controller_new_TDMA_frame();

//nullnet callback function collects incoming packets from sensor nodes. 
static void controller_listening(const void *data, uint16_t len, const linkaddr_t *src, const linkaddr_t *dest);

bool controller_new_frame_check(data_packets_t *node_queue, int packet_average);

//function to send the tdma frames over to nodes in the network
void controller_transmit_tdma_frame(tdma_frame_t *frame);

#endif /* CONTROLLER_H */

