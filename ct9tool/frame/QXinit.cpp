#include "QXinit.h"
#include <termios.h> /* POSIX terminal control definitions */
#include <fcntl.h>   /* File control definitions */
#include <string>
#include "../frame/sys_init.h"
#include "../CWin/driver.h"

using namespace std;

IQXZDInterfaces::IQXZDInterfaces()
{
    Init();
}
IQXZDInterfaces::~IQXZDInterfaces()
{
}
void IQXZDInterfaces::Init(void)
{
    ISysConfig tmpsys;
    for (size_t i = 0; i < QXZDCOUT; i++)
    {
        sprintf(S_QXData[i].QXname, "FFFF");
    }

    for (size_t i = 1; i <= QXZDCOUT; i++)
    {
        if (tmpsys.Sys_ZDNameGet(i, S_QXData[i - 1].QXname) < 0)
            break;
        m_Frame_head.QXCout = i;
    }
    memset(m_DelQXpos, 0xff, 20);
    memset(m_QXzdStatus, 0x00, 20);
    m_DelQXpos[0] = 31;
    m_DelQXpos[1] = 32;
    m_DelQXpos[2] = 33;
    m_DelQXpos[3] = 34;
    m_DelQXpos[4] = 35;
    sprintf(m_Frame_head.Version, "001");
    sprintf(m_Frame_head.QZ, m_defpam_t.baseinfo.qz);
    sprintf(m_Frame_head.LAT, "394827");
    sprintf(m_Frame_head.LONG, "1162815");
    sprintf(m_Frame_head.Altitude, "00313");
    sprintf(m_Frame_head.Service_type, "03");
    sprintf(m_Frame_head.Equidenf, m_defpam_t.baseinfo.devtype);
    sprintf(m_Frame_head.EquID, "%03d", m_defpam_t.baseinfo.id);
    sprintf(m_Frame_head.Date, "20220210165800");
    sprintf(m_Frame_head.Frameidenf, "001");
    //m_Frame_head.QXCout = 32;
    m_Frame_head.StatCout = 2;
    m_MinRainCout = 0;
    //Sys_ZDNameGet();
}

/**************************************************************** 
 * 函数名：      QXZDTransform 气象数据转气象字典
 * 入口参数：    data：气象数据 len：气象数据长度 ZD：字典数据 ZDlen：字典数据长度
 * 返回值：      成功返回  0  
 *             否则返回   其他 
 *****************************************************************/
