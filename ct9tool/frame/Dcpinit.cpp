#include "Dcpinit.h"
#include <termios.h> /* POSIX terminal control definitions */
#include <fcntl.h>   /* File control definitions */
#include <string>
#include "../frame/sys_init.h"
#include "../CWin/driver.h"
#include "../module/CTool.h"
using namespace std;

IDcpInterfaces::IDcpInterfaces()
{
    memset(&m_Dcpbuf, 0x00, 101);
    m_Serial = 0;
    m_SerialNO = 0;
}

IDcpInterfaces::~IDcpInterfaces()
{
}
/**************************************************************** 
 * 函数名：      set_bit 数组位操作接口
 * 入口参数：    char *array 数组, size_t idx 位号, int value 值
 * 返回值：      无 
 *             
 *****************************************************************/
void IDcpInterfaces::set_bit(char *array, size_t idx, int value)
{

    char idxt = 0;
    if ((idx >= 8) && (idx % 8 == 0))
    {
        idxt = 0;
    }
    else
        idxt = 8 - (idx % 8);
    if (value)
    {
        array[(idx - 1) / 8] |= (1 << idxt);
    }
    else
    {
        array[(idx - 1) / 8] &= ~(1 << idxt);
    }
    //printf("array =%02x, idx=%d ,value=%d\n", array[(idx - 1) / 8], idx, value);
}
/**************************************************************** 
 * 函数名：      Set_Value 设置数组指定区域值
 * 入口参数：    char *array, size_t start_idx, size_t end_idx, int value
 * 返回值：      无 
 *             
 *****************************************************************/
void IDcpInterfaces::Set_Value(char *array, size_t start_idx, size_t end_idx, int value)
{
    int tempvalue = 0, k = 0;
    for (size_t i = end_idx; i > start_idx; i--)
    {
        tempvalue = (value >> k) & 0x00000001;

        set_bit(array, i, tempvalue);
        k++;
    }
}
/**************************************************************** 
 * 函数名：      Set_Bufr_4_frame 数据段设置
 * 入口参数：    DCP_BUFR_4_Frame *frame
 * 返回值：      无 
 *             
 *****************************************************************/
