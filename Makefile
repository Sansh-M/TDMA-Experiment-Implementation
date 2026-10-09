CONTIKI_PROJECT = contiki-check sensor_node
all: $(CONTIKI_PROJECT)


CONTIKI = ../../contiki-ng

TARGET = jn516x
CHIP = JN5168
JN516x_WITH_DONGLE = 1
MAKE_NET = MAKE_NET_NULLNET

# Make the project's TDMA headers available to application source files.
PROJECTDIRS += TDMA

ifdef SENSOR_NODE_ID
CFLAGS += -DSENSOR_NODE_ID=$(SENSOR_NODE_ID)
endif

include $(CONTIKI)/Makefile.include