int IQXZDInterfaces::QXZDTransform(char *data, int len, char *ZD, int *ZDlen)
{
    int ret = 0, datapos = 15, lentmp = 0;
    string aname;
    size_t k = 0, j = 0;
    char zdsbuf[2048] = {0};
    char zdbuf[1024] = {0};
    char tmpbuf[512] = {0};
    char tmpbuf2[512] = {0};
    if (len == 0 || len < 200)
    {
        ret = 0;
        printf("\n error qx=%s  \n", k); //气象数据字节数不够，解析异常
        return 0;
    }
    DcpBufRHeadInit();
    memcpy(m_Frame_head.Date, data, 14);

    for (size_t i = 15; i < len; i++)
    {
        if (data[i] == ' ' || i == len - 1)
        {
            j++;
            memset(tmpbuf, 0x00, 128);
            if (i == len - 1)
                memcpy(tmpbuf, &data[datapos], i - datapos + 1); //最后一个字节拷贝
            else
                memcpy(tmpbuf, &data[datapos], i - datapos);
            datapos = i + 1;
            //printf("\n break name=%s \n", S_QXData[k].QXname);
            if (strcmp(S_QXData[k].QXname, "FFFF") == 0)
            {
                printf("\n break k=%d  \n", k);
                break;
            }
            if (j == m_DelQXpos[0] ||
                j == m_DelQXpos[1] ||
                j == m_DelQXpos[2] ||
                j == m_DelQXpos[3] ||
                j == m_DelQXpos[4])
            {
                // printf("\n continue k=%d %s \n", j, tmpbuf);
                continue;
            }
            memset(tmpbuf2, 0x00, 128);
            Getqxdata(tmpbuf, k, tmpbuf2);
            //printf("\nk=%d %s ", k, tmpbuf);
            lentmp += sprintf(zdbuf + lentmp, "%s", tmpbuf2);
            k++;
        }
    }
    printf("-----bufr ok m_MinRainCout=%d\n", m_MinRainCout);
    if (m_MinRainCout == 4)
    {

        DcpBufRInit();
        //m_MinRainCout = 0;
    }
    //printf("\nAAQX=%s \nQXlen=%d len=%d\n", zdbuf, lentmp, len);
    lentmp = 0;
    lentmp += sprintf(zdsbuf, "BG,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%03d,%02d,",
                      m_Frame_head.Version,
                      m_Frame_head.QZ,
                      m_Frame_head.LAT,
                      m_Frame_head.LONG,
                      m_Frame_head.Altitude,
                      m_Frame_head.Service_type,
                      m_Frame_head.Equidenf,
                      m_Frame_head.EquID,
                      m_Frame_head.Date,
                      m_Frame_head.Frameidenf,
                      m_Frame_head.QXCout,
                      m_Frame_head.StatCout);

    lentmp += sprintf(zdsbuf + lentmp, "%s", zdbuf);
    for (size_t i = 0; i < m_Frame_head.QXCout; i++)
    {
        lentmp += sprintf(zdsbuf + lentmp, "%d", m_QXZDStatus[i]);
    }
    lentmp += sprintf(zdsbuf + lentmp, ",z,1,rL,1,");
    uint32_t add = 0;
    for (size_t i = 0; i < lentmp; i++)
    {
        add += zdsbuf[i];
    }
    lentmp += sprintf(zdsbuf + lentmp, "%04d,ED", add % 10000);
    printf("\nAAQX=%s \nQXlen=%d\n", zdsbuf, lentmp);
    memcpy(ZD, zdsbuf, lentmp);
    //*ZD = &zdsbuf[0];
    *ZDlen = lentmp;
    return ret;
}

/**************************************************************** 
 * 函数名：      Getqxdata 字典解析
 * 入口参数：    data：气象数据 k：字典位置 ZD：字典数据 buf：字典数据
 * 返回值：      无 
 *             
 *****************************************************************/
