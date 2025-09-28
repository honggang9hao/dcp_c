#include "CSuperTimer.h"
#include "head.h"

extern CSuperTimer g_CSuperTimer;

unsigned long long CSuperTimer::s_ullBasicCounter = 0;//static 系统节拍时钟的累计数 ul
list<CTimerListNode*> CSuperTimer::s_TimerList;
pthread_mutex_t CSuperTimer::s_Superlock;

CSuperTimer::CSuperTimer()
{
	pthread_mutex_init(&s_Superlock, NULL);
}

CSuperTimer::~CSuperTimer(void)
{
	KillTimer(this);
}

//TIMER4初始化(超级定时器)10ms 触发一次中断
//通用定时器中断初始化
//这里始终选择为APB1的2倍，而APB1为36M
void CSuperTimer::SuperTimerConfig(void)
{
}

void CSuperTimer::StartSystemTimer(void)//
{

}

void CSuperTimer::CloseSystemTimer(void)//
{

}

//建立定时器，默认激活态
void CSuperTimer::SetTimer(u32 uiTimerNum, u32 uiCycleValue, void* pTM, ENUM_TIMERSTATE m_enum_timerstate)//
{
	CTimerListNode* pTimerNode = NULL;
	pTimerNode = new CTimerListNode;//加入链表中的节点必须new
	
	if (NULL == pTimerNode)
		return;
	
	pTimerNode->m_pHW = pTM;
	pTimerNode->m_uiuTimerNum = uiTimerNum;
	pTimerNode->m_uiCycleValue = uiCycleValue;
	pTimerNode->m_ullCnterPrimVlue = CSuperTimer::s_ullBasicCounter;
	pTimerNode->m_enum_timerstate = ENUM_TIMERACTIVE;
	
	KillTimer(pTM, uiTimerNum);
	pthread_mutex_lock(&s_Superlock);
	s_TimerList.push_front(pTimerNode);//将指针加入链表
	pthread_mutex_unlock(&s_Superlock);
}
//将定时器置为销毁态，等待定时器事件处理时销毁，此时并未实际销毁
void CSuperTimer::KillTimer(void* pTim, u32 ulTimeNum)
{
	pthread_mutex_lock(&s_Superlock);
	if (!s_TimerList.empty())
	{
		TimeIterator temp_TimeIterator;
		for (temp_TimeIterator = s_TimerList.begin(); temp_TimeIterator != s_TimerList.end(); ++temp_TimeIterator)
		{
			if (TIMER_ALL == ulTimeNum)
			{	//删除所有定时器
				if (((*temp_TimeIterator)->m_pHW) == pTim)
					(*temp_TimeIterator)->m_enum_timerstate = ENUM_TIMERDESTROY;
			}
			else
			{	//删除单个定时器
				if ((((*temp_TimeIterator)->m_pHW) == pTim) && ((*temp_TimeIterator)->m_uiuTimerNum == ulTimeNum))
					(*temp_TimeIterator)->m_enum_timerstate = ENUM_TIMERDESTROY;
			}
		}
	}
	pthread_mutex_unlock(&s_Superlock);
}

void CSuperTimer::UnActiveTimer(void* pTim, u32 ulTimeNum)
{
	if (!s_TimerList.empty())
	{
		TimeIterator temp_TimeIterator;
		for (temp_TimeIterator = s_TimerList.begin(); temp_TimeIterator != s_TimerList.end(); ++temp_TimeIterator)
		{
			if (TIMER_ALL == ulTimeNum)
			{	//非激活所有定时器
				if (((*temp_TimeIterator)->m_pHW) == pTim)
				{
					if ((*temp_TimeIterator)->m_enum_timerstate == ENUM_TIMERACTIVE)
						(*temp_TimeIterator)->m_enum_timerstate = ENUM_TIMERUNACTIVE;
				}
			}
			else
			{	//非激活单个定时器
				if ((((*temp_TimeIterator)->m_pHW) == pTim) && ((*temp_TimeIterator)->m_uiuTimerNum == ulTimeNum))
				{
					if ((*temp_TimeIterator)->m_enum_timerstate == ENUM_TIMERACTIVE)
						(*temp_TimeIterator)->m_enum_timerstate = ENUM_TIMERUNACTIVE;
				}
			}
		}
	}
}

