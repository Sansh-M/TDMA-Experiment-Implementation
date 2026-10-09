#ifndef SENSOR_NODE_H
#define SENSOR_NODE_H

#include <stdbool.h>
#ifndef SENSOR_NODE_ID
/* The two sensors use IDs 0 and 1. Override for each firmware build. */
#define SENSOR_NODE_ID 1
#endif

/* Returns false when the queue is full; retains previously queued readings. */
bool sensor_node_create_packet(float sensor_data);

#endif /* SENSOR_NODE_H */
