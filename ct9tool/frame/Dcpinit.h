#ifndef __IDCPINIT_H__
#define __IDCPINIT_H__
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ISysConfig.h"

//数据段位元素操作起始地址

#define YEAR_BIT_ADDR 12
#define MON_BIT_ADDR 16
#define DAY_BIT_ADDR 22
#define HOUR_BIT_ADDR 27
#define MIN_BIT_ADDR 33
#define RAIN_MODE_BIT_ADDR 37
#define RAIN_ADD_BIT_ADDR 43
#define PRESSURE_BIT_ADDR 61
#define PRESSURE_LEVEL_BIT_ADDR 79
#define TEMPERATRUE_BIT_ADDR 95
#define HUMIDITY_BIT_ADDR 106
#define REPEAT_COUT_BIT_ADDR 114
#define MINRAIN_BIT_ADDR 204
#define TOTALRAIN_BIT_ADDR 222
#define WIND_DIRECTION_10M_BIT_ADDR 235
#define WIND_SPEED_10M_BIT_ADDR 251
#define WIND_DIRECTION_2M_ADDR 264
#define WIND_SPEED_2M_ADDR 280
#define WIND_DIRECTION_1M_ADDR 293
#define WIND_SPEED_1M_ADDR 309
#define VISIBILITY_10M_BIT_ADDR 330
#define VISIBILITY_1M_BIT_ADDR 351
/*
typedef struct
{
    uint16_t Serial;        //流水号
    uint16_t TimesNo;       //通信时隙
    char Date[5];           //加密时间 只到天
    char ChannelNo[2];      //通信信道
    char EncryptType;       //加密类型
    char DataType;          //数据类型
    char Back;              //保留
    char EncryptDateLength; //加密数据后数据长度
    char XOR;               //加密前异或校验
    char Bufr[101];         //密文数据
} DCP_BUFR_TOTAL_HEAD;
*/
typedef struct
{
    uint32_t DCP_BCH;  //唯一码
    uint32_t DataType; //信息类别
    uint32_t DCP_Addr; //加密时间 只到天
    char DCP_Info[12]; //DCP信息码
    char Site_Info;    //站信息
    char Data[197];    //数据
} DCP_BUFR;

typedef struct
{
    char Head[4];   //BUFR数据的起始标志
    char Length[3]; //长度BUFR数据长度
    char Version;   //BUFR编码版本号

} DCP_BUFR_0_HEAD;
typedef struct
{
    char Length[3];         //标识段段长(以八位组为单位)
    char Bufrflag;          //BUFR主表标志
    char DataSource[2];     //数据源中心
    char DataSubSource[2];  //数据源子中心
    char Serial;            //更新序列号
    char SelectPart;        //2段选编段指示
    char Datetype;          //数据类型
    char InternationalType; //国际数据子类型
    char DomesticType;      //国内数据子类型
    char HostTableVer;      //主表版本号
    char LocalTableVer;     //本地表版本号
    char Year[2];           //年（世界时）
    char Mon;               //月（世界时）
    char Day;               //日（世界时）
    char Hour;              //时（世界时）
    char Min;               //分（世界时）
    char Sec;               //秒（世界时）
    char Back;              //自定义
} DCP_BUFR_1_HEAD;

typedef struct
{
    char Length[3];    //数据描述段段长
    char Back;         //保留位
    char DataCout[2];  //数据子集数
    char DataMode;     //数据性质和压缩方式
    char DataFrame[2]; //国内卫星DCP应急通信地面分钟数据

} DCP_BUFR_3_Frame;

typedef struct
{
    char Quality; //质量
    char Data[2]; //数据

} DCP_BUFR_4_SUB_Frame;

