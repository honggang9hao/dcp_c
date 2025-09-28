#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "se.h"
#include "types.h"
#include "driver.h"
#include "common.h"

const unsigned char get_resp[APDU_HEADER_SIZE] = {0x00, 0xC0, 0x00, 0x00, 0x00};
unsigned char apduBuf[SC_MAX_CACHE_SIZE];
unsigned char RecvBuf[SC_MAX_CACHE_SIZE];
/*
*@function proc_6CXX
*@brief  处理6CXX  状态字
*@para[in] pData
*                待发送的数据
*@para[out] pBuf
*                接收的数据
*@para[out] BufLen
*                接收数据长度
*@para[in] sw2
*                期望接收数据长度
*@return SUCCEED:成功，FAILED:失败
*/
static int proc_6CXX(TRANSMIT_DATA *pData, unsigned char *pBuf, unsigned int *BufLen, unsigned char sw2)
{
    pData->tx[OFF_LE] = sw2;

    pData->rx = pBuf;
    pData->rx_len = *BufLen;
    if (SUCCEED != Driver_Transmit(pData))
    {
        return FAILED;
    }
    *BufLen = pData->rx_len;
    return SUCCEED;
}
/*
*@function proc_61XX
*@brief  处理61XX  状态字
*@para[out] pBuf
*                待接收的数据
*@para[out] BufLen
*               待接收的数据长度
*@para[in] sw2
*                期望接收数据长度
*@return SUCCEED:成功，FAILED:失败
*/
static int proc_61XX(unsigned char *pBuf, unsigned int *BufLen, unsigned char sw2)
{
    unsigned char cmd[APDU_HEADER_SIZE] = {0};
    TRANSMIT_DATA apdu;

    memcpy(cmd, get_resp, APDU_HEADER_SIZE);
    cmd[OFF_LE] = sw2;

    apdu.max_wait_time = 1;
    apdu.tx = cmd;
    apdu.tx_len = APDU_HEADER_SIZE;
    apdu.rx = pBuf;
    apdu.rx_len = *BufLen;
    if (SUCCEED != Driver_Transmit(&apdu))
    {
        return FAILED;
    }
    *BufLen = apdu.rx_len;
    return SUCCEED;
}
/*
*@function get_sw
*@brief  获取sw  状态字
*@para[in] rx
*                接收的数据
*@para[in] rx_len
*               接收的数据长度
*@para[out] sw1
*                状态字的高字节
*@para[out] sw2
*                状态字的低字节
*@return SUCCEED:成功，FAILED:失败
*/
static int get_sw(unsigned char *rx, unsigned int rx_len, unsigned char *sw1, unsigned char *sw2)
{
    if (rx_len < 2)
    {
        return FAILED;
    }

    *sw1 = rx[rx_len - 2];
    *sw2 = rx[rx_len - 1];

    return SUCCEED;
}
/*
*@function check_sw
*@brief  检查sw  状态字是否异常
*@para[in] sw1
*                状态字的高字节
*@para[in] sw2
*                状态字的低字节
*@return SUCCEED:成功，FAILED:失败
*/
static int check_sw(unsigned char sw1, unsigned char sw2)
{
    if (sw1 == 0x90 && sw2 == 0x00)
    {
        return SUCCEED;
    }
    else if (sw1 == 0x00 && sw2 == 0x00)
    {
        printf("sw is 0x0000\n");
        return FAILED;
    }
    else
    {
        return (int)((sw1 << 8) | sw2);
    }
}
/*
*@function transmit_apdu
*@brief  APDU 数据传输
*@para[in] pAPDU
*                待传输的APDU 数据
*@return SUCCEED:成功，FAILED:失败
*/
int transmit_apdu(TRANSMIT_DATA *pAPDU)
{
    int rv;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    unsigned int len;
    unsigned char sw1, sw2;
    int rx_len = 0; //记录接收数据总长度

    rv = Driver_Transmit(pAPDU);
    if (rv != SUCCEED)
    {
        return ERR_COMM_FAILED;
    }

    rv = get_sw(pAPDU->rx, pAPDU->rx_len, &sw1, &sw2);
    if (rv != SUCCEED)
    {
        return ERR_TRANSMIT_DATA_ERR;
    }
    rx_len = pAPDU->rx_len - 2;

    while (sw1 == 0x6C || sw1 == 0x61)
    {
        switch (sw1)
        {
        case 0x6C:
            len = sizeof(buf);
            rv = proc_6CXX(pAPDU, buf, &len, sw2);
            if (rv != SUCCEED)
            {
                return ERR_COMM_FAILED;
            }
            break;
        case 0x61:
            len = sizeof(buf);
            rv = proc_61XX(buf, &len, sw2);
            if (rv != SUCCEED)
            {
                return ERR_COMM_FAILED;
            }
            break;
        }

        rv = get_sw(buf, len, &sw1, &sw2);
        if (rv != SUCCEED)
        {
            return ERR_TRANSMIT_DATA_ERR;
        }

        memcpy(pAPDU->rx + rx_len, buf, len - 2);
        rx_len += len - 2;
    }

    rv = check_sw(sw1, sw2);
    if (rv != SUCCEED)
    {
        return rv;
    }

    pAPDU->rx_len = rx_len;

    return SUCCEED;
}
/*
*@function rsa_pkcs1_add_padding_type2
*@brief  RSA 加密算法PKCS1 填充
*@para[in] pM
*                待填充的消息
*@para[in] ulMLen
*                待填充的消息长度
*@para[in] ulRSAModLen
*                RSA  公钥长度
*@para[out] pEM
*                填充后的数据
*@return SUCCEED:成功，FAILED:失败
*/
int rsa_pkcs1_add_padding_type2(unsigned char *pM, unsigned int ulMLen, unsigned int ulRSAModLen, unsigned char *pEM)
{
    int off = 0, i, len;

    if (ulMLen > ulRSAModLen - RSA_PKCS1_PADDING_SIZE)
    {
        printf("plaintext(%d) too long, max value is %d\n", ulMLen, ulRSAModLen - RSA_PKCS1_PADDING_SIZE);
        return FAILED;
    }

    //RSA_PKCS1_V15 Padding rules : 00 02 (非0随机数) 00 M

    len = ulRSAModLen - 3 - ulMLen;

    pEM[off++] = 0x00;
    pEM[off++] = 0x02;

    for (i = 0; i < len; i++)
    {
        pEM[off++] = rand() % 16 + 1;
    }

    pEM[off++] = 0x00;

    memcpy(pEM + off, pM, ulMLen);
    off += ulMLen;

    //End Padding

    return SUCCEED;
}
/*
*@function rsa_pkcs1_check_padding_type2
*@brief  检查RSA 加密算法PKCS1 填充，并且去填充
*@para[out] pM
*                去掉填充后的消息
*@para[out] pulMLen
*                去掉填充后的消息长度
*@para[in] ulRSAModLen
*                RSA  公钥长度
*@para[in] pEM
*                填充后的数据
*@return SUCCEED:成功，FAILED:失败
*/
int rsa_pkcs1_check_padding_type2(unsigned char *pM, unsigned int *pulMLen, unsigned int ulRSAModLen, unsigned char *pEM)
{
    int i, len;
    unsigned char *p = pEM;

    //RSA_PKCS1_V15 Padding rules : 00 02 (非0随机数) 00 M

    if ((*p++ != 0x00) || (*p++ != 0x02))
    {
        printf("RSA_R_BLOCK_TYPE_IS_NOT_02\n");
        return FAILED;
    }

    while (*p != 0x00)
    {
        p++;
    }
    p++;
    //while (*p++ == 0x00);

    len = ulRSAModLen - (p - pEM);

    if (len > ulRSAModLen - RSA_PKCS1_PADDING_SIZE)
    {
        printf("plaintext(%d) too long, max value is %d\n", len, ulRSAModLen - RSA_PKCS1_PADDING_SIZE);
        return FAILED;
    }

    memcpy(pM, p, len);
    *pulMLen = len;

    return SUCCEED;
}
/*
*@function rsa_pkcs1_add_padding_type1
*@brief  RSA 签名算法PKCS1 填充
*@para[in] pDigest
*                待填充的消息
*@para[in] ulDigestLen
*                待填充的消息长度
*@para[in] ulRSAModLen
*                RSA  公钥长度
*@para[out] pDest
*                填充后的数据
*@return SUCCEED:成功，FAILED:失败
*/
int rsa_pkcs1_add_padding_type1(unsigned char *pDigest, unsigned int ulDigestLen, unsigned int ulRSAModLen, unsigned char *pDest)
{
    int off = 0;
    unsigned char *pOid = NULL;
    unsigned int ulOidLen = 0;
    unsigned char oid_sha_1[] = {0x30, 0x21, 0x30, 0x09, 0x06, 0x05, 0x2b, 0x0e, 0x03, 0x02, 0x1a, 0x05, 0x00, 0x04, 0x14};
    unsigned char oid_sha_256[] = {0x30, 0x31, 0x30, 0x0d, 0x06, 0x09, 0x60, 0x86, 0x48, 0x01, 0x65, 0x03, 0x04, 0x02, 0x01, 0x05, 0x00, 0x04, 0x20};
    unsigned char oid_sha_384[] = {0x30, 0x41, 0x30, 0x0d, 0x06, 0x09, 0x60, 0x86, 0x48, 0x01, 0x65, 0x03, 0x04, 0x02, 0x02, 0x05, 0x00, 0x04, 0x30};
    unsigned char oid_sha_512[] = {0x30, 0x51, 0x30, 0x0d, 0x06, 0x09, 0x60, 0x86, 0x48, 0x01, 0x65, 0x03, 0x04, 0x02, 0x03, 0x05, 0x00, 0x04, 0x40};

    switch (ulDigestLen)
    {
    case SHA1_HASH_SIZE:
        pOid = oid_sha_1;
        ulOidLen = sizeof(oid_sha_1);
        break;
    case SHA256_HASH_SIZE:
        pOid = oid_sha_256;
        ulOidLen = sizeof(oid_sha_256);
        break;
    case SHA384_HASH_SIZE:
        pOid = oid_sha_384;
        ulOidLen = sizeof(oid_sha_384);
        break;
    case SHA512_HASH_SIZE:
        pOid = oid_sha_512;
        ulOidLen = sizeof(oid_sha_512);
        break;
    default:
        if ((ulDigestLen != (sizeof(oid_sha_1) + SHA1_HASH_SIZE)) && (ulDigestLen != (sizeof(oid_sha_256) + SHA256_HASH_SIZE)) && (ulDigestLen != (sizeof(oid_sha_384) + SHA384_HASH_SIZE)) && (ulDigestLen != (sizeof(oid_sha_512) + SHA512_HASH_SIZE)))
        {
            return FAILED;
        }
        break;
    }

    //RSA_PKCS1_V15 Padding rules : 00 01 FF...FF 00 OID H

    pDest[off++] = 0x00;
    pDest[off++] = 0x01;

    memset(pDest + off, 0xFF, (ulRSAModLen - 3 - ulOidLen - ulDigestLen));
    off += (ulRSAModLen - 3 - ulOidLen - ulDigestLen);

    pDest[off++] = 0x00;

    if (pOid != NULL)
    {
        memcpy(pDest + off, pOid, ulOidLen);
        off += ulOidLen;
    }

    memcpy(pDest + off, pDigest, ulDigestLen);
    off += ulDigestLen;

    //End Padding

    return SUCCEED;
}
/*
*@function sendApdu
*@brief  发送APDU 命令数据
*@para[in] data
*                待发送的APDU  命令数据
*@para[in] ulMLen
*                待发送的APDU  命令数据长度
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int sendApdu(unsigned char *data, unsigned int data_len)
{
    TRANSMIT_DATA apdu;

    if ((data == NULL) || (data_len == 0))
    {
        return ERR_PARAM_FAILED;
    }

    apdu.tx_len = 0;

    memcpy(apduBuf + apdu.tx_len, data, data_len);
    apdu.tx_len += data_len;

    apdu.max_wait_time = 1;
    apdu.tx = apduBuf;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    return transmit_apdu(&apdu);
}

void hexCharArray2Char(unsigned char *targ_c, unsigned char *orig_c, int orig_len)
{
    int i = 0;
    int num = 0;
    for (i = 0; i < orig_len; i++)
    {
        if (*orig_c >= 48 && *orig_c <= 57)
            num = num + (*orig_c) - 48;
        else if (*orig_c >= 65 && *orig_c <= 70)
            num = num + (*orig_c) + 10 - 65;
        else if (*orig_c >= 97 && *orig_c <= 102)
            num = num + (*orig_c) + 10 - 97;
        else
            printf("Error input in hex char to char array!\n");
        orig_c++;
        if (i % 2 == 1)
        {
            *targ_c++ = num;
            num = 0;
        }
        else
            num = num * 16;
    }
}

void hex2Char(unsigned char *targ_c, unsigned char *orig_c, int orig_len)
{
    int i = 0;
    int ch1 = 0;
    int ch2 = 0;
    for (i = 0; i < orig_len; i++)
    {
        ch1 = (*orig_c >> 4) + 0x30;
        ch2 = (*orig_c & 0x0F) + 0x30;
        orig_c++;
        *targ_c++ = ch1;
        *targ_c++ = ch2;
    }
}
