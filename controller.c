#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "contiki.h"
#include "net/netstack.h"
#include "net/nullnet/nullnet.h"
#include "controller.h"
#include "tdma_frame.h"
#include "helper.h"
#include "config.h"


#define DATA_SLOT_COUNT (2 * NUMBER_OF_NODES) //number of node packets that can be added to the tdma frame 
#define FRAME_SLOT_COUNT (DATA_SLOT_COUNT + 1) // number of slots in the frame including  beacon 

#define PACKET_WIRE_SIZE \
    (sizeof(float) + 2 * sizeof(uint8_t))

#define SCHEDULE_WIRE_SIZE \
    (sizeof(float) + DATA_SLOT_COUNT * sizeof(uint8_t))

#define SLOT_TICKS \
    ((clock_time_t)(((uint32_t)TRANSMISSION_SLOT_DURATION \
                    * CLOCK_SECOND) / 1000))

/* Latest reading and queue report from each sensor. */
static data_packets_t node_outputs[NUMBER_OF_NODES];
/* Keep a candidate separate from the active frame without using the heap. */
static uint8_t frame_orderings[2][DATA_SLOT_COUNT];
static tdma_frame_t frame_storage[2] = {
    { 0.0f, frame_orderings[0] },
    { 0.0f, frame_orderings[1] }
};
static tdma_frame_t *active_frame = NULL;
static tdma_frame_t *build_default_frame(void);

PROCESS(controller_process, "Controller Process");
AUTOSTART_PROCESSES(&controller_process);

PROCESS_THREAD(controller_process, ev, data) {
    static unsigned i;

    PROCESS_BEGIN();

    if (SLOT_TICKS == 0) {
        printf("Error: Invalid slot duration\n");
        PROCESS_EXIT();
    }

    active_frame = build_default_frame();
    if (active_frame == NULL) {
        PROCESS_EXIT();
    }

    for (i = 0; i < NUMBER_OF_NODES; i++) {
        node_outputs[i].node_id = (uint8_t)i;
    }

    printf("Controller process started\n");
    nullnet_set_input_callback(controller_listening);

    while (1) {
        PROCESS_WAIT_EVENT();
    }

    PROCESS_END();
}


/*
Function to create a new TDMA frame when requested.
The returned frame uses controller-owned static storage and must not be freed.
*/
tdma_frame_t* controller_new_TDMA_frame(data_packets_t *node_outputs) {
    int node_queue_lengths[NUMBER_OF_NODES] = {0};
    uint8_t sorted_nodes[NUMBER_OF_NODES];

    if (node_outputs == NULL) {
        return NULL; //error handling
    }
    for (int i = 0; i < NUMBER_OF_NODES; i++) {
        if (node_outputs[i].node_id >= NUMBER_OF_NODES) {
            return NULL;
        }
        node_queue_lengths[node_outputs[i].node_id] = node_outputs[i].queue_length;
        sorted_nodes[i] = (uint8_t)i;
    }

    /* Rank node IDs locally; helper_mergesort() is not implemented yet. */
    for (int i = 1; i < NUMBER_OF_NODES; i++) {
        uint8_t id = sorted_nodes[i];
        int position = i;
        while (position > 0 &&
               node_queue_lengths[sorted_nodes[position - 1]] < node_queue_lengths[id]) {
            sorted_nodes[position] = sorted_nodes[position - 1];
            position--;
        }
        sorted_nodes[position] = id;
    }

    tdma_frame_t *new_frame = active_frame == &frame_storage[0]
        ? &frame_storage[1] : &frame_storage[0];
    uint8_t *node_orderings = new_frame->node_ordering;

    int slot_position = 0;

    //gaurantee a slot in the schedule for every node in the first half of the schedule
    for (int i = 0; i < NUMBER_OF_NODES; i++) {
        uint8_t id = sorted_nodes[i];
        node_orderings[slot_position++] = id;

        if (node_queue_lengths[id] > 0) {
            node_queue_lengths[id]--;
        }
    }

    uint32_t total_demand = 0;
    const uint32_t adaptive_slots = DATA_SLOT_COUNT - NUMBER_OF_NODES;

    for (int i = 0; i < NUMBER_OF_NODES; i++) {
        total_demand += (uint32_t)node_queue_lengths[i];
    }

    if (total_demand == 0) {
        //no additional demand
        for (int i = 0; i < NUMBER_OF_NODES; i++) {
            node_orderings[slot_position++] = sorted_nodes[i];
        }
    } else {
        //allocate  ( E*d_i/total_demand) extra slots
        for (int i = 0; i < NUMBER_OF_NODES; i++) {
            uint8_t id = sorted_nodes[i];
            
            //compute how many extra slots are needed
            uint32_t extra_slots = (adaptive_slots * (uint32_t)node_queue_lengths[id]) / total_demand;

            for (uint32_t j = 0; j < extra_slots; j++) {
                node_orderings[slot_position++] = id;
            }
        }
        
        //add nodes to the frame if 
        while (slot_position < DATA_SLOT_COUNT) {
            node_orderings[slot_position++] = sorted_nodes[0];
        }
    }

    new_frame->beacon = 0.0f; //requires hardware implementation to check clock.
    
    return new_frame;
}



