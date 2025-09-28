#ifndef __CSUPERTIMER_H__
#define __CSUPERTIMER_H__

#include "head.h"

//STL相关的
#include<iostream>//输入输出
#include<string>//串
#include<list>//链表
#include<algorithm>//算法
#include <pthread.h>
using namespace std;
#define TIMER_ALL 0XFFFFFFFE

typedef enum//窗口状态，销毁激活等
{
	ENUM_TIMERACTIVE,// 0
	ENUM_TIMERUNACTIVE,
	ENUM_TIMERDESTROY
}ENUM_TIMERSTATE;


class CTimerListNode
{
public:
	void* m_pHW;//窗口句柄或蜂鸣闪烁等的句柄
	u32 m_uiuTimerNum;//定时器编号
	u32 m_uiCycleValue;//定时周期值 单位ms
	unsigned long long m_ullCnterPrimVlue;//定时器计数初值
	ENUM_TIMERSTATE m_enum_timerstate;//定时器状态(激活、非激活、销毁)
};

typedef list<CTimerListNode*>::iterator TimeIterator ;

class CSuperTimer
{
public:
	static unsigned long long s_ullBasicCounter;//static 系统节拍时钟的累计数 ul
	static list<CTimerListNode*> s_TimerList;//static
	static pthread_mutex_t s_Superlock;
	CSuperTimer();
	~CSuperTimer(void);
	
	void SuperTimerConfig(void);
	static void StartSystemTimer(void);//接口1：启动系统基本时钟（参数传系统节拍周期，初值设置并打开单片机定时器，周期1MS）
	static void CloseSystemTimer(void);//接口2：停止系统基本时钟（关定时器）
	
	static void SetTimer(u32 uiTimerNum, u32 uiCycleValue, void* pTM, ENUM_TIMERSTATE m_enum_timerstate = ENUM_TIMERACTIVE);//(具体:将一个计时任务添加到链表中)
	static void KillTimer(void* pTim, u32 ulTimeNum = TIMER_ALL);
	static void UnActiveTimer(void* pTim, u32 ulTimeNum = TIMER_ALL);
	static void ActiveTimer(void* pTim, u32 ulTimeNum = TIMER_ALL);
	
	static void TimerEventDelivery(void);
	static unsigned long long GetBasicCount(void);
	
	virtual void TimerEvent(u32 ulTimeNum);
};

#endif // __CSUPERTIMER_H__