void IQXZDInterfaces::Getqxdata(char *data, int k, char *buf)
{
    int subtmp = 0;
    //printf("QXname %d =%s", k, S_QXData[k].QXname);
    if (strcmp(S_QXData[k].QXname, "AAA") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);

        m_bufr4.Temperature.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Temperature.Data, &t, 2);

        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AAAa") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AAAa24") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AAAb") == 0)
    {
        if (data[0] == '/')
            data[0] = '0';
        sprintf(buf, "%s,%s,", S_QXData[k].QXname, data);
    }
    if (strcmp(S_QXData[k].QXname, "AAAc") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AAAc24") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AAAd") == 0)
    {
        if (data[0] == '/')
            data[0] = '0';
        sprintf(buf, "%s,%s,", S_QXData[k].QXname, data);
    }
    if (strcmp(S_QXData[k].QXname, "AAAi") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AAAk24") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "ADA") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);

        m_bufr4.Humidity.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Humidity.Data, &t, 2);

        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "ADAc") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "ADAd") == 0)
    {
        if (data[0] == '/')
            data[0] = '0';
        sprintf(buf, "%s,%s,", S_QXData[k].QXname, data);
    }
    if (strcmp(S_QXData[k].QXname, "ADAi") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "ADB") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "ADC") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEA") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEB") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        m_bufr4.Wind_Direction_1M.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Wind_Direction_1M.Data, &t, 2);

        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEBi") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEC") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        m_bufr4.Wind_Direction_2M.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Wind_Direction_2M.Data, &t, 2);

        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AED") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        m_bufr4.Wind_Direction_10M.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Wind_Direction_10M.Data, &t, 2);

        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEEb") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEF") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEGa") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEH") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AEI") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFA") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFAa") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFAe") == 0)
    {
        subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFAe12") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFAe6") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFAf") == 0)
    {
        if (data[0] == '/')
            data[0] = '0';
        sprintf(buf, "%s,%s,", S_QXData[k].QXname, data);
    }
    if (strcmp(S_QXData[k].QXname, "AFB") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        m_bufr4.Wind_Speed_1M.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Wind_Speed_1M.Data, &t, 2);

        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFBi") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFC") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        m_bufr4.Wind_Speed_2M.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Wind_Speed_2M.Data, &t, 2);

        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFD") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        m_bufr4.Wind_Speed_10M.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Wind_Speed_10M.Data, &t, 2);

        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFDa") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AFDb") == 0)
    {
        if (data[0] == '/')
            data[0] = '0';
        sprintf(buf, "%s,%s,", S_QXData[k].QXname, data);
    }
    if (strcmp(S_QXData[k].QXname, "AGA") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);

        m_bufr4.Pressure.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Pressure.Data, &t, 2);

        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AGAa") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AGAb") == 0)
    {
        if (data[0] == '/')
            data[0] = '0';
        sprintf(buf, "%s,%s,", S_QXData[k].QXname, data);
    }
    if (strcmp(S_QXData[k].QXname, "AGAc") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AGAd") == 0)
    {
        if (data[0] == '/')
            data[0] = '0';
        sprintf(buf, "%s,%s,", S_QXData[k].QXname, data);
    }
    if (strcmp(S_QXData[k].QXname, "AGAk24") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AGAk3") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AGB") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);

        m_bufr4.Sea_Level_Pressure.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.Sea_Level_Pressure.Data, &t, 2);

        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AHA") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        char temp[5] = {0}, pos = 0;

        memcpy(temp, &m_Frame_head.Date[10], 2);
        pos = atoi(temp) % 5;
        printf("-----m_MinRainCout=%d ,pos=%d \n", m_MinRainCout, pos);
        if (pos == 0)
            m_MinRainCout = 0;
        else
            m_MinRainCout++;
        printf("-----m_MinRainCout=%d ,pos=%d \n", m_MinRainCout, pos);
        m_bufr4.MinRain[pos].Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.MinRain[pos].Data, &t, 2);

        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AHB") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);

        m_bufr4.TotalRain.Quality = 0x00;
        uint16 t = (uint16)subtmp;
        memcpy(m_bufr4.TotalRain.Data, &t, 2);

        sprintf(buf, "%s,%04d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AHB12") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AHB24") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AHB3") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AHB6") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AHL") == 0)
    {
        for (size_t i = 0; i < 120; i++)
        {
            if (data[i] == '/') //'\n'
                data[i] = '0';
            if (data[i] == 0x0a || data[i] == 0x0d)
            {
                memcpy(&data[i], &data[i + 1], 122 - i);
                i--;
            }
        }
        sprintf(buf, "%s,%s,", S_QXData[k].QXname, data);
    }
    if (strcmp(S_QXData[k].QXname, "AZG") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%05d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AZJ") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%07d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AZT") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AZV") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%03d,", S_QXData[k].QXname, subtmp);
    }
    if (strcmp(S_QXData[k].QXname, "AZW") == 0)
    {
        if (data[0] == '/')
            subtmp = 0;
        else
            subtmp = atoi(data);
        sprintf(buf, "%s,%06d,", S_QXData[k].QXname, subtmp);
    }

    //
}

/**************************************************************** 
 * 函数名：      Getqxdata 字典解析
 * 入口参数：    data：气象数据 k：字典位置 ZD：字典数据 buf：字典数据
 * 返回值：      无 
 *             
 *****************************************************************/
