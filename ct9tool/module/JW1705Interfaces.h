
#ifndef __JW1705INTER_H__
#define __JW1705INTER_H__

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../basic/uart_lib.h"

class JW1705Interfaces
{
private:
    char ucUsbPath[128] = {0};
    uartlib m_uart_lib; //
public:
    JW1705Interfaces();
    ~JW1705Interfaces();
    int JW1705_skf_init(void);
};

#endif