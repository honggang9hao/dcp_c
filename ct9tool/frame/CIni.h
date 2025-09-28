#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//#define CfgFileName "../Config.ini"   //����д�������ļ�
#define SIZE 128 * 1024 //�����ļ���С
class CIni
{
public:
    CIni();
    ~CIni();

public:
    //ReadCfgFile��ȡini�����ļ�
    int ReadCfgFile(char *CfgFile, char *key, char *value, int *valueLen);

    //myisspace����ͷ�����ͣ���ȡһ���ַ����еĴ��ַ�����
    int myisspace(char *p, char *buf);

    //WriteCfgFile�޸�ini�����ļ�
    int WriteCfgFile(char *CfgFile, char *key, char *value);
};