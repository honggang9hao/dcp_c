
#ifndef __CT9INTERFACES_H__
#define __CT9INTERFACES_H__

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "zgsm4/types.h"
#include "zgsm4/se.h"
#include "zgsm4/common.h"
#define BUFF_MAX_SIZE 10240
#define BINFILEPATH "/mnt/mmcblk0p1/"
class CT9Interfaces
{
private:
public:
    void test(void);
    int CT9SPIini(void);
    int CreatSM4(int dcpcode, char *data);
    int SM4init(unsigned char *date);
    int SM4Encrypt(unsigned char *iv, unsigned char *data, unsigned char *endata);
    int SM4CreatFileBIN(int dcpcode, unsigned char *data, int len);
    void Setsm2publickey(char *Key);
};

#endif