/*
int IQXZDInterfaces::ReadFileQXData(char *startdate, char *enddate, char *data, int *len)
{
    //2012-07-24,20:00:00,2012-07-24,21:00:00

    char filename[50] = {0};
    char year[15] = {0x00};
    *len = 0;
    memcpy(year, startdate, 10);
    uint32_t startmin, endmin;
    printf("%d %d %d %d ", (enddate[11] - 0x30) * 10 * 60,
           (enddate[12] - 0x30) * 60,
           (enddate[14] - 0x30) * 10,
           enddate[15] - 0x30);
    startmin = (startdate[11] - 0x30) * 10 * 60 + (startdate[12] - 0x30) * 60 + (startdate[14] - 0x30) * 10 + (startdate[15] - 0x30);
    endmin = (enddate[11] - 0x30) * 10 * 60 + (enddate[12] - 0x30) * 60 + (enddate[14] - 0x30) * 10 + (enddate[15] - 0x30);
    snprintf(filename, 50, "%slogqx-%s.txt", DATA_DIR1, year);
    printf("filename %s startmin=%d endmin=%d\n", filename, startmin, endmin);
    if (startmin == endmin)
    {
        endmin += 60;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("open file fail\n");
        return 1;
    }

    char line[1024];
    uint32_t ontime;
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (line[0] == '2' && line[1] == '0')
        {

            ontime = (line[11] - 0x30) * 10 * 60 + (line[12] - 0x30) * 60 + (line[14] - 0x30) * 10 + (line[15] - 0x30);
            if (ontime >= startmin && ontime < endmin)
            {
                //printf("%s\n", line);
                if (fgets(line, sizeof(line), file) != NULL)
                {
                    //printf("%s\n", line);
                    *len += sprintf(data + *len, "%s", line);
                    //*len += sprintf(data, "%s\n", line);
                    //printf("%d\n", len);
                }
                else
                {
                    printf("fclose\n");
                    fclose(file);
                    return 0;
                }
            }
        }
    }

    fclose(file);
    return 0;
}
*/
void IQXZDInterfaces::DcpBufRHeadInit(void)
{
    m_bufr4.Pressure.Quality = 0x08;
    m_bufr4.Sea_Level_Pressure.Quality = 0x08;
    m_bufr4.Temperature.Quality = 0x08;
    m_bufr4.Humidity.Quality = 0x08;
    m_bufr4.MinRain[0].Quality = 0x08;
    m_bufr4.MinRain[1].Quality = 0x08;
    m_bufr4.MinRain[2].Quality = 0x08;
    m_bufr4.MinRain[3].Quality = 0x08;
    m_bufr4.MinRain[4].Quality = 0x08;
    m_bufr4.TotalRain.Quality = 0x08;
    m_bufr4.Wind_Direction_10M.Quality = 0x08;
    m_bufr4.Wind_Speed_10M.Quality = 0x08;
    m_bufr4.Wind_Direction_2M.Quality = 0x08;
    m_bufr4.Wind_Speed_2M.Quality = 0x08;
    m_bufr4.Wind_Direction_1M.Quality = 0x08;
    m_bufr4.Wind_Speed_1M.Quality = 0x08;
    m_bufr4.Visibility_10M.Quality = 0x08;
    m_bufr4.Visibility_1M.Quality = 0x08;
}
void IQXZDInterfaces::DcpBufRInit(void)
{
    char temp[5] = {0};
    char date[9] = {0};
    uint16 year;
    m_bufr4.Length[0] = 0x00;
    m_bufr4.Length[1] = 0x00;
    m_bufr4.Length[2] = 0x39;
    m_bufr4.Back = 0x00;
    memcpy(m_bufr4.StationIdent, m_Frame_head.Equidenf, 9);

    memcpy(temp, m_Frame_head.Date, 4);
    year = atoi(temp);
    memcpy(&m_bufr4.Year, &year, 2);

    memset(temp, 0x00, 5);
    memcpy(temp, &m_Frame_head.Date[4], 2);
    m_bufr4.Mon = atoi(temp);

    memset(temp, 0x00, 5);
    memcpy(temp, &m_Frame_head.Date[6], 2);
    m_bufr4.Day = atoi(temp);

    memset(temp, 0x00, 5);
    memcpy(temp, &m_Frame_head.Date[8], 2);
    m_bufr4.Hour = atoi(temp);

    memset(temp, 0x00, 5);
    memcpy(temp, &m_Frame_head.Date[10], 2);
    m_bufr4.Min = atoi(temp);

    m_bufr4.RainMeasureMode = 0x02; //降水测量方法
    m_bufr4.Additional = 0x04;      //附加字段意义=61（自定义）
    m_bufr4.RepeatCout = 0x05;

    struct tm dt = g_Bsp_Ifile.getCurrentTime();
    memcpy(temp, &dt.tm_year, 2);
    date[0] = temp[1]; //大小端
    date[1] = temp[0];
    date[2] = dt.tm_mon;
    date[3] = dt.tm_mday;
    date[4] = dt.tm_hour;
    date[5] = dt.tm_min;
    date[6] = dt.tm_sec;
    m_IDcpInterfaces.DcpDataCreat(date, &m_bufr4, m_BUFR);
}