typedef struct
{
    char Length[3];                          //数据段段长
    char Back;                               //保留字段
    char StationIdent[9];                    //本地测站标识
    char Year[2];                            //年（世界时）
    char Mon;                                //月（世界时）
    char Day;                                //日（世界时）
    char Hour;                               //时（世界时）
    char Min;                                //分（世界时）
    char RainMeasureMode;                    //降水测量方法
    char Additional;                         //附加字段意义=61（自定义）
    DCP_BUFR_4_SUB_Frame Pressure;           //气压
    DCP_BUFR_4_SUB_Frame Sea_Level_Pressure; //海平面气压
    DCP_BUFR_4_SUB_Frame Temperature;        //气温
    DCP_BUFR_4_SUB_Frame Humidity;           //湿度
    char RepeatCout;                         //重复个数
    DCP_BUFR_4_SUB_Frame MinRain[5];         //分钟降水
    DCP_BUFR_4_SUB_Frame TotalRain;          //00分至当前时刻累计降水量
    DCP_BUFR_4_SUB_Frame Wind_Direction_10M; //10分钟平均风向
    DCP_BUFR_4_SUB_Frame Wind_Speed_10M;     //10分钟平均风速
    DCP_BUFR_4_SUB_Frame Wind_Direction_2M;  //2分钟平均风向
    DCP_BUFR_4_SUB_Frame Wind_Speed_2M;      //2分钟平均风速
    DCP_BUFR_4_SUB_Frame Wind_Direction_1M;  //1分钟内极大风速的风向
    DCP_BUFR_4_SUB_Frame Wind_Speed_1M;      //1分钟内极大风速的风向
    DCP_BUFR_4_SUB_Frame Visibility_10M;     //10分钟平均水平能见度
    DCP_BUFR_4_SUB_Frame Visibility_1M;      //1分钟平均水平能见度
} DCP_BUFR_4_Frame;

typedef struct
{
    char StateNO[10];       //站标识
    uint8_t State;          //工作状态
    uint16_t BoardVoltage;  //主板电压
    int BoardTemperature;   //主板温度
    uint16_t BoardBattery;  //电池电量
    uint8_t Sim4GState;     //4G状态
    uint8_t Sim4GStrength;  //4G信号强度
    uint8_t Sim4GFlowState; //4G流量状态
    uint8_t BDSIMState;     //北斗与卡状态

    uint8_t StationState;           //采集器状态
    uint8_t StationVoltage;         //采集器电压
    int StationTemperature;         //采集器温度
    uint8_t SensorTemperatureState; //温度传感器状态
    uint8_t SensorPressureState;    //气压传感器状态
    uint8_t SensorRainState;        //雨量传感器状态
    uint8_t SensorVisibilityeState; //能见度传感器状态

} DCP_HEART_DATA; //DCP心跳数据

class IDcpInterfaces
{

private:
    char m_Serial;
    uint16_t m_SerialNO;      //流水号
    uint16_t m_HeartSerialNO; //流水号
    DCP_BUFR m_Bufrframe;

public:
    IDcpInterfaces();
    ~IDcpInterfaces();
    void set_bit(char *array, size_t idx, int value);
    void Set_Value(char *array, size_t start_idx, size_t end_idx, int value);
    DCP_BUFR_4_Frame m_bufr4;
    char m_Dcpbuf[102];
    void Set_Bufr_0_frame(DCP_BUFR_0_HEAD *frame) { memcpy(m_Dcpbuf, frame, sizeof(DCP_BUFR_0_HEAD)); };
    void Set_Bufr_1_frame(DCP_BUFR_1_HEAD *frame) { memcpy(&m_Dcpbuf[8], frame, sizeof(DCP_BUFR_1_HEAD)); };
    void Set_Bufr_3_frame(DCP_BUFR_3_Frame *frame) { memcpy(&m_Dcpbuf[31], frame, sizeof(DCP_BUFR_3_Frame)); };
    void Set_Bufr_4_frame(DCP_BUFR_4_Frame *frame);
    void Set_Bufr_5_frame(void) { memset(&m_Dcpbuf[97], 0x37373737, 4); };
    void DcpDataCreat(char *date, DCP_BUFR_4_Frame *head_4, char *bufrdata);
    //void BufrTatolCreat(DCP_BUFR *frame);
    void DcpHeatDataCreat(DCP_HEART_DATA frame, char *data);
};
#endif // _IQXZDINIT_H_