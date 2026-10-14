#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <setupapi.h>
#include <initguid.h>  
#include <ntddser.h>

#include <stdio.h>
#include <stdlib.h>

#pragma comment(lib, "setupapi.lib")

int main(void)
{
    //windows handle for information regarding currently present devices 
    HDEVINFO devices = SetupDiGetClassDevsW(
        &GUID_DEVINTERFACE_COMPORT,
        NULL,
        NULL,
        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE
    );

    if (devices == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Discovery failed: %lu\n", GetLastError());
        return EXIT_FAILURE;
    }

    int result = EXIT_SUCCESS;

    for (DWORD index = 0; ; index++) {
        SP_DEVICE_INTERFACE_DATA interface_data = {0};
        interface_data.cbSize = sizeof(interface_data);

        if (!SetupDiEnumDeviceInterfaces(
                devices,
                NULL,
                &GUID_DEVINTERFACE_COMPORT,
                index,
                &interface_data)) {

            DWORD error = GetLastError();

            if (error != ERROR_NO_MORE_ITEMS) {
                fprintf(stderr, "Enumeration failed: %lu\n", error);
                result = EXIT_FAILURE;
            }

            break;
        }

        /* First ask how much memory the interface details need. */
        DWORD required_bytes = 0;

        SetupDiGetDeviceInterfaceDetailW(
            devices, &interface_data,
            NULL, 0, &required_bytes, NULL
        );

        DWORD error = GetLastError();

        if (error != ERROR_INSUFFICIENT_BUFFER) {
            fprintf(stderr, "Size query failed: %lu\n", error);
            result = EXIT_FAILURE;
            continue;
        }

        SP_DEVICE_INTERFACE_DETAIL_DATA_W *details =
            malloc(required_bytes);

        if (details == NULL) {
            result = EXIT_FAILURE;
            break;
        }

        details->cbSize = sizeof(*details);

        SP_DEVINFO_DATA device = {0};
        device.cbSize = sizeof(device);

        /* Now retrieve the details into the allocated memory. */
        if (!SetupDiGetDeviceInterfaceDetailW(
                devices, &interface_data,
                details, required_bytes, NULL, &device)) {

            fprintf(stderr, "Detail query failed: %lu\n", GetLastError());
            free(details);
            result = EXIT_FAILURE;
            continue;
        }

        wprintf(L"Interface %lu\n", index); //interface
        wprintf(L"  Path: %ls\n", details->DevicePath); //path

        wchar_t name[256];

        if (SetupDiGetDeviceRegistryPropertyW(
                devices, &device,
                SPDRP_FRIENDLYNAME,
                NULL,
                (BYTE *)name, sizeof(name), NULL)) {

            wprintf(L"  Name: %ls\n", name); //device name
        }

        free(details);
    }

    SetupDiDestroyDeviceInfoList(devices);
    return result;
}