void CSuperTimer::ActiveTimer(void* pTim, u32 ulTimeNum)
{
	if (!s_TimerList.empty())
	{
		TimeIterator temp_TimeIterator;
		for (temp_TimeIterator = s_TimerList.begin(); temp_TimeIterator != s_TimerList.end(); ++temp_TimeIterator)
		{
			if (TIMER_ALL == ulTimeNum)
			{	//激活所有定时器
				if (((*temp_TimeIterator)->m_pHW) == pTim)
				{
					if ((*temp_TimeIterator)->m_enum_timerstate == ENUM_TIMERUNACTIVE)
						(*temp_TimeIterator)->m_enum_timerstate = ENUM_TIMERACTIVE;
				}
			}
			else
			{	//激活单个定时器
				if ((((*temp_TimeIterator)->m_pHW) == pTim) && ((*temp_TimeIterator)->m_uiuTimerNum == ulTimeNum))
				{
					if ((*temp_TimeIterator)->m_enum_timerstate == ENUM_TIMERUNACTIVE)
						(*temp_TimeIterator)->m_enum_timerstate = ENUM_TIMERACTIVE;
				}
			}
		}
	}
}

void CSuperTimer::TimerEventDelivery(void)
{
	if (!s_TimerList.empty())
	{
		TimeIterator temp_TimeIterator;
		for (temp_TimeIterator = s_TimerList.begin(); temp_TimeIterator != s_TimerList.end(); )
		{
			if ((*temp_TimeIterator)->m_enum_timerstate == ENUM_TIMERDESTROY)
			{	//注: list::remove和list::erase都不会释放new的内存，必须delete
				CTimerListNode* tepTLN = *temp_TimeIterator;
				s_TimerList.remove(*temp_TimeIterator);//从链表中删除这个元素
				delete (tepTLN);//释放空间
				
				if (s_TimerList.empty())
					break;
				temp_TimeIterator = s_TimerList.begin();
			}
			else
				++temp_TimeIterator;
		}
	}
	if (!s_TimerList.empty())
	{
		TimeIterator temp_TimeIterator;
		for (temp_TimeIterator = s_TimerList.begin(); temp_TimeIterator != s_TimerList.end(); ++temp_TimeIterator)
		{
			if (((*temp_TimeIterator)->m_enum_timerstate == ENUM_TIMERACTIVE)
			   &&((*temp_TimeIterator)->m_ullCnterPrimVlue + (*temp_TimeIterator)->m_uiCycleValue <= s_ullBasicCounter))
			{	//定时器重置
				(*temp_TimeIterator)->m_ullCnterPrimVlue = s_ullBasicCounter;//+= (*s_TimerListIterator)->m_uiCycleValue;//��ʱ���������ȵĲ���������TimerEvent֮ǰ����ֹTimerEvent�����ٶ�ʱ��
				((CSuperTimer*)((*temp_TimeIterator)->m_pHW))->TimerEvent((*temp_TimeIterator)->m_uiuTimerNum);
			}
		}
	}
}

unsigned long long CSuperTimer::GetBasicCount(void)
{
	return s_ullBasicCounter;
}

void CSuperTimer::TimerEvent(u32 ulTimeNum)
{
	
}


extern "C"{//按C的方式命名中断函数否则找不到中断入口
	void TIM4_IRQHandler(void)
	{
		//if ((TIM4->SR & (1 << 1)))
			g_CSuperTimer.s_ullBasicCounter++;
		
		//TIM4->SR&=~(1<<1);//清除中断标志位
	}
} //end of extern "C"


