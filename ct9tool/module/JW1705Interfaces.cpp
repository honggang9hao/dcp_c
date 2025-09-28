#include "JW1705Interfaces.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <dlfcn.h>
#include <pthread.h>
#include <unistd.h>
#include <assert.h>
#include <sys/time.h>
#include <sys/timeb.h>
#include <errno.h>
#include <memory.h>

#include <termios.h>

#include "skf_types.h"

#define SKF_LIB_SO_FILE "/usr/lib/libskfjw.so"
SKF_FUNCTION_LIST_PTR FunctionPtr = NULL;
void *dllPtr = NULL;
DEVHANDLE hDev;

JW1705Interfaces::JW1705Interfaces()
{
    //JW1705_skf_init();
}
JW1705Interfaces::~JW1705Interfaces()
{
}

int JW1705Interfaces::JW1705_skf_init(void)
{
    int rc;                                  // Return Code
    void (*symPtr)(SKF_FUNCTION_LIST_PTR *); // Pointer for the Dll

    ULONG rv = 0;
    strcpy(ucUsbPath, "/dev/ttyWCH3");
    printf("SKF_LIB_SO_FILE = %s\n", SKF_LIB_SO_FILE);
    dllPtr = dlopen(SKF_LIB_SO_FILE, RTLD_NOW);
    if (!dllPtr)
    {
        rc = errno;
        printf("Error loading SKF library: rc = %d\n", rc);
        fflush(stdout);
        return rc;
    }
    symPtr = (void (*)(SKF_FUNCTION_LIST_PTR *))dlsym(dllPtr, "SKF_GetFunctionList");
    if (!symPtr)
    {
        rc = errno;
        printf("Error getting function list: rc = %d\n", rc);
        fflush(stdout);
        return rc;
    }
    symPtr(&FunctionPtr);
    printf("FunctionPtr add=%d  %d \n", FunctionPtr, symPtr);
    uart_para_t uart_cfg_para;
    uart_cfg_para.com_port = 1;
    uart_cfg_para.baudrate = 115200;
    uart_cfg_para.data_bits = 8;
    uart_cfg_para.parity = 0;
    uart_cfg_para.data_bits = 1;

    hDev = FunctionPtr->SKF_DevOpen(DEV_TYPE_RS232, (LPSTR) "/dev/ttyWCH3", (uart_para_t *)&uart_cfg_para);
    //hDev = m_uart_lib.opendev("/dev/ttyWCH3", 115200, 8, 'n', 1, 1);
    //m_uart_lib.senddata("AAAAAA", 5);
    printf("\nSKF_open_Dev \n");
    rv = FunctionPtr->SKF_ConnectDev((LPSTR) "/dev/ttyWCH3", &hDev);
    if (rv != SAR_OK || hDev < 0)
    {
        printf("SKF_ConnectDev Wrong\n");
    }
    else
    {
        printf("SKF_ConnectDev OK\n");
        printf("SKF_ConnectDev: hDev = %d \n", hDev);
    }
    printf("\nSKF_ConnectDev \n");

    return rc;
}