void IDcpInterfaces::Set_Bufr_4_frame(DCP_BUFR_4_Frame *frame)
{
    int value = 0;

    memcpy(&m_Dcpbuf[40], frame, 13);
    memcpy(&value, frame->Year, 2);
    printf("year =%d-%d-%d,%d:%d  \n", value, frame->Mon, frame->Day, frame->Hour, frame->Min);

    Set_Value(&m_Dcpbuf[53], 0, YEAR_BIT_ADDR, value);
    Set_Value(&m_Dcpbuf[53], YEAR_BIT_ADDR, MON_BIT_ADDR, frame->Mon);
    Set_Value(&m_Dcpbuf[53], MON_BIT_ADDR, DAY_BIT_ADDR, frame->Day);
    Set_Value(&m_Dcpbuf[53], DAY_BIT_ADDR, HOUR_BIT_ADDR, frame->Hour);
    Set_Value(&m_Dcpbuf[53], HOUR_BIT_ADDR, MIN_BIT_ADDR, frame->Min);
    Set_Value(&m_Dcpbuf[53], MIN_BIT_ADDR, RAIN_MODE_BIT_ADDR, frame->RainMeasureMode);
    Set_Value(&m_Dcpbuf[53], RAIN_MODE_BIT_ADDR, RAIN_ADD_BIT_ADDR, frame->Additional);

    Set_Value(&m_Dcpbuf[53], RAIN_ADD_BIT_ADDR, RAIN_ADD_BIT_ADDR + 4, frame->Pressure.Quality);
    memcpy(&value, frame->Pressure.Data, 2);
    Set_Value(&m_Dcpbuf[53], RAIN_ADD_BIT_ADDR + 4, PRESSURE_BIT_ADDR, value);

    Set_Value(&m_Dcpbuf[53], PRESSURE_BIT_ADDR, PRESSURE_BIT_ADDR + 4, frame->Sea_Level_Pressure.Quality);
    memcpy(&value, frame->Sea_Level_Pressure.Data, 2);
    Set_Value(&m_Dcpbuf[53], PRESSURE_BIT_ADDR + 4, PRESSURE_LEVEL_BIT_ADDR, value);

    Set_Value(&m_Dcpbuf[53], PRESSURE_LEVEL_BIT_ADDR, PRESSURE_LEVEL_BIT_ADDR + 4, frame->Temperature.Quality);
    memcpy(&value, frame->Temperature.Data, 2);
    Set_Value(&m_Dcpbuf[53], PRESSURE_LEVEL_BIT_ADDR + 4, TEMPERATRUE_BIT_ADDR, value);

    Set_Value(&m_Dcpbuf[53], TEMPERATRUE_BIT_ADDR, TEMPERATRUE_BIT_ADDR + 4, frame->Humidity.Quality);
    //memcpy(&value, frame->Humidity.Data, 2);
    Set_Value(&m_Dcpbuf[53], TEMPERATRUE_BIT_ADDR + 4, HUMIDITY_BIT_ADDR, frame->Humidity.Data[0]);
    Set_Value(&m_Dcpbuf[53], HUMIDITY_BIT_ADDR, REPEAT_COUT_BIT_ADDR, frame->RepeatCout);

    for (size_t i = 0; i < 5; i++)
    {
        Set_Value(&m_Dcpbuf[53], REPEAT_COUT_BIT_ADDR, REPEAT_COUT_BIT_ADDR + 4 + i * 18, frame->MinRain[i].Quality);
        memcpy(&value, frame->MinRain[i].Data, 2);
        Set_Value(&m_Dcpbuf[53], REPEAT_COUT_BIT_ADDR + 4 + i * 18, REPEAT_COUT_BIT_ADDR + (i + 1) * 18, value);
    }
    Set_Value(&m_Dcpbuf[53], MINRAIN_BIT_ADDR, MINRAIN_BIT_ADDR + 4, frame->TotalRain.Quality);
    memcpy(&value, frame->TotalRain.Data, 2);
    Set_Value(&m_Dcpbuf[53], MINRAIN_BIT_ADDR + 4, TOTALRAIN_BIT_ADDR, value);

    Set_Value(&m_Dcpbuf[53], TOTALRAIN_BIT_ADDR, TOTALRAIN_BIT_ADDR + 4, frame->Wind_Direction_10M.Quality);
    memcpy(&value, frame->Wind_Direction_10M.Data, 2);
    Set_Value(&m_Dcpbuf[53], TOTALRAIN_BIT_ADDR + 4, WIND_DIRECTION_10M_BIT_ADDR, value);

    Set_Value(&m_Dcpbuf[53], WIND_DIRECTION_10M_BIT_ADDR, WIND_DIRECTION_10M_BIT_ADDR + 4, frame->Wind_Speed_10M.Quality);
    memcpy(&value, frame->Wind_Speed_10M.Data, 2);
    Set_Value(&m_Dcpbuf[53], WIND_DIRECTION_10M_BIT_ADDR + 4, WIND_SPEED_10M_BIT_ADDR, value);

    Set_Value(&m_Dcpbuf[53], WIND_SPEED_10M_BIT_ADDR, WIND_SPEED_10M_BIT_ADDR + 4, frame->Wind_Direction_2M.Quality);
    memcpy(&value, frame->Wind_Direction_2M.Data, 2);
    Set_Value(&m_Dcpbuf[53], WIND_SPEED_10M_BIT_ADDR + 4, WIND_DIRECTION_2M_ADDR, value);

    Set_Value(&m_Dcpbuf[53], WIND_DIRECTION_2M_ADDR, WIND_DIRECTION_2M_ADDR + 4, frame->Wind_Speed_2M.Quality);
    memcpy(&value, frame->Wind_Speed_2M.Data, 2);
    Set_Value(&m_Dcpbuf[53], WIND_DIRECTION_2M_ADDR + 4, WIND_SPEED_2M_ADDR, value);

    Set_Value(&m_Dcpbuf[53], WIND_SPEED_2M_ADDR, WIND_SPEED_2M_ADDR + 4, frame->Wind_Direction_1M.Quality);
    memcpy(&value, frame->Wind_Direction_1M.Data, 2);
    Set_Value(&m_Dcpbuf[53], WIND_SPEED_2M_ADDR + 4, WIND_DIRECTION_1M_ADDR, value);

    Set_Value(&m_Dcpbuf[53], WIND_DIRECTION_1M_ADDR, WIND_DIRECTION_1M_ADDR + 4, frame->Wind_Speed_1M.Quality);
    memcpy(&value, frame->Wind_Speed_1M.Data, 2);
    Set_Value(&m_Dcpbuf[53], WIND_DIRECTION_1M_ADDR + 4, WIND_SPEED_1M_ADDR, value);

    Set_Value(&m_Dcpbuf[53], WIND_SPEED_1M_ADDR, WIND_SPEED_1M_ADDR + 4, frame->Visibility_10M.Quality);
    memcpy(&value, frame->Visibility_10M.Data, 2);
    Set_Value(&m_Dcpbuf[53], WIND_SPEED_1M_ADDR + 4, VISIBILITY_10M_BIT_ADDR, value);

    Set_Value(&m_Dcpbuf[53], VISIBILITY_10M_BIT_ADDR, VISIBILITY_10M_BIT_ADDR + 4, frame->Visibility_1M.Quality);
    memcpy(&value, frame->Visibility_1M.Data, 2);
    Set_Value(&m_Dcpbuf[53], VISIBILITY_10M_BIT_ADDR + 4, VISIBILITY_1M_BIT_ADDR, value);
    printf("year =%02x %02x %02x %02x  \n", m_Dcpbuf[53], m_Dcpbuf[54], m_Dcpbuf[55], m_Dcpbuf[56]);
}
void IDcpInterfaces::DcpDataCreat(char *date, DCP_BUFR_4_Frame *head_4, char *bufrdata)
{
    DCP_BUFR_0_HEAD head_0;
    DCP_BUFR_1_HEAD head_1;
    DCP_BUFR_3_Frame head_3;
    head_0.Head[0] = 0x42;
    head_0.Head[1] = 0x55;
    head_0.Head[2] = 0x46;
    head_0.Head[3] = 0x52;
    head_0.Length[0] = 0x00;
    head_0.Length[1] = 0x00;
    head_0.Length[2] = 0x65;
    head_0.Version = 0x04;
    Set_Bufr_0_frame(&head_0);
    head_1.Length[0] = 0x00;
    head_1.Length[1] = 0x00;
    head_1.Length[2] = 0x17;
    head_1.Bufrflag = 0x00;
    head_1.DataSource[0] = 0x00; //数据源中心
    head_1.DataSource[1] = 0x26;
    head_1.DataSubSource[0] = 0x00; //数据源子中心
    head_1.DataSubSource[1] = 0x00;
    head_1.Serial = m_Serial++;      //更新序列号
    head_1.SelectPart = 0x00;        //2段选编段指示
    head_1.Datetype = 0x00;          //数据类型
    head_1.InternationalType = 0x07; //国际数据子类型
    head_1.DomesticType = 0x00;      //国内数据子类型
    head_1.HostTableVer = 0x28;      //主表版本号
    head_1.LocalTableVer = 0x01;     //本地表版本号
    memcpy(&head_1.Year, date, 7);

    head_1.Back = 0; //自定义
    Set_Bufr_1_frame(&head_1);

    head_3.Length[0] = 0x00; //数据描述段段长
    head_3.Length[1] = 0x00;
    head_3.Length[2] = 0x09;
    head_3.Back = 0x00;        //保留位
    head_3.DataCout[0] = 0x00; //数据子集数
    head_3.DataCout[1] = 0x01;
    head_3.DataMode = 0x80;     //数据性质和压缩方式
    head_3.DataFrame[0] = 0xC7; //国内卫星DCP应急通信地面分钟数据 3 07 202
    head_3.DataFrame[1] = 0xCA;
    Set_Bufr_3_frame(&head_3);

    Set_Bufr_4_frame(head_4);
    Set_Bufr_5_frame();

    m_Bufrframe.DCP_BCH = 0x00000001; //唯一码  ini
    CTool tool;
    tool.Int_BigtoLittle((char *)&m_Bufrframe.DCP_BCH);
    m_Bufrframe.DataType = 0xAC1ABDF3; //信息类别
    m_Bufrframe.DCP_Addr = 100000;     //加密时间 只到天 ini
    tool.Int_BigtoLittle((char *)&m_Bufrframe.DCP_Addr);
    memset(m_Bufrframe.DCP_Info, 0x00, 12); //DCP信息码 ini
    //m_Bufrframe.DCP_Info[12]=; //DCP信息码
    m_Bufrframe.Site_Info = 0x00; //站信息
    uint16_t tmp;
    tmp = m_SerialNO++;
    tool.u16_LittletoBig((char *)&tmp);
    memcpy(&m_Bufrframe.Data[0], &tmp, 2); //流水号
    tmp = 0x01;                            //通讯时隙 ini
    tool.u16_LittletoBig((char *)&tmp);
    memcpy(&m_Bufrframe.Data[2], &tmp, 2); //通讯时隙

    int value = 0;
    mempcpy(&value, date, 2);
    tool.u16_LittletoBig((char *)&value);
    printf("\naaaaa year %d", value);
    value = value - 2016;

    Set_Value(&m_Bufrframe.Data[4], 0, 8, value);        //年
    Set_Value(&m_Bufrframe.Data[4], 8, 12, head_1.Mon);  //月
    Set_Value(&m_Bufrframe.Data[4], 12, 17, head_1.Day); //日
    Set_Value(&m_Bufrframe.Data[4], 17, 22, 0);          //时
    Set_Value(&m_Bufrframe.Data[4], 22, 28, 0);          //分
    Set_Value(&m_Bufrframe.Data[4], 28, 34, 0);          //秒
    Set_Value(&m_Bufrframe.Data[4], 28, 34, 0);          //秒

    value = 0x01;                                   //通讯信道 ini
    Set_Value(&m_Bufrframe.Data[4], 34, 43, value); //
    Set_Value(&m_Bufrframe.Data[4], 43, 45, 0x00);  //加密标识 01
    Set_Value(&m_Bufrframe.Data[4], 45, 46, 0x00);  //数据类型

    m_Bufrframe.Data[10] = 101; //加密子帧长度
    char tmxor = 0x00;
    for (int i = 0; i < 101; i++)
    {
        tmxor ^= m_Dcpbuf[i];
    }
    m_Bufrframe.Data[11] = tmxor;
    //m_Bufrframe.Data[197];      //数据
    //m_Dcpbuf是密文数据
    memcpy(&m_Bufrframe.Data[12], m_Dcpbuf, 101);
    mempcpy(bufrdata, &m_Bufrframe, sizeof(DCP_BUFR));
}
/**************************************************************** 
 * 函数名：      DcpHeatDataCreat dcp心跳发送
 * 入口参数：    data
 * 返回值：      无 
 *             
 *****************************************************************/
