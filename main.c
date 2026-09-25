#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <conio.h>
#include "tdma_frame.h"

/*
Main function, initializes the coordinater as well as the rest of the nodes in the network.
*/
void main() {
    bool EXIT = 0;
    puts("press N to exit the experiment");
    while (EXIT != 1) {
        
        if(_kbhit()) {
            int key = _getch();
            if (key == 'n' || key == 'N') {
                EXIT = 1;
            }
        }
    }

    puts("Exiting the experiment");
    return 0;
}