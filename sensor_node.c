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

PROCESS(sensor_node_process, "Sensor Node Process");
AUTOSTART_PROCESSES(&sensor_node_process);


PROCESS_THREAD(sensor_node_process, ev, data) {

    //initiaize the queue of packets for the sensor nodes
    data_packets_t *packet_queue = mallloc(sizeof(data_packets_t));

    PROCESS_BEGIN();
    static struct etimer send_timer;
    


    while(1) {
        e_timer_set(1 + random_rand() % 10); //set the timer to a random value between 1 and 10 seconds
        PROCESS_WAIT_EVENT_UNTIL(ev == PROCESS_EVENT_TIMER); //wait for the timer to expire
        sensor_node_create_packet(packet_queue, random_rand() % 100); //create a new packet with random sensor data
   
    }

    PROCESS_END();
}

/*
function that creates the packets that need to be transmitted and adds them to the sensor node's queue
*/
void sensor_node_create_packet(data_packets_t *packets, float sensor_data) {
    //TODO:: Implement the actual creation of packets and adding them to the queue.
}




