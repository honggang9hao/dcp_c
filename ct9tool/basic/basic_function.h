/************************************************************************/
/*底层基本功能操作类：basic_function*/
/************************************************************************/
/************************************************************************/

#pragma once

#include       <stdio.h>      
#include       <stdlib.h>    
#include       <unistd.h>     
#include       <fcntl.h>     
#include       <termios.h> 
#include       <sys/types.h>  
#include       <sys/stat.h> 
#include	   <sys/ioctl.h>
#include	   <sys/time.h> 
#include 	   <sys/ipc.h>
#include	   <sys/vfs.h> //磁盘信息
#include 	   <sys/signal.h>
#include	   <sys/msg.h>

#include       <errno.h>     
#include  	   <string.h>
#include	   <time.h>
#include	   <getopt.h>
#include	   <linux/rtc.h>
#include	   <signal.h>
#include 	   <ctype.h>
#include 	   <sys/shm.h> //共享内存
#include       <signal.h>
#include       <netdb.h>
#include       <sys/socket.h>
#include       <netinet/in.h>
#include       <dirent.h> //目录结构信息。
#include       <pthread.h> //线程调用
#include       <semaphore.h>//互斥操作 sem
#include 	   <sys/sem.h> //信号量
#include       <math.h>//使用数学公式编译的时候加上 -lm
#include	   <sys/io.h>
#include       <linux/serial.h>
#include 		<string>
#include 		<vector>


using namespace std;

enum{
DEBUG=0,
INFO=1,
WARN=2,
ERROR=3
};
typedef  unsigned char U8;
typedef  unsigned short U16;
typedef  unsigned int U32;

class basiclibfunc
{
public:
explicit	basiclibfunc();//构造函数
	       ~basiclibfunc();//析构函数

private:
	 
public: 
time_t  getsysTime_seconds(void);//计算当前时间秒数
time_t  getsysTime_seconds(struct tm ori_time);//根据传入时间结构体，计算时间秒数
time_t  getsysTime_seconds(int y,int m,int d,int h,int M,int S);//根据传入年月日时分秒，计算时间秒数
struct tm	getsysTime(struct tm ori_time,int diff_sec);//根据传入时间结构体及偏差秒，计算时间
struct tm	getsysTime(int diff_sec);//根据传入偏差秒，计算时间
struct tm getTimeByTime_t(time_t now,int diff_sec);//根据传入时间及偏差秒，计算时间
static struct tm getCurrentTime(void);//获取当前时间
void getCurrentTime(tm &iCurrentTime,long int &iMilliSecond);//获取时间及ms
void  debuginfo(const char *head,int line,char *rtn);//生成调试信息 
int space_capacity(char *mountpoint,int *TOTAL,int *FREE);//计算磁盘空间容量 
bool isFilePresent(string  &path);//检查文件是否存在
bool isFilePresent(char *path);//检查文件是否存在
void log_add(string dir,int level,string info);//添加日志
void delLineData(string fileName, int lineNum);//删除ASCII文本某一行 
unsigned char calc_sum(unsigned char *p,unsigned int len);//计算累加和，取低字节
unsigned char calc_xor(unsigned char *p,unsigned int len);//计算异或
int fileSize(string fn);//获取文件大小

void Split( string& src, string& separator,  vector< string>& dest);//字符串分隔
void readFileList2( vector<string> &filelist, const char *basePath, string format);//获取目录下文件列表
void readFileList( vector<string> &filelist, const char *basePath);//获取目录下文件列表
void readDirList( vector<string> &filelist, const char *basePath);//获取目录下所有子目录

void save_data(string &filename,int append_mode,off_t offset,U8 *data,int len);


int check_date(U16 year, U8 month, U8 date)
{
        U8 month_data[]={0,31,28,31,30,31,30,31,31,30,31,30,31};


        if((((year%4)==0)&&((year%100)!=0))
            ||((year%400)==0))
	{
           //闰月
            month_data[2]=29;
	}
        if(year<2017)return -1;
          if(year>2040)return -1;
        if(month>12)return -1;
        if(month==0)return -1;
        if(date > month_data[month])
                return -1;

	return 0;
}
int check_time(U8 hour,U8 min,U8 sec)
{
    if(hour>23)
    	return -1;
    if(min>59)return -1;
    if(sec>59)return -1;


	return 0;
}
int setSystemTime(struct tm *tp, int diff_sec)
{
	struct tm _tm;
	time_t timepq;

	_tm.tm_sec = tp->tm_sec;
	_tm.tm_min = tp->tm_min;
	_tm.tm_hour = tp->tm_hour;
	_tm.tm_mday = tp->tm_mday;
	_tm.tm_mon = tp->tm_mon - 1;
	_tm.tm_year = tp->tm_year - 1900;

    timepq = mktime(&_tm);
    timepq+=diff_sec;
    stime(&timepq);
 //   system("hwclock -w");
  
	return 0;

}
void split_str(string str, string pattern, vector<string> &result )
{
    string::size_type pos;
   // vector<string> result;
    str += pattern;
    size_t size = str.size();
    for(size_t i = 0; i < size; i++)
    {
        pos = str.find(pattern,i);
        if(pos < size)
        {
            string s = str.substr(i,pos-i);
            result.push_back(s);
            i = pos + pattern.size() - 1;
        }
    }
   // return result;
} 
};


