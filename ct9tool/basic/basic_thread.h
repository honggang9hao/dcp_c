/************************************************************************/
/*线程基类：basic_thread，可供其他具体任务类继承，并独立开辟线程运行*/
/************************************************************************/
/************************************************************************/
 
#pragma once
 
#include <stdint.h>
#include <sys/ipc.h>
#include <sys/signal.h>
#include <sys/msg.h>


class thread {
public:
	/**
	 * @brief   构造函数
	 * @param   无
	 * @return  无
	**/
		thread() : _id(0) {
		memset(_name,0,16);
		sprintf(_name,"threadx"); 
	   }
 
	/**
	 * @brief   启动线程
	 * @param   无
	 * @return  无
	**/
	void start();

	
	/**
	 * @brief   线程休眠函数
	 * @param   休眠时间（ms）
	 * @return  无
	**/
	  void msleep(uint32_t msec);  
	  
	/**
	 * @brief   获取线程id
	 * @param   无
	 * @return  线程id
	**/
	pthread_t get_thread_id();
  
	/**
	 * @brief	等待线程退出
	 * @param	无
	 * @return	无
	**/ 
	void wait_for_exit();  

				
protected:
	virtual void _run() = 0; 
private:
public:
	pthread_t _id; // 线程id
	char _name[16];//线程别名
	static void *thread_func(void *args);// 线程工作函数

};