void IDcpInterfaces::DcpHeatDataCreat(DCP_HEART_DATA frame, char *data)
{
    char date[10], temp[2], heartbuf[256];
    struct tm dt = g_Bsp_Ifile.getCurrentTime();
    memcpy(temp, &dt.tm_year, 2);
    date[0] = temp[1]; //大小端
    date[1] = temp[0];
    date[2] = dt.tm_mon;
    date[3] = dt.tm_mday;
    date[4] = dt.tm_hour;
    date[5] = dt.tm_min;
    date[6] = dt.tm_sec;
    m_Bufrframe.DCP_BCH = 0x00000001; //唯一码  ini
    CTool tool;
    tool.Int_BigtoLittle((char *)&m_Bufrframe.DCP_BCH);
    m_Bufrframe.DataType = 0xAC1ABDF3; //信息类别
    m_Bufrframe.DCP_Addr = 100000;     //加密时间 只到天 ini
    tool.Int_BigtoLittle((char *)&m_Bufrframe.DCP_Addr);
    memset(m_Bufrframe.DCP_Info, 0x00, 12); //DCP信息码 ini
    //m_Bufrframe.DCP_Info[12]=; //DCP信息码
    m_Bufrframe.Site_Info = 0x00; //站信息

    uint16_t tmp = m_HeartSerialNO++;
    tool.u16_LittletoBig((char *)&tmp);
    memcpy(&m_Bufrframe.Data[0], &tmp, 2); //流水号
    tmp = 0x01;                            //通讯时隙 ini
    tool.u16_LittletoBig((char *)&tmp);
    memcpy(&m_Bufrframe.Data[2], &tmp, 2); //通讯时隙

    int value = 0;
    mempcpy(&value, date, 2);
    tool.u16_LittletoBig((char *)&value);
    value = value - 2016;

    Set_Value(&m_Bufrframe.Data[4], 0, 8, value);        //年
    Set_Value(&m_Bufrframe.Data[4], 8, 12, dt.tm_mon);   //月
    Set_Value(&m_Bufrframe.Data[4], 12, 17, dt.tm_mday); //日
    Set_Value(&m_Bufrframe.Data[4], 17, 22, 0);          //时
    Set_Value(&m_Bufrframe.Data[4], 22, 28, 0);          //分
    Set_Value(&m_Bufrframe.Data[4], 28, 34, 0);          //秒
    Set_Value(&m_Bufrframe.Data[4], 28, 34, 0);          //秒

    value = 0x01;                                   //通讯信道 ini
    Set_Value(&m_Bufrframe.Data[4], 34, 43, value); //
    Set_Value(&m_Bufrframe.Data[4], 43, 45, 0x00);  //加密标识
    Set_Value(&m_Bufrframe.Data[4], 45, 46, 0x01);  //数据类型

    sprintf(heartbuf, "BG,%s,%02d%02d%02d%02d%02d,%d,%04d,%04d,%04d,%02d,%02d,%d,%02d,%d,%04d,%04d,%d,%d,%d,%d,ED",
            frame.StateNO, dt.tm_year - 2000, dt.tm_mon, dt.tm_mday, dt.tm_hour, dt.tm_min,
            frame.State,
            frame.BoardVoltage,
            frame.BoardTemperature,
            frame.BoardBattery,            //电池电量
            frame.Sim4GState,              //4G状态
            frame.Sim4GStrength,           //4G信号强度
            frame.Sim4GFlowState,          //4G流量状态
            frame.BDSIMState,              //北斗与卡状态
            frame.StationState,            //采集器状态
            frame.StationVoltage,          //采集器电压
            frame.StationTemperature,      //采集器温度
            frame.SensorTemperatureState,  //温度传感器状态
            frame.SensorPressureState,     //气压传感器状态
            frame.SensorRainState,         //雨量传感器状态
            frame.SensorVisibilityeState); //能见度传感器状态
                                           /*************************************************/
    printf("aaa=%s", heartbuf);
    m_Bufrframe.Data[10] = strlen(heartbuf); //加密子帧长度
    char tmxor = 0x00;
    for (int i = 0; i < strlen(heartbuf); i++)
    {
        tmxor ^= heartbuf[i];
    }
    m_Bufrframe.Data[11] = tmxor;
    memcpy(&m_Bufrframe.Data[12], heartbuf, 150);
    mempcpy(data, &m_Bufrframe, sizeof(DCP_BUFR));
}