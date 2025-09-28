#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "se.h"
#include "types.h"
#include "driver.h"
#include "common.h"
/*
*@function tms_sm2_genkeypair
*@brief 向指定文件中生成 SM2 密钥对
*          再次对同一文件执行，将会覆盖原有密钥对
*@para[in] keyid
*                SM2 的文件 ID
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_genkeypair(unsigned short sm2ID)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);
    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }
    buf[0] = 0x80;
    buf[1] = 0xA2;
    buf[2] = 0x00;
    buf[3] = 0x00;

    apduBuf[dataLen++] = SM2_FILE_TAG;
    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);
    apduBuf[dataLen++] = (unsigned char)(SM2_BIT_LENGTH >> 8);
    apduBuf[dataLen++] = (unsigned char)(SM2_BIT_LENGTH & 0x00FF);
    apduBuf[dataLen++] = 0x00;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

end:

    return rv;
}
/*
*@function tms_sm2_import_pubkey
*@brief 向指定文件中导入 SM2 公钥
*          再次对同一文件执行，将会覆盖原有密钥
*@para[in] sm2ID
*                SM2 的文件 ID
*@para[in] pub_key
*                SM2 公钥值
*@para[in] pub_key_len
*                SM2 公钥长度
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_import_pubkey(unsigned short sm2ID, unsigned char *pub_key, unsigned int pub_key_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (pub_key == NULL)
    {
        printf("[%s] %d :parameter pub_key is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (pub_key_len != SM2_PUBKEY_SIZE)
    {
        printf("[%s] %d :parameter pub_key_len(%d) should be %d bytes.\n", __func__, __LINE__, pub_key_len, SM2_PUBKEY_SIZE);
        rv = FAILED;
        goto end;
    }

    buf[0] = 0x80;
    buf[1] = 0xA6;
    buf[2] = 0x00;
    buf[3] = 0x00;

    apduBuf[dataLen++] = SM2_FILE_TAG;
    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);
    apduBuf[dataLen++] = 0x00;
    memcpy(apduBuf + dataLen, pub_key, pub_key_len);
    dataLen += pub_key_len;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

end:

    return rv;
}
/*
*@function tms_sm2_import_prikey
*@brief 向指定文件中导入 SM2 私钥
*          再次对同一文件执行，将会覆盖原有密钥
*@para[in] sm2ID
*                SM2 的文件 ID
*@para[in] pri_key
*                SM2 私钥值
*@para[in] pri_key_len
*                SM2 私钥长度
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_import_prikey(unsigned short sm2ID, unsigned char *pri_key, unsigned int pri_key_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (pri_key == NULL)
    {
        printf("[%s] %d :parameter pri_key is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (pri_key_len != SM2_PRIKEY_SIZE)
    {
        printf("[%s] %d :parameter pri_key_len(%d) should be %d bytes.\n", __func__, __LINE__, pri_key_len, SM2_PRIKEY_SIZE);
        rv = FAILED;
        goto end;
    }

    buf[0] = 0x80;
    buf[1] = 0xA8;
    buf[2] = 0x00;
    buf[3] = 0x00;

    apduBuf[dataLen++] = SM2_FILE_TAG;
    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);
    apduBuf[dataLen++] = 0x00;
    memcpy(apduBuf + dataLen, pri_key, pri_key_len);
    dataLen += pri_key_len;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

end:

    return rv;
}
/*
*@function tms_sm2_export_pubkey
*@brief 从指定文件中导出 SM2 公钥 
*@para[in] sm2ID
*                SM2 的文件 ID
*@para[out] pub_key
*                SM2 公钥值
*@para[out] pub_key_len
*                SM2 公钥长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_export_pubkey(unsigned short sm2ID, unsigned char *pub_key, unsigned int *pub_key_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (pub_key_len == NULL)
    {
        printf("[%s] %d :parameter pub_key_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (pub_key == NULL)
    { //返回实际响应长度
        *pub_key_len = SM2_PUBKEY_SIZE;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*pub_key_len < SM2_PUBKEY_SIZE)
        {
            printf("[%s] %d :pub_key_len(%d) is less than %d bytes. \n", __func__, __LINE__, *pub_key_len, SM2_PUBKEY_SIZE);
            rv = FAILED;
            goto end;
        }
    }

    *pub_key_len = 0;

    buf[0] = 0x80;
    buf[1] = 0xAC;
    buf[2] = 0x00;
    buf[3] = 0x00;

    apduBuf[dataLen++] = SM2_FILE_TAG;
    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    if (apdu.rx_len)
    {
        if (pub_key)
        {
            memcpy(pub_key, apdu.rx, apdu.rx_len);
        }

        if (pub_key_len)
        {
            *pub_key_len = apdu.rx_len;
        }
    }

end:

    return rv;
}
/*
*@function tms_sm2_encrypt
*@brief 使用指定文件中的 SM2 公钥加密数据
*           最大支持加密 2048 字节的数据
*@para[in] data
*                待加密的明文数据
*@para[in] data_len
*                待加密的明文数据长度
*@para[out] encrypted_data
*                加密结果
*@para[out] encrypted_data_len
*                加密结果长度
*@para[in] sm2ID
*                SM2 的文件 ID
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_encrypt(unsigned char *data, unsigned int data_len,
                    unsigned char *encrypted_data, unsigned int *encrypted_data_len,
                    unsigned short sm2ID)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char *encdata = NULL;
    unsigned int bak_len = 0;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0, off = 0, len = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (data == NULL)
    {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (data_len <= 0x00 || data_len > SM2_PLAIN_MAX)
    {
        printf("[%s] %d :parameter data_len(%d) should be less than or equal to %d bytes.\n", __func__, __LINE__, data_len, SM2_PLAIN_MAX);
        rv = FAILED;
        goto end;
    }

    if (encrypted_data_len == NULL)
    {
        printf("[%s] %d :parameter encrypted_data_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (encrypted_data == NULL)
    { //返回实际响应长度
        *encrypted_data_len = (data_len + SM2_CIPHER_ATTACHMENT);
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*encrypted_data_len < (data_len + SM2_CIPHER_ATTACHMENT))
        {
            printf("[%s] %d :encrypted_data_len(%d) is less than %d bytes. \n", __func__, __LINE__, *encrypted_data_len, (data_len + SM2_CIPHER_ATTACHMENT));
            rv = FAILED;
            goto end;
        }
    }
    bak_len = (*encrypted_data_len + 2);
    //printf("\nbak_len=%d", bak_len);
    encdata = (unsigned char *)malloc(bak_len);
    if (encdata == NULL)
    {
        printf("[%s] %d :encdata malloc error.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }
    buf[0] = 0x80;
    buf[1] = 0x40;
    buf[2] = PKG_FIRST;
    buf[3] = 0x00;

    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    while (off < data_len)
    {

        if ((data_len - off) > APDU_BODY_MAX_SIZE)
        {
            len = APDU_BODY_MAX_SIZE;
            buf[2] = PKG_MID; //mid block
        }
        else
        {
            len = (data_len - off);
            buf[2] = PKG_LAST; //last block
        }

        buf[4] = (unsigned char)len;
        memcpy(buf + APDU_HEADER_SIZE, data + off, len);
        off += len;

        apdu.tx = buf;
        apdu.tx_len = APDU_HEADER_SIZE + len;
        apdu.rx = encdata;
        apdu.rx_len = *encrypted_data_len;
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }

    *encrypted_data_len = apdu.rx_len;
    memcpy(encrypted_data, encdata, *encrypted_data_len);

end:
    if (encdata)
    {
        free(encdata);
        encdata = NULL;
    }
    return rv;
}
/*
*@function tms_sm2_decrypt
*@brief 使用指定文件中的 SM2 私钥解密数据
*           最大支持解密 2144 字节的数据
*@para[in] data
*                待解密的密文数据
*@para[in] data_len
*                待解密的密文数据长度
*@para[out] decrypted_data
*                解密结果
*@para[out] decrypted_data_len
*                解密结果长度
*@para[in] sm2ID
*                SM2 的文件 ID
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_decrypt(unsigned char *data, unsigned int data_len,
                    unsigned char *decrypted_data, unsigned int *decrypted_data_len,
                    unsigned short sm2ID)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char *decdata = NULL;
    unsigned int bak_len = 0;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0, off = 0, len = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (data == NULL)
    {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (data_len <= SM2_CIPHER_ATTACHMENT || data_len > SM2_CIPHER_MAX)
    {
        printf("[%s] %d :parameter data_len(%d) should be less than or equal to %d bytes.\n", __func__, __LINE__, data_len, SM2_CIPHER_MAX);
        rv = FAILED;
        goto end;
    }

    if (decrypted_data_len == NULL)
    {
        printf("[%s] %d :parameter decrypted_data_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (decrypted_data == NULL)
    { //返回实际响应长度
        *decrypted_data_len = (data_len - SM2_CIPHER_ATTACHMENT);
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*decrypted_data_len < (data_len - SM2_CIPHER_ATTACHMENT))
        {
            printf("[%s] %d :decrypted_data_len(%d) is less than %d bytes. \n", __func__, __LINE__, *decrypted_data_len, (data_len - SM2_CIPHER_ATTACHMENT));
            rv = FAILED;
            goto end;
        }
    }
    bak_len = (*decrypted_data_len + 2);
    decdata = (unsigned char *)malloc(bak_len);
    if (decdata == NULL)
    {
        printf("[%s] %d :decdata malloc error.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }
    buf[0] = 0x80;
    buf[1] = 0x42;
    buf[2] = PKG_FIRST;
    buf[3] = 0x00;

    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    while (off < data_len)
    {

        if ((data_len - off) > APDU_BODY_MAX_SIZE)
        {
            len = APDU_BODY_MAX_SIZE;
            buf[2] = PKG_MID; //mid block
        }
        else
        {
            len = (data_len - off);
            buf[2] = PKG_LAST; //last block
        }

        buf[4] = (unsigned char)len;
        memcpy(buf + APDU_HEADER_SIZE, data + off, len);
        off += len;

        apdu.tx = buf;
        apdu.tx_len = APDU_HEADER_SIZE + len;
        apdu.rx = decdata;
        apdu.rx_len = *decrypted_data_len;
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }

    *decrypted_data_len = apdu.rx_len;
    memcpy(decrypted_data, decdata, *decrypted_data_len);
end:
    if (decdata)
    {
        free(decdata);
        decdata = NULL;
    }
    return rv;
}
/*
*@function tms_sm2_with_sm3_signature
*@brief 使用指定文件中的 SM2 私钥签名数据
*           消息最大长度不超过 2048 字节
*@para[in] data
*                待签名的消息
*@para[in] data_len
*                待签名的消息的长度
*@para[out] sign_data
*                签名结果
*@para[out] sign_data_len
*                签名结果长度
*@para[in] sm2ID
*                SM2 的文件 ID
*@para[in] userid
*                用户 ID，16 字节
*                为 NULL 时使用 SM2 默认 ID
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_with_sm3_signature(unsigned char *data, unsigned int data_len,
                               unsigned char *sign_data, unsigned int *sign_data_len,
                               unsigned short sm2ID, unsigned char userid[16])
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    unsigned char default_id[] = {"1234567812345678"};
    int dataLen = 0, off = 0, len = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (data == NULL)
    {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (data_len <= 0x00)
    {
        printf("[%s] %d :parameter data_len(%d) is invalid.\n", __func__, __LINE__, data_len);
        rv = FAILED;
        goto end;
    }

    if (sign_data_len == NULL)
    {
        printf("[%s] %d :parameter sign_data_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (sign_data == NULL)
    { //返回实际响应长度
        *sign_data_len = SM2_SIGNATURE_LEN;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*sign_data_len < SM2_SIGNATURE_LEN)
        {
            printf("[%s] %d :sign_data_len(%d) is less than %d bytes. \n", __func__, __LINE__, *sign_data_len, SM2_SIGNATURE_LEN);
            rv = FAILED;
            goto end;
        }
    }

    *sign_data_len = 0;

    buf[0] = 0x80;
    buf[1] = 0x44;
    buf[2] = PKG_FIRST;
    buf[3] = 0x00;

    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);
    apduBuf[dataLen++] = (unsigned char)(SM2_USERID_SIZE >> 8);
    apduBuf[dataLen++] = (unsigned char)(SM2_USERID_SIZE & 0x00FF);
    if (userid)
    {
        memcpy(apduBuf + dataLen, userid, SM2_USERID_SIZE);
    }
    else
    {
        memcpy(apduBuf + dataLen, default_id, SM2_USERID_SIZE);
    }
    dataLen += SM2_USERID_SIZE;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    while (off < data_len)
    {

        if ((data_len - off) > APDU_BODY_MAX_SIZE)
        {
            len = APDU_BODY_MAX_SIZE;
            buf[2] = PKG_MID; //mid block
        }
        else
        {
            len = (data_len - off);
            buf[2] = PKG_LAST; //last block
        }

        buf[4] = (unsigned char)len;
        memcpy(buf + APDU_HEADER_SIZE, data + off, len);
        off += len;

        apdu.tx = buf;
        apdu.tx_len = APDU_HEADER_SIZE + len;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }

    if (apdu.rx_len)
    {
        if (sign_data)
        {
            memcpy(sign_data, apdu.rx, apdu.rx_len);
        }

        if (sign_data_len)
        {
            *sign_data_len = apdu.rx_len;
        }
    }

end:

    return rv;
}
/*
*@function tms_sm2_with_sm3_verify
*@brief 使用指定文件中的 SM2 公钥验证签名
*           消息最大长度不超过 2048 字节
*@para[in] data
*                待签名的消息
*@para[in] data_len
*                待签名的消息的长度
*@para[in] sign_data
*                签名结果
*@para[in] sign_data_len
*                签名结果长度
*@para[in] sm2ID
*                SM2 的文件 ID
*@para[in] userid
*                用户 ID，16 字节
*                为 NULL 时使用 SM2 默认 ID
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_with_sm3_verify(unsigned char *data, unsigned int data_len,
                            unsigned char *sign_data, unsigned int sign_data_len,
                            unsigned short sm2ID, unsigned char userid[16])
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    unsigned char default_id[] = {"1234567812345678"};
    int dataLen = 0, off = 0, len = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (data == NULL)
    {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (data_len <= 0x00)
    {
        printf("[%s] %d :parameter data_len(%d) is invalid.\n", __func__, __LINE__, data_len);
        rv = FAILED;
        goto end;
    }

    if (sign_data == NULL)
    {
        printf("[%s] %d :parameter sign_data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (sign_data_len != SM2_SIGNATURE_LEN)
    {
        printf("[%s] %d :parameter sign_data_len(%d) should be %d bytes.\n", __func__, __LINE__, sign_data_len, SM2_SIGNATURE_LEN);
        rv = FAILED;
        goto end;
    }

    buf[0] = 0x80;
    buf[1] = 0x48;
    buf[2] = PKG_FIRST;
    buf[3] = 0x00;

    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);
    memcpy(apduBuf + dataLen, sign_data, sign_data_len);
    dataLen += sign_data_len;
    apduBuf[dataLen++] = (unsigned char)(SM2_USERID_SIZE >> 8);
    apduBuf[dataLen++] = (unsigned char)(SM2_USERID_SIZE & 0x00FF);
    if (userid)
    {
        memcpy(apduBuf + dataLen, userid, SM2_USERID_SIZE);
    }
    else
    {
        memcpy(apduBuf + dataLen, default_id, SM2_USERID_SIZE);
    }
    dataLen += SM2_USERID_SIZE;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    while (off < data_len)
    {

        if ((data_len - off) > APDU_BODY_MAX_SIZE)
        {
            len = APDU_BODY_MAX_SIZE;
            buf[2] = PKG_MID; //mid block
        }
        else
        {
            len = (data_len - off);
            buf[2] = PKG_LAST; //last block
        }

        buf[4] = (unsigned char)len;
        memcpy(buf + APDU_HEADER_SIZE, data + off, len);
        off += len;

        apdu.tx = buf;
        apdu.tx_len = APDU_HEADER_SIZE + len;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }

end:

    return rv;
}
/*
*@function tms_sm2_signature
*@brief 使用指定文件中的SM2私钥对摘要计算签名数据
*@para[in] digest
*                待签名的摘要消息
*@para[in] digest_len
*                待签名的摘要消息的长度
*@para[out] sign_data
*                签名结果
*@para[out] sign_data_len
*                签名结果长度
*@para[in] sm2ID
*                SM2 的文件 ID
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_signature(unsigned char *digest, unsigned int digest_len,
                      unsigned char *sign_data, unsigned int *sign_data_len,
                      unsigned short sm2ID)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (digest == NULL)
    {
        printf("[%s] %d :parameter digest is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (digest_len != SM3_HASH_SIZE)
    {
        printf("[%s] %d :parameter digest_len(%d) is invalid.\n", __func__, __LINE__, digest_len);
        rv = FAILED;
        goto end;
    }

    if (sign_data_len == NULL)
    {
        printf("[%s] %d :parameter sign_data_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (sign_data == NULL)
    { //返回实际响应长度
        *sign_data_len = SM2_SIGNATURE_LEN;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*sign_data_len < SM2_SIGNATURE_LEN)
        {
            printf("[%s] %d :sign_data_len(%d) is less than %d bytes. \n", __func__, __LINE__, *sign_data_len, SM2_SIGNATURE_LEN);
            rv = FAILED;
            goto end;
        }
    }

    *sign_data_len = 0;

    buf[0] = 0x80;
    buf[1] = 0x46;
    buf[2] = 0x00;
    buf[3] = 0x00;

    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);
    memcpy(apduBuf + dataLen, digest, digest_len);
    dataLen += digest_len;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    if (apdu.rx_len)
    {
        if (sign_data)
        {
            memcpy(sign_data, apdu.rx, apdu.rx_len);
        }

        if (sign_data_len)
        {
            *sign_data_len = apdu.rx_len;
        }
    }

end:

    return rv;
}
/*
*@function tms_sm2_verify
*@brief 使用指定文件中的SM2公钥验证签名
*@para[in] digest
*                待签名的摘要消息
*@para[in] digest_len
*                待签名的摘要消息的长度
*@para[in] sign_data
*                签名结果
*@para[in] sign_data_len
*                签名结果长度
*@para[in] sm2ID
*                SM2 的文件 ID
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_verify(unsigned char *digest, unsigned int digest_len,
                   unsigned char *sign_data, unsigned int sign_data_len,
                   unsigned short sm2ID)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (digest == NULL)
    {
        printf("[%s] %d :parameter digest is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (digest_len != SM3_HASH_SIZE)
    {
        printf("[%s] %d :parameter digest_len(%d) is invalid.\n", __func__, __LINE__, digest_len);
        rv = FAILED;
        goto end;
    }

    if (sign_data == NULL)
    {
        printf("[%s] %d :parameter sign_data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (sign_data_len != SM2_SIGNATURE_LEN)
    {
        printf("[%s] %d :parameter sign_data_len(%d) should be %d bytes.\n", __func__, __LINE__, sign_data_len, SM2_SIGNATURE_LEN);
        rv = FAILED;
        goto end;
    }

    buf[0] = 0x80;
    buf[1] = 0x4A;
    buf[2] = 0x00;
    buf[3] = 0x00;

    apduBuf[dataLen++] = (unsigned char)(sm2ID >> 8);
    apduBuf[dataLen++] = (unsigned char)(sm2ID & 0x00FF);
    memcpy(apduBuf + dataLen, sign_data, sign_data_len);
    dataLen += sign_data_len;
    memcpy(apduBuf + dataLen, digest, digest_len);
    dataLen += digest_len;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

end:

    return rv;
}
/*
*@function tms_sm2_ext_encrypt
*@brief 使用外部SM2公钥加密数据
*           最大支持加密2048字节的数据
*@para[in] data
*                待加密的明文数据
*@para[in] data_len
*                待加密的明文数据长度
*@para[out] encrypted_data
*                密文结果
*@para[out] encrypted_data_len
*                密文结果长度
*@para[in] pub_key
*                公钥值
*@para[in] pub_key_len
*                公钥长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_ext_encrypt(unsigned char *data, unsigned int data_len,
                        unsigned char *encrypted_data, unsigned int *encrypted_data_len,
                        unsigned char *pub_key, unsigned int pub_key_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    unsigned char *encdata = NULL;
    unsigned int bak_len = 0;
    int dataLen = 0, off = 0, len = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (data == NULL)
    {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (data_len <= 0x00 || data_len > SM2_PLAIN_MAX)
    {
        printf("[%s] %d :parameter data_len(%d) should be less than or equal to %d bytes.\n", __func__, __LINE__, data_len, SM2_PLAIN_MAX);
        rv = FAILED;
        goto end;
    }

    if (pub_key == NULL)
    {
        printf("[%s] %d :parameter pub_key is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (pub_key_len != SM2_PUBKEY_SIZE)
    {
        printf("[%s] %d :parameter pub_key_len(%d) should be %d bytes.\n", __func__, __LINE__, pub_key_len, SM2_PUBKEY_SIZE);
        rv = FAILED;
        goto end;
    }

    if (encrypted_data_len == NULL)
    {
        printf("[%s] %d :parameter encrypted_data_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (encrypted_data == NULL)
    { //返回实际响应长度
        *encrypted_data_len = (data_len + SM2_CIPHER_ATTACHMENT);
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*encrypted_data_len < (data_len + SM2_CIPHER_ATTACHMENT))
        {
            printf("[%s] %d :encrypted_data_len(%d) is less than %d bytes. \n", __func__, __LINE__, *encrypted_data_len, (data_len + SM2_CIPHER_ATTACHMENT));
            rv = FAILED;
            goto end;
        }
    }
    bak_len = (*encrypted_data_len + 2);
    encdata = (unsigned char *)malloc(bak_len);
    if (encdata == NULL)
    {
        printf("[%s] %d :encdata malloc error.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }
    buf[0] = 0x80;
    buf[1] = 0x40;
    buf[2] = PKG_FIRST;
    buf[3] = 0x01;

    memcpy(apduBuf + dataLen, pub_key, pub_key_len);
    dataLen += pub_key_len;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    while (off < data_len)
    {

        if ((data_len - off) > APDU_BODY_MAX_SIZE)
        {
            len = APDU_BODY_MAX_SIZE;
            buf[2] = PKG_MID; //mid block
        }
        else
        {
            len = (data_len - off);
            buf[2] = PKG_LAST; //last block
        }

        buf[4] = (unsigned char)len;
        memcpy(buf + APDU_HEADER_SIZE, data + off, len);
        off += len;

        apdu.tx = buf;
        apdu.tx_len = APDU_HEADER_SIZE + len;
        apdu.rx = encdata;
        apdu.rx_len = *encrypted_data_len;
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }

    *encrypted_data_len = apdu.rx_len;
    memcpy(encrypted_data, encdata, *encrypted_data_len);
end:
    if (encdata)
    {
        free(encdata);
        encdata = NULL;
    }
    return rv;
}
/*
*@function tms_sm2_ext_decrypt
*@brief 使用外部SM2私钥解密数据
*           最大支持解密2144字节的数据
*@para[in] data
*                待解密的密文数据
*@para[in] data_len
*                待解密的密文数据长度
*@para[out] decrypted_data
*                解密后的明文数据
*@para[out] decrypted_data_len
*                解密后的明文数据长度
*@para[in] pri_key
*                私钥
*@para[in] pri_key_len
*                私钥长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_ext_decrypt(unsigned char *data, unsigned int data_len,
                        unsigned char *decrypted_data, unsigned int *decrypted_data_len,
                        unsigned char *pri_key, unsigned int pri_key_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    unsigned char *decdata = NULL;
    unsigned int bak_len = 0;
    int dataLen = 0, off = 0, len = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (data == NULL)
    {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (data_len <= SM2_CIPHER_ATTACHMENT || data_len > SM2_CIPHER_MAX)
    {
        printf("[%s] %d :parameter data_len(%d) should be less than or equal to %d bytes.\n", __func__, __LINE__, data_len, SM2_CIPHER_MAX);
        rv = FAILED;
        goto end;
    }

    if (pri_key == NULL)
    {
        printf("[%s] %d :parameter pri_key is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (pri_key_len != SM2_PRIKEY_SIZE)
    {
        printf("[%s] %d :parameter pri_key_len(%d) should be less than or equal to %d bytes.\n", __func__, __LINE__, pri_key_len, SM2_PRIKEY_SIZE);
        rv = FAILED;
        goto end;
    }

    if (decrypted_data_len == NULL)
    {
        printf("[%s] %d :parameter decrypted_data_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (decrypted_data == NULL)
    { //返回实际响应长度
        *decrypted_data_len = (data_len - SM2_CIPHER_ATTACHMENT);
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*decrypted_data_len < (data_len - SM2_CIPHER_ATTACHMENT))
        {
            printf("[%s] %d :decrypted_data_len(%d) is less than %d bytes. \n", __func__, __LINE__, *decrypted_data_len, (data_len - SM2_CIPHER_ATTACHMENT));
            rv = FAILED;
            goto end;
        }
    }
    bak_len = (*decrypted_data_len + 2);
    decdata = (unsigned char *)malloc(bak_len);
    if (decdata == NULL)
    {
        printf("[%s] %d :decdata malloc error.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }
    buf[0] = 0x80;
    buf[1] = 0x42;
    buf[2] = PKG_FIRST;
    buf[3] = 0x01;

    apduBuf[dataLen++] = 0x00;
    memcpy(apduBuf + dataLen, pri_key, pri_key_len);
    dataLen += pri_key_len;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    while (off < data_len)
    {

        if ((data_len - off) > APDU_BODY_MAX_SIZE)
        {
            len = APDU_BODY_MAX_SIZE;
            buf[2] = PKG_MID; //mid block
        }
        else
        {
            len = (data_len - off);
            buf[2] = PKG_LAST; //last block
        }

        buf[4] = (unsigned char)len;
        memcpy(buf + APDU_HEADER_SIZE, data + off, len);
        off += len;

        apdu.tx = buf;
        apdu.tx_len = APDU_HEADER_SIZE + len;
        apdu.rx = decdata;
        apdu.rx_len = *decrypted_data_len;
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }

    *decrypted_data_len = apdu.rx_len;
    memcpy(decrypted_data, decdata, *decrypted_data_len);
end:
    if (decdata)
    {
        free(decdata);
        decdata = NULL;
    }
    return rv;
}
/*
*@function tms_sm2_ext_signature
*@brief 使用外部SM2私钥签名数据
*@para[in] digest
*                待签名的摘要消息
*@para[in] data_len
*               待签名的摘要消息长度
*@para[out] sign_data
*                签名结果
*@para[out] sign_data_len
*                签名结果长度
*@para[in] pri_key
*                私钥
*@para[in] pri_key_len
*                私钥长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_ext_signature(unsigned char *digest, unsigned int digest_len,
                          unsigned char *sign_data, unsigned int *sign_data_len,
                          unsigned char *pri_key, unsigned int pri_key_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (digest == NULL)
    {
        printf("[%s] %d :parameter digest is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (digest_len != SM3_HASH_SIZE)
    {
        printf("[%s] %d :parameter digest_len(%d) is invalid.\n", __func__, __LINE__, digest_len);
        rv = FAILED;
        goto end;
    }

    if (pri_key == NULL)
    {
        printf("[%s] %d :parameter pri_key is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (pri_key_len != SM2_PRIKEY_SIZE)
    {
        printf("[%s] %d :parameter pri_key_len(%d) should be less than or equal to %d bytes.\n", __func__, __LINE__, pri_key_len, SM2_PRIKEY_SIZE);
        rv = FAILED;
        goto end;
    }

    if (sign_data_len == NULL)
    {
        printf("[%s] %d :parameter sign_data_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (sign_data == NULL)
    { //返回实际响应长度
        *sign_data_len = SM2_SIGNATURE_LEN;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*sign_data_len < SM2_SIGNATURE_LEN)
        {
            printf("[%s] %d :sign_data_len(%d) is less than %d bytes. \n", __func__, __LINE__, *sign_data_len, SM2_SIGNATURE_LEN);
            rv = FAILED;
            goto end;
        }
    }

    *sign_data_len = 0;

    buf[0] = 0x80;
    buf[1] = 0x46;
    buf[2] = 0x00;
    buf[3] = 0x01;

    apduBuf[dataLen++] = 0x00;
    memcpy(apduBuf + dataLen, pri_key, pri_key_len);
    dataLen += pri_key_len;
    memcpy(apduBuf + dataLen, digest, digest_len);
    dataLen += digest_len;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    if (apdu.rx_len)
    {
        if (sign_data)
        {
            memcpy(sign_data, apdu.rx, apdu.rx_len);
        }

        if (sign_data_len)
        {
            *sign_data_len = apdu.rx_len;
        }
    }

end:

    return rv;
}
/*
*@function tms_sm2_ext_verify
*@brief 使用外部SM2 公钥验证签名数据
*@para[in] digest
*                待签名的摘要消息
*@para[in] data_len
*               待签名的摘要消息长度
*@para[in] sign_data
*                签名结果
*@para[in] sign_data_len
*                签名结果长度
*@para[in] pub_key
*                私钥
*@para[in] pub_key_len
*                私钥长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sm2_ext_verify(unsigned char *digest, unsigned int digest_len,
                       unsigned char *sign_data, unsigned int sign_data_len,
                       unsigned char *pub_key, unsigned int pub_key_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (digest == NULL)
    {
        printf("[%s] %d :parameter digest is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (digest_len != SM3_HASH_SIZE)
    {
        printf("[%s] %d :parameter digest_len(%d) is invalid.\n", __func__, __LINE__, digest_len);
        rv = FAILED;
        goto end;
    }

    if (pub_key == NULL)
    {
        printf("[%s] %d :parameter pub_key is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (pub_key_len != SM2_PUBKEY_SIZE)
    {
        printf("[%s] %d :parameter pub_key_len(%d) should be %d bytes.\n", __func__, __LINE__, pub_key_len, SM2_PUBKEY_SIZE);
        rv = FAILED;
        goto end;
    }

    if (sign_data == NULL)
    {
        printf("[%s] %d :parameter sign_data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (sign_data_len != SM2_SIGNATURE_LEN)
    {
        printf("[%s] %d :parameter sign_data_len(%d) should be %d bytes.\n", __func__, __LINE__, sign_data_len, SM2_SIGNATURE_LEN);
        rv = FAILED;
        goto end;
    }

    buf[0] = 0x80;
    buf[1] = 0x4A;
    buf[2] = 0x00;
    buf[3] = 0x01;

    memcpy(apduBuf + dataLen, pub_key, pub_key_len);
    dataLen += pub_key_len;
    memcpy(apduBuf + dataLen, sign_data, sign_data_len);
    dataLen += sign_data_len;
    memcpy(apduBuf + dataLen, digest, digest_len);
    dataLen += digest_len;

    buf[4] = dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

end:

    return rv;
}
