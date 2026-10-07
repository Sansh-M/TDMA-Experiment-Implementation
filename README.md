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

## Visual Studio Code header lookup

Open this `TDMA-Experiment-Implementation` folder in VS Code. The file
`.vscode/c_cpp_properties.json` supplies the Contiki, NXP SDK, and C library
header paths for the **NXP JN5168** configuration.

Click the C/C++ configuration label in the bottom-right status bar (it may
initially say **Win32**) and select **NXP JN5168**. If the label is hidden,
press **Ctrl+Shift+P**, run **C/C++: Select a Configuration**, and select
**NXP JN5168**. If the old include error remains, run **Developer: Reload
Window** from the same Command Palette.

The workspace setting in `.vscode/settings.json` clears the default
configuration provider so another extension cannot replace these manual
header paths. The compiler path is deliberately empty to skip automatic
compiler probing; the installed BA compiler uses an older toolchain, and
its header paths are supplied explicitly. The 32-bit GCC IntelliSense mode
supports browsing but does not model the BA architecture exactly.

### Windows desktop prototype

For `main.c`, select **Windows prototype** through **C/C++: Select a
Configuration**. This configuration uses the installed Microsoft C compiler
and Windows SDK so that `<conio.h>`, `_kbhit()`, and `_getch()` resolve.
Select **NXP JN5168** when editing Contiki firmware applications.

`conio.h` provides Windows console keyboard functions and is unavailable in
the NXP firmware toolchain. The current `main.c` runs on the laptop. A future
dongle application needs a Contiki process and an appropriate event or serial
input mechanism for stopping an experiment.

Keep `#include "contiki.h"`. Firmware compilation still uses
`build-firmware.ps1`. A dongle is not required for header lookup or building;
connect one when programming firmware or reading its serial output.

## Visual Studio header lookup

In Visual Studio, choose **File > Open > Folder** and open this
`TDMA-Experiment-Implementation` folder. Select **NXP JN5168** in the C++
configuration dropdown if it is not already selected.

`CppProperties.json` gives Visual Studio IntelliSense the Contiki platform,
NXP SDK, and C library header paths. Its 32-bit GCC parser mode supports code
browsing; the actual firmware is compiled for the BA architecture by the NXP
compiler through `build-firmware.ps1`.

The editor header paths and the Makefile build settings are separate. Keep
`#include "contiki.h"` in the application. If an include-path error remains
after opening the folder and selecting the configuration, close and reopen
the source file so Visual Studio can refresh its analysis.
