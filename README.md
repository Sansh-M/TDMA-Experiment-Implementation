# TDMA-Experiment-Implementation
Repository for all of the software to contruct networks used to conduct experiment determining the best scheduling methods

## Contiki-NG location

The verified Contiki-NG v4.8 checkout is at the course root:

```text
Networked Embedded Systems/
  contiki-ng/
    os/contiki.h
  Implementation/
    TDMA-Experiment-Implementation/
      Makefile
      build-firmware.ps1
      contiki-check.c
      config.h
      controller.c
      main.c
```

From this project, `../../contiki-ng` points to that checkout. The Makefile
uses it to provide the Contiki headers, operating-system code, and JN5168
platform configuration. Application source files use:

```c
#include "contiki.h"
```

## Build the configuration check

Open PowerShell in this project folder and run:

```powershell
.\build-firmware.ps1
```

The script uses the installed NXP compiler and produces
`contiki-check.jn516x.bin` in this project folder. Program this binary with
BeyondStudio using the same procedure as hello-world. The expected application
output is `Contiki is available; configured sensor nodes: 2`, printed once at
startup. The node count comes from `config.h`.

`contiki-check.c` is a small Contiki application for checking the installation
and build connection. The current `main.c` remains the Windows prototype;
its keyboard functions and entry point need conversion to a Contiki process
before it can run on a dongle. The configuration check does not execute the
TDMA allocator or exchange radio packets.

When adding firmware applications, list their source names without `.c` in
`CONTIKI_PROJECT` in the Makefile. The build script can then select an application
with `-Application`, for example `./build-firmware.ps1 -Application coordinator`
for a future `coordinator.c` application.
