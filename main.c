#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "tdma_frame.h"
#include "controller.h"
#include "config.h"
#include "helper.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <setupapi.h>
#include <initguid.h>  
#include <ntddser.h>

#pragma comment(lib, "setupapi.lib")

/*
Main function, initializes the coordinater as well as the rest of the nodes in the network.
*/
int main() {
    


    /*
    main loop, runs on computer, uploads appropriate files as firmware to all of the nodes and then waits for 
    an interrup to exit the experiemtnt. 
    */
    
    puts("Exiting the experiment");
    return 0;
}