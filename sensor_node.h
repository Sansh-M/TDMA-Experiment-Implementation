#ifndef SENSOR_NODE_H
#define SENSOR_NODE_H

#include <stdbool.h>
#ifndef SENSOR_NODE_ID
/* The two sensors use IDs 0 and 1. Override for each firmware build. */
#define SENSOR_NODE_ID 1
#endif

/* Returns false when the queue is full; retains previously queued readings. */
bool sensor_node_create_packet(float sensor_data);

/* Callback for receiving TDMA frames from the controller. */
static void sensor_node_receive_TDMA_frame(const void *data, uint16_t len, const linkaddr_t *src, const linkaddr_t *dest);

uint8_t *convert_to_uint8_array(const data_packets_t *packet);

#endif 
