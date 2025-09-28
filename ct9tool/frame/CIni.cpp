#include "CIni.h"
CIni::CIni()
{
}
CIni::~CIni()
{
}

int CIni::myisspace(char *p, char *buf)
{
    int begin = 0;
    int end = strlen(p) - 1;
    int len = 0;
    if (p == NULL || buf == NULL)
    {
        return -1;
    }
    while (isspace(p[begin]) && p[begin] != '\0') //��ǰ�ַ�Ϊ�ո��Ҳ����ַ�����β
    {
        begin++;
    }
    while (isspace(p[end]) && p[end] != '\0') //��ǰ�ַ�Ϊ�ո��Ҳ����ַ�����β
    {
        end--;
    }
    len = end - begin + 1;
    strncpy(buf, p + begin, len);
    buf[len] = '\0'; // �����ַ���������'\0'
    return 0;
}

int CIni::ReadCfgFile(char *CfgFile, char *key, char *value, int *valueLen)
{
    FILE *fp = NULL;
    char lineBuf[128] = {0};
    char valueBuf[128] = {0};
    char *tmp = NULL;
    int ret = 0;
    int flag = 0;

    if (CfgFile == NULL || key == NULL ||
        value == NULL || valueLen == NULL)
    {
        return -1;
    }
    fp = fopen(CfgFile, "rb");
    if (NULL == fp)
    {
        perror("CfgFile fopen");
        ret = -2;
        goto End;
    }

    while (!feof(fp))
    {
        if (fgets(lineBuf, sizeof(lineBuf), fp) == NULL) //��һ�����ݣ����ж��Ƿ��ļ���β
        {
            break;
        }
        tmp = strstr(lineBuf, key);

        if (tmp == NULL)
        {
            continue; //��һ��û��keyֵ������������һ��û�У���������ѭ����continue����������break
        }
        else
        {
            tmp = strstr(lineBuf, "=");
            ; //����������ʼ��

            if (tmp == NULL)
            {
                continue; //��һ��û��=ֵ������������һ��û�У���������ѭ����continue����������break
            }

            tmp = tmp + strlen("="); //����������ʼ��

            ret = myisspace(tmp, valueBuf); //����ʹ����ͷ��ģ��ͨ��isspace������ȡ���ַ�������Ļ�����fgets�õ�������value�ַ���valueLen���ȿ��ܰ������з�\r\n
            if (ret != 0)
            {
                continue; //��һ��û��=ֵ������������һ��û�У���������ѭ����continue����������break
            }

            *valueLen = strlen(valueBuf);
            strcpy(value, valueBuf);
            flag = 1;
            break;
        }
    }

    if (flag == 0)
    {
        //printf("�����ļ���û��%s��Ϊkeyֵ\n", key);
        ret = -3;
        goto End;
    }

End:
    if (fp != NULL)
    {
        fclose(fp);
        fp = NULL;
        memset(lineBuf, 0, 128);
        memset(valueBuf, 0, 128);
    }

    return ret;
}

int CIni::WriteCfgFile(char *CfgFile, char *key, char *value)
{
    FILE *fp = NULL;
    char lineBuf[128] = {0};
    char valueBuf[128] = {0};
    char fileBuf[SIZE] = {0};

    char *tmp = NULL;
    long fileSize = 0;
    int ret = 0;
    int flag = 0;
    if (CfgFile == NULL || key == NULL || value == NULL)
    {
        return -1;
    }
    fp = fopen(CfgFile, "r+"); //��Ϊ����д������+���Ǳ����
    if (NULL == fp)
    {
        fp = fopen(CfgFile, "w+"); //�����ڸ��ļ��Ļ����������ļ�
        if (NULL == fp)
        {
            ret = -2;
            goto End;
        }
    }
    //��ȡ�ļ���С
    fseek(fp, 0, SEEK_END);
    fileSize = ftell(fp);
    rewind(fp); //���ָ�����ͷ
    if (fileSize > SIZE)
    {
        //printf((char*)"�ļ���С����%ld��֧��\n",fileSize);
        ret = -3;
        goto End;
    }
    while (!feof(fp))
    {
        if (fgets(lineBuf, sizeof(lineBuf), fp) == NULL) //��һ�����ݣ����ж��Ƿ��ļ���β
        {
            break;
        }
        tmp = strstr(lineBuf, key);
        if (tmp == NULL) //���в�����key
        {
            strcat(fileBuf, lineBuf);
            continue; //��һ��û��keyֵ������������һ��û�У���������ѭ����continue����������break
        }
        else //���а���key
        {

            sprintf(lineBuf, "%s = %s\n", key, value); //�ǵ��ֶ���'\n'
            strcat(fileBuf, lineBuf);
            flag = 1;
        }
    }

    if (flag == 0) //�ļ���û�ж�Ӧ��key��ֱ�ӽ�K_Vֵ׷�ӵ��ļ����
    {
        fprintf(fp, "%s = %s\n", key, value); //��ʱ����Ѿ����ļ���β,�ǵ��ֶ���'\n'
    }
    else //�ļ�����keyֵ����ر��ļ���������ɵ�fileBufֵд���ļ�
    {
        if (fp != NULL)
        {
            fclose(fp);
            fp = NULL;
        }
        fp = fopen(CfgFile, "w+"); //�����ԭ���ļ���ա�
        if (NULL == fp)
        {
            ret = -4;
            goto End;
        }

        fputs(fileBuf, fp); //����д�ļ�����
    }

End:
    if (fp != NULL)
    {
        fclose(fp);
        fp = NULL;
    }

    return ret;
}