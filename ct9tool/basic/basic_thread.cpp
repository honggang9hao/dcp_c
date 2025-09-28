#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include "basic_thread.h"
#include <sys/time.h>
#include <time.h>

/*
*函数名:       start()
*函数功能描述: 启动线程
*函数参数:	   无
*函数返回值:   无
*/
void thread::start()
{
	pthread_attr_t attr;
	pthread_attr_init(&attr);
	pthread_attr_setstacksize(&attr, 256 * 1024);
	int rc = pthread_create(&_id, &attr, thread_func, this);
	pthread_attr_destroy(&attr);
	if (rc != 0)
	{
		exit(1);
	}
}

/*
 *函数名:		get_thread_id()
 *函数功能描述: 获取线程ID
 *函数参数: 	无
 *函数返回值:	pthread_t 线程号
 */
pthread_t thread::get_thread_id()
{
	return _id;
}

/*
 *函数名:		msleep(uint32_t msec) 
 *函数功能描述: 线程延时
 *函数参数: 	uint32_t msec，延时间隔，单位毫秒,最大延时10000毫秒
 *函数返回值:	无
 */
void thread::msleep(uint32_t msec)
{

	uint32_t went;
	uint32_t remain = msec;
	if (remain > 10000)
		remain = 10000;
	if (remain <= 0)
		return;
	struct timeval t_start, t_end;

	gettimeofday(&t_start, NULL);
	while (1)
	{
		usleep(remain * 1000);
		//防止被信号打断唤醒，需要判断延时是否到点
		gettimeofday(&t_end, NULL);
		//获取实际延时数值
		went = (t_end.tv_usec - t_start.tv_usec) / 1000;
		went += (t_end.tv_sec - t_start.tv_sec) * 1000;

		//跨分钟
		if (t_end.tv_sec < t_start.tv_sec)
			went += 60 * 1000;

		remain = msec - went;
		if ((remain > 10) && (remain < 10000))
			;
		else
			break;
	}
}
/*
 *函数名:		thread_func(void *args) 
 *函数功能描述: 线程函数
 *函数参数: 	 void *args
 *函数返回值:	无
 */
void *thread::thread_func(void *args)
{
	thread *t = (thread *)args;
	t->_run();
	return NULL;
}

/*
 *函数名:		wait_for_exit()
 *函数功能描述: 等待线程退出
 *函数参数: 	无
 *函数返回值:	无
 */
void thread::wait_for_exit()
{

	if (_id != 0)
	{
		if (pthread_join(_id, NULL) != 0)
		{
			; //ul_writelog(UL_LOG_FATAL, "等待线程结束失败");
		}
		else
		{
			_id = 0;
		}
	}
}
