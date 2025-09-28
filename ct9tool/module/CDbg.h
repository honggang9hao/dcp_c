#ifndef __CDBG_H__
#define __CDBG_H__
#include <stdint.h>
#include <iostream>
#include <string>
#include "../CWin/CSuperTimer.h"
using namespace std;

#define __ON__ 1
#define __OFF__ 0

#define USART_DEBUG __OFF__
#define DBG_APP __OFF__

//调试信息颜色设置
#define BLACK       0x81
#define RED         0x41
#define BLUE        0x05
#define GREEN       0x01
#define WHITE       0x21
#define YELLOW      0x03
#define PINK        0x09
#define CYAN        0x11

#if ((defined USART_DEBUG) && (USART_DEBUG == __ON__))
extern "C"
{
    extern uint8_t Dprintf(uint8_t enable_flag, const char *tag,const char *format, ...);
}
#else
#define Dprintf(en,tag,...)
#define EN_LOG 0
#define TAG "null"
#endif

#define SYS_LOG_LEVEL       LOG_LEVEL_INFO//保存info级日志
#define SYS_LOG_TARGET      (LOG_TARGET_FILE|LOG_TARGET_CONSOLE)//输出到串口与文件

//30黑色 31红色 32绿色 33黄色 34蓝色 35品红 36青色 37白色
#define log_dbg(...) LOG::OBJ()->writeLog(32,LOG_LEVEL_DEBUG,(unsigned char*)__FILE__,(unsigned char*)__func__,__LINE__,__VA_ARGS__)
#define log_ntag(...) LOG::OBJ()->writeLog(37,LOG_LEVEL_NTAG,(unsigned char*)__FILE__,(unsigned char*)__func__,__LINE__,__VA_ARGS__)
#define log_info(...) LOG::OBJ()->writeLog(34,LOG_LEVEL_INFO,(unsigned char*)__FILE__,(unsigned char*)__func__,__LINE__,__VA_ARGS__)
#define log_warn(...) LOG::OBJ()->writeLog(33,LOG_LEVEL_WARNING,(unsigned char*)__FILE__,(unsigned char*)__func__,__LINE__,__VA_ARGS__)
#define log_err(...) LOG::OBJ()->writeLog(31,LOG_LEVEL_ERROR,(unsigned char*)__FILE__,(unsigned char*)__func__,__LINE__,__VA_ARGS__)


enum LOGLEVEL
{
	LOG_LEVEL_ERROR = 0,     // error
	LOG_LEVEL_WARNING,   // warning
	LOG_LEVEL_INFO,      // info
    LOG_LEVEL_NTAG,     // debug
    LOG_LEVEL_DEBUG,     // debug
    LOG_LEVEL_NONE,	
};

#define	LOG_TARGET_NONE      0x00
#define	LOG_TARGET_CONSOLE   0x01
#define	LOG_TARGET_FILE      0x10

class LOG : CSuperTimer
{
public:
	// 初始化
    static LOG* OBJ(void);
    bool isFolderExist(char * folder);
    int32_t createDirectory(char* directoryPath);
	int init(LOGLEVEL loglevel, uint8_t logtarget,char *dir);
	void uninit();
	int createFile(char *dir_name);
	LOGLEVEL getLogLevel();
	void setLogLevel(LOGLEVEL loglevel);
	uint8_t getLogTarget();
	void setLogTarget(uint8_t logtarget);
	int writeLog(
        uint8_t color,                  // log颜色
		LOGLEVEL loglevel,         // Log级别
		unsigned char* fileName,   // 函数所在文件名
		unsigned char* function,   // 函数名
		int lineNumber,            // 行号
		const char* format,              // 格式化
		...);                      // 变量
	void outputToTarget();
    void update_log_file(void);
   // void RecodeInit(char *dir1,char *dir2);//
    virtual void TimerEvent(u32 ulTimeNum);

private:
	LOG();
	virtual ~LOG(){};
    LOG* Log;
	pthread_mutex_t log_mutex;
	string logBuffer;
	LOGLEVEL logLevel;
	uint8_t logTarget;
	FILE *mFileHandle;
    char log_file[50];
    char log_dir[50];
    uint16_t m_year;
    uint16_t m_month;
    uint16_t m_day;
};

#endif