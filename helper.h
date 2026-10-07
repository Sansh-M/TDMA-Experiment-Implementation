#ifndef HELPER_H
#define HELPER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "controller.h"

/*
Contains external helper functions for controller and TDMA
*/

//function to compute new node orderings using queue legths of each node
uint8_t *helper_mergesort(int* node_queue_lengths);

#endif /* HELPER_H */
