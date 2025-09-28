#ifndef __CTOOL_H__
#define __CTOOL_H__
#include "../basic/basic_function.h"
class CTool
{
public:
	static char CRC8_TAB[256];
	CTool();
	char bcd_to_hex(char b);
	char hex_to_bcd(char h);
	int Int_hex_to_bcd(int m);
	void BCDchargeHEX(char *tBuf, char *sBuf);
	void ChangeFormat(char *p, char len);			//将数组中的字节顺序颠倒
	void LChangeToC(int ulData, char *pData);		//将long型数转换为字符型数组
	char EqualityJudge(char *pData1, char *pData2); //长度为3字节的数据大小判断
	char LRCAccount(char *pData, char ucLen);		//计算LRC
	char JudgeMealOrderValidity(char ucOrder);		//判断餐次合法性(手动餐次模式)
	char GetOrder(char *aTmpA, char *aTmpB);		//比较数组大小
	char GetMealOrder(char *aTmp);					//取得餐次(自动餐次模式)
	char SortMealMsgvalid(char *aTmp);				//人员类别餐次信息合法判断
	char ValueValidityCheck(char *pData);			//值段合法性检测
	void Int_BigtoLittle(char *p);
	void Int_LittletoBig(char *p);
	void u16_LittletoBig(char *p);
	int Revbit(int uidata);
	//void Rest_CRC32(void);
	//int Calculate_CRC32(char *buff, int BuffLength);
	char CRC8Value(char *ucPtr, char ucLen); //CRC8校验码计算
	char JudgeDate(char *pDate1, char *pDate2);
	char ConsumeNoteLRC(char *pData);
	int leapyear(int year);
	int CompareDate(char *date1, char *date2);
	int diff(char *date1, char *date2);
	int CountDateDiff(char *date1, char *date2);
	uint16_t crc16_usb(uint8_t *data, uint16_t length);
	void bytes_to_hexstr(char *bytes, size_t bytes_len, char *hexstr);
	//日期相差天数的判定
	int hexStringToByteArray(char *hexString, char *byteArray);
};
#endif //__CTOOL_H__
