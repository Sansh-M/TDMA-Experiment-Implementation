CONTIKI_PROJECT = contiki-check
all: $(CONTIKI_PROJECT)


CONTIKI = ../../contiki-ng

TARGET = jn516x
CHIP = JN5168
JN516x_WITH_DONGLE = 1
MAKE_NET = MAKE_NET_NULLNET

# Make the project's TDMA headers available to application source files.
PROJECTDIRS += TDMA

include $(CONTIKI)/Makefile.include