/*
function that collects incoming packets and stores them in list of data_packets structs. 
*/
static void controller_listening(const void *data, uint16_t len, const linkaddr_t *src, const linkaddr_t *dest) {
    const uint8_t *payload = data;
    data_packets_t packet;
    tdma_frame_t *candidate;
    unsigned i;
    int packet_average = 0;

    if (data == NULL || src == NULL || dest == NULL || len != PACKET_WIRE_SIZE) {
        printf("Error:  controller Invalid packet payload\n");
        return;
    }

    if (!linkaddr_cmp(dest, &linkaddr_node_addr) || linkaddr_cmp(src, &linkaddr_node_addr) ||
        linkaddr_cmp(src, &linkaddr_null)) {
        return;
    }

    //copy the transmitted sensor_node data from payload into the packet struct.
    memcpy(&packet.sensor_data, payload, sizeof(packet.sensor_data));
    packet.node_id = payload[sizeof(float)];
    packet.queue_length = payload[sizeof(float) + 1];

    if (packet.node_id >= NUMBER_OF_NODES || packet.queue_length > MAX_PACKETS_QUEUE) {
        return;
    }

    node_outputs[packet.node_id] = packet; //store the packet in the node_outputs array at the index of the node_id

    printf("Received from node %u: queue=%u\n",
           (unsigned)packet.node_id,
           (unsigned)packet.queue_length);

    for (i = 0; i < NUMBER_OF_NODES; i++) {
        packet_average += node_outputs[i].queue_length;
    }
    packet_average /= NUMBER_OF_NODES;

    if (controller_new_frame_check(node_outputs, packet_average)) {
        candidate = controller_new_TDMA_frame(node_outputs);
        if (candidate != NULL) {
            active_frame = candidate;
        }
    }
}

/*
function that checks if a new TDMA frame must be computed. Seperated into it's own function, to be called
based on the chosen policy, for example Even*/
bool controller_new_frame_check(data_packets_t *node_outputs, int packet_average) {
    if (node_outputs == NULL) {
        return false;
    }

    //node_outputs is a list of controller packets which has been created from the packets received. 
    for (int i = 0; i < NUMBER_OF_NODES; i++) {
        if (node_outputs[i].queue_length > packet_average + MAX_PACKET_DEVIANCE 
            || node_outputs[i].queue_length < packet_average - MAX_PACKET_DEVIANCE) {
            return true;
        }
    }
    return false; 
}


void controller_transmit_tdma_frame(tdma_frame_t* frame) {
    (void)frame;
    //implement the transmission of the TDMA frame to the nodes, requires getting a time stamp for synchronization
}

static tdma_frame_t *build_default_frame(void) {
    /*
     The default ordering for the first tdma frame
     */
    tdma_frame_t *frame = &frame_storage[0];
    uint8_t *node_ordering = frame->node_ordering;

    /*
     Initialize the node ordering for the first TDMA frame
     */
    for (int i = 0; i < NUMBER_OF_NODES; i++) {
        node_ordering[i] = (uint8_t)i;
        node_ordering[i+NUMBER_OF_NODES] = (uint8_t)i;
    }

    frame->beacon = 0.0f; //placeholder TODO:: Implement beaconing for synchronization of nodes.

    return frame;
}
