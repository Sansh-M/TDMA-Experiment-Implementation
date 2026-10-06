#include "contiki.h"
#include "config.h"
#include <stdio.h>

PROCESS(contiki_check_process, "Contiki configuration check");
AUTOSTART_PROCESSES(&contiki_check_process);

PROCESS_THREAD(contiki_check_process, ev, data)
{
  PROCESS_BEGIN();

  printf("Contiki is available; configured sensor nodes: %d\n", NUMBER_OF_NODES);
  while(1) {
    PROCESS_WAIT_EVENT();
  }

  PROCESS_END();
}
