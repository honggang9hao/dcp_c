
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <iostream>
#include <string>
#include <vector>
#include "basic_function.h"

#include <unistd.h>
#include <sys/stat.h>
#include <fstream>

using namespace std;

basiclibfunc::basiclibfunc()
{
}

basiclibfunc::~basiclibfunc()
{
}

/*
*函数名:	   getsysTime_seconds(void)
*函数功能描述: 获取当前系统时间对应秒数（1970年1月1 日起算的时间“秒”数）
*函数参数:	   无
*函数返回值:   time_t，返回系统时间对应秒数
*/
time_t basiclibfunc::getsysTime_seconds(void)
{
    time_t now;
    time(&now);
    return now;
}
/*
*函数名:	   getsysTime_seconds(struct tm ori_time)
*函数功能描述: 获取系统时间对应秒数
*函数参数:	   struct tm 结构体
*函数返回值:   time_t，返回系统时间对应秒数
*/
time_t basiclibfunc::getsysTime_seconds(struct tm ori_time)
{
    time_t timepq;
    ori_time.tm_year -= 1900;
    ori_time.tm_mon -= 1;
    timepq = mktime(&ori_time);
    return timepq;
}
/*
*函数名:	   getsysTime_seconds(int y,int m,int d,int h,int M,int S)
*函数功能描述: 获取系统时间对应秒数
*函数参数:	   int y,int m,int d,int h,int M,int S
*函数返回值:   time_t，返回系统时间对应秒数
*/
time_t basiclibfunc::getsysTime_seconds(int y, int m, int d, int h, int M, int S)
{
    time_t timepq;
    struct tm ori_time;
    ori_time.tm_year = y - 1900;
    ori_time.tm_mon = m - 1;
    ori_time.tm_mday = d;
    ori_time.tm_hour = h;
    ori_time.tm_min = M;
    ori_time.tm_sec = S;

    timepq = mktime(&ori_time);
    return timepq;
}

/*
*函数名:	   getsysTime(struct tm ori_time,int diff_sec)
*函数功能描述: 在系统时间秒数基础上增加一个秒数，换算成年月日时分秒结构体
*函数参数:	   参数1 struct tm ori_time，系统时间年月日时分秒，参数2 diff_sec,增加的秒数
*函数返回值:   struct tm ，年月日时分秒结构体
*/
struct tm basiclibfunc::getsysTime(struct tm ori_time, int diff_sec)
{

    time_t timepq;
    ori_time.tm_year -= 1900;
    ori_time.tm_mon -= 1;

    timepq = mktime(&ori_time);
    timepq += diff_sec;

    struct tm *timenow;
    struct tm timenow_II;
    timenow = localtime(&timepq);

    timenow->tm_year += 1900;
    timenow->tm_mon += 1;

    timenow_II.tm_year = timenow->tm_year;
    timenow_II.tm_mon = timenow->tm_mon;
    timenow_II.tm_mday = timenow->tm_mday;
    timenow_II.tm_hour = timenow->tm_hour;
    timenow_II.tm_min = timenow->tm_min;
    timenow_II.tm_sec = timenow->tm_sec;

    return timenow_II;
}
/*
*函数名:	   getsysTime(int diff_sec)
*函数功能描述: 在当前系统时间基础上增加一个秒数，换算成年月日时分秒结构体
*函数参数:	   参数  diff_sec,增加的秒数
*函数返回值:   struct tm ，年月日时分秒结构体
*/
struct tm basiclibfunc::getsysTime(int diff_sec)
{

    struct tm *timenow;
    struct tm timenow_II;

    time_t now;
    time(&now);

    now += diff_sec;

    timenow = localtime(&now);

    timenow->tm_year += 1900;
    timenow->tm_mon += 1;

    timenow_II.tm_year = timenow->tm_year;
    timenow_II.tm_mon = timenow->tm_mon;
    timenow_II.tm_mday = timenow->tm_mday;
    timenow_II.tm_hour = timenow->tm_hour;
    timenow_II.tm_min = timenow->tm_min;
    timenow_II.tm_sec = timenow->tm_sec;
    return timenow_II;
}
/*
*函数名:	   getsysTime(time_t now,int diff_sec)
*函数功能描述: 在当前系统时间秒基础上增加一个秒数，换算成年月日时分秒结构体
*函数参数:	   参数  diff_sec,增加的秒数
*函数返回值:   struct tm ，年月日时分秒结构体
*/
struct tm basiclibfunc::getTimeByTime_t(time_t now, int diff_sec)
{

    struct tm *timenow;
    struct tm timenow_II;

    //time_t now;
    //time(&now);

    now += diff_sec;

    timenow = localtime(&now);

    timenow->tm_year += 1900;
    timenow->tm_mon += 1;

    timenow_II.tm_year = timenow->tm_year;
    timenow_II.tm_mon = timenow->tm_mon;
    timenow_II.tm_mday = timenow->tm_mday;
    timenow_II.tm_hour = timenow->tm_hour;
    timenow_II.tm_min = timenow->tm_min;
    timenow_II.tm_sec = timenow->tm_sec;
    return timenow_II;
}

/*
*函数名:	   getCurrentTime(void)
*函数功能描述: 获取当前的系统时间
*函数参数:	   无
*函数返回值:   struct tm ，年月日时分秒结构体
*/
struct tm basiclibfunc::getCurrentTime(void)
{

    struct tm *timenow;
    struct tm timenow_II;

    time_t now;
    time(&now);

    timenow = localtime(&now);

    timenow->tm_year += 1900;
    timenow->tm_mon += 1;

    timenow_II.tm_year = timenow->tm_year;
    timenow_II.tm_mon = timenow->tm_mon;
    timenow_II.tm_mday = timenow->tm_mday;
    timenow_II.tm_hour = timenow->tm_hour;
    timenow_II.tm_min = timenow->tm_min;
    timenow_II.tm_sec = timenow->tm_sec;
    return timenow_II;
}

/*
*函数名:	   getCurrentTime(tm *iCurrentTime,long int &iMilliSecond)
*函数功能描述: 获取系统时间及系统ms数
*函数参数:	   
*函数返回值:  
*/
void basiclibfunc::getCurrentTime(tm &timenow_II, long int &iMilliSecond) //获取时间及ms
{
    timeval tv;
    time_t timep;
    struct tm *timenow;
    time(&timep);

    timenow = localtime(&timep);
    timenow->tm_year += 1900;
    timenow->tm_mon += 1;

    gettimeofday(&tv, NULL); //获取当下精确的s和us的时间

    iMilliSecond = (tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0) - timep * 1000.0; //当前ms数

    timenow_II.tm_year = timenow->tm_year;
    timenow_II.tm_mon = timenow->tm_mon;
    timenow_II.tm_mday = timenow->tm_mday;
    timenow_II.tm_hour = timenow->tm_hour;
    timenow_II.tm_min = timenow->tm_min;
    timenow_II.tm_sec = timenow->tm_sec;
}
/*
*函数名:	   debuginfo(const char *head,int line,char *rtn)
*函数功能描述: 调试信息输出，自动格式化添加head头部及line以及年月日时分秒
*函数参数:	   无
*函数返回值:  无
*/
void basiclibfunc::debuginfo(const char *head, int line, char *rtn)
{

    struct tm *timenow;

    time_t now;
    time(&now);

    timenow = localtime(&now);

    timenow->tm_year += 1900;
    timenow->tm_mon += 1;

    int len = sprintf(rtn, "%s %d %04d-%02d-%02d %02d:%02d:%02d ", head, line, timenow->tm_year, timenow->tm_mon, timenow->tm_mday, timenow->tm_hour, timenow->tm_min, timenow->tm_sec);
    rtn[len] = 0;
}
/*
*函数名:	  space_capacity(char *mountpoint,int *TOTAL,int *FREE)
*函数功能描述: 根据传入的挂载点，计算磁盘容量及剩余容量
*函数参数:	   无
*函数返回值:  无
*/
int basiclibfunc::space_capacity(char *mountpoint, int *TOTAL, int *FREE)
{

    *TOTAL = -1;
    *FREE = -1;

    FILE *file;
    char buf[256];
    memset(buf, 0, 256);
    char cmd[256];
    memset(cmd, 0, 256);
    sprintf(cmd, "df -m  |grep %s |awk '{print $1,$2,$3,$4}' ", mountpoint);
    //printf("sapce check cmd:%s\r\n",cmd);
    file = popen(cmd, "r");

    if (file)
    {

        memset(buf, 0, sizeof(buf));
        fgets(buf, sizeof(buf), file);
        pclose(file);
    }
    else
    {
        printf("file==NULL\n");
        return 0;
    }
    if (strlen(buf) < 10)
        return 0;
    char device[32];
    int total, used, free;

    sscanf(buf, "%s %d %d %d", device, &total, &used, &free);
    *TOTAL = total;
    *FREE = free;
    return 1;
}

/*
*函数名:	  log_add(string dir,int level,string info)
*函数功能描述: 添加日志记录信息，自动按照天分隔日志文件
*函数参数:	   无
*函数返回值:  无
*/
void basiclibfunc::log_add(string dir, int level, string info)
{

    char tmp[20];
    struct tm dt = getCurrentTime();
    snprintf(tmp, sizeof(tmp), "%04d%02d%02d.log", dt.tm_year, dt.tm_mon, dt.tm_mday);

    string filename = dir + "/" + tmp;

    char tmp2[32];
    memset(tmp2, 0, 32);
    snprintf(tmp2, sizeof(tmp2), "%04d-%02d-%02d %02d:%02d:%02d ", dt.tm_year, dt.tm_mon, dt.tm_mday, dt.tm_hour, dt.tm_min, dt.tm_sec);
    //创建
    FILE *fp = NULL;
    fp = fopen(filename.c_str(), "a");
    if (fp != NULL)
    {
        fprintf(fp, "%s", tmp2); //tmp2

        if (level == DEBUG)
            fprintf(fp, "DEBUG:");
        else if (level == INFO)
            fprintf(fp, "INFO:");
        else if (level == WARN)
            fprintf(fp, "WARN:");
        else if (level == ERROR)
            fprintf(fp, "ERROR:");

        fprintf(fp, "%s\n", info.c_str());
        fclose(fp);
    }
}

/*
*函数名:	 delLineData(string fileName, int lineNum)
*函数功能描述: 删除指定文件的前N行数据
*函数参数:	   无
*函数返回值:  无
*/
void basiclibfunc::delLineData(string fileName, int lineNum)
{
    ifstream in;
    in.open(fileName.c_str());

    string strFileData = "";
    int line = 1;
    char lineData[1024] = {0};
    while (in.getline(lineData, sizeof(lineData)))
    {
        if (line < lineNum)
        {
            //trFileData += "\n";
        }
        else
        {
            strFileData += lineData; // CharToStr(lineData);
            //	strFileData += "\n";
        }
        line++;
    }
    in.close();

    //写入文件
    ofstream out;
    out.open(fileName.c_str());
    out.flush();
    out << strFileData;
    out.close();
}
/*
*函数名:	 isFilePresent(string  &path)
*函数功能描述:检查指定文件是否存在
*函数参数:	   无
*函数返回值:  无
*/
bool basiclibfunc::isFilePresent(string &path)
{
    struct stat buf;                        // memory is allocated on the stack for this object
    return (stat(path.c_str(), &buf) == 0); // pass its address to the function
}
bool basiclibfunc::isFilePresent(char *path)
{
    struct stat buf;                // memory is allocated on the stack for this object
    return (stat(path, &buf) == 0); // pass its address to the function
}
/*
*函数名:	calc_sum(unsigned char *p,unsigned int len)
*函数功能描述:计算指定数据累加和校验
*函数参数:	   无
*函数返回值:  无
*/
unsigned char basiclibfunc::calc_sum(unsigned char *p, unsigned int len) //计算累加和，取低字节
{
    unsigned char sum_v = 0;
    //  printf(" check sum ,len:%d\n",len);
    for (int i = 0; i < len; i++)
    {
        sum_v += *(p++);
        //   printf(" sum i:%d :%d\n",i,sum_v);
    }
    return sum_v;
}
/*
*函数名:	calc_xor(unsigned char *p,unsigned int len)
*函数功能描述:计算指定数据异或和校验
*函数参数:	   无
*函数返回值:  无
*/
unsigned char basiclibfunc::calc_xor(unsigned char *p, unsigned int len) //计算异或
{
    unsigned char xor_v = 0;
    for (int i = 0; i < len; i++)
    {
        xor_v = (*(p++)) ^ xor_v;
    }
    return xor_v;
}

/*
*函数名:	fileSize(string fn)
*函数功能描述:获取文件大小
*函数参数:	  string fn，文件名
*函数返回值:  文件大小
*/
int basiclibfunc::fileSize(string fn)
{

    struct stat statbuf;
    stat(fn.c_str(), &statbuf);
    int size = statbuf.st_size;
    return size;
}
//获取特定格式的文件名
void basiclibfunc::readFileList2(vector<string> &filelist, const char *basePath, string format)
{
    DIR *dir;
    struct dirent *ptr;
    char base[1000];

    if ((dir = opendir(basePath)) == NULL)
    {
        printf("Open dir error...%s\n", basePath);
        return; //  exit(1);
    }
    string::size_type position;
    while ((ptr = readdir(dir)) != NULL)
    {
        if (strcmp(ptr->d_name, ".") == 0 || strcmp(ptr->d_name, "..") == 0) ///current dir OR parrent dir
            continue;
        else if (ptr->d_type == 8) //file
        {
            string temp = ptr->d_name;

            if (format.length() > 1)
            {
                position = temp.find(format);
                if (position != temp.npos) //如果没找到，返回一个特别的标志c++中用npos表示，我这里npos取值是4294967295，
                {

                    string path = basePath;
                    path += "/";
                    path += ptr->d_name;
                    filelist.push_back(path);
                }
            }
            else
            {
                string path = basePath;
                path += "/";
                path += ptr->d_name;
                filelist.push_back(path);
            }
        }
        else if (ptr->d_type == 10) ///link file
        {
            //printf("d_name:%s/%s\n",basePath,ptr->d_name);
        }
        else if (ptr->d_type == 4) ///dir
        {
            memset(base, '\0', sizeof(base));
            strcpy(base, basePath);
            strcat(base, "/");
            strcat(base, ptr->d_name);
            readFileList2(filelist, base, format);
        }
    }
    closedir(dir);
    return;
}

void basiclibfunc::Split(string &src, string &separator, vector<string> &dest) //字符串分割到数组
{

    //参数1：要分割的字符串；参数2：作为分隔符的字符；参数3：存放分割后的字符串的vector向量

    string str = src;
    string substring;
    string::size_type start = 0, index;
    dest.clear();
    index = str.find_first_of(separator, start);
    do
    {
        if (index != string::npos)
        {
            substring = str.substr(start, index - start);
            dest.push_back(substring);
            start = index + separator.size();
            index = str.find(separator, start);
            if (start == string::npos)
                break;
        }
    } while (index != string::npos);

    //the last part
    substring = str.substr(start);
    dest.push_back(substring);
}
//获取特定格式的文件名
void basiclibfunc::readFileList(vector<string> &filelist, const char *basePath)
{
    DIR *dir;
    struct dirent *ptr;
    char base[1000];

    if ((dir = opendir(basePath)) == NULL)
    {
        printf("Open dir error...%s\n", basePath);
        return; // exit(1);
    }

    while ((ptr = readdir(dir)) != NULL)
    {
        if (strcmp(ptr->d_name, ".") == 0 || strcmp(ptr->d_name, "..") == 0) ///current dir OR parrent dir
            continue;
        else if (ptr->d_type == 8) //file
        {

            string temp = ptr->d_name;
#if 1

            string path = basePath;
            path += "/";
            path += ptr->d_name;
            filelist.push_back(path);

            if (filelist.size() > 20000)
                break;
#endif
        }
        else if (ptr->d_type == 10) ///link file
        {
            //printf("d_name:%s/%s\n",basePath,ptr->d_name);
        }
        else if (ptr->d_type == 4) ///dir
        {
            memset(base, '\0', sizeof(base));
            strcpy(base, basePath);
            strcat(base, "/");
            strcat(base, ptr->d_name);
            readFileList(filelist, base);
        }
    }
    closedir(dir);
    return;
}
void basiclibfunc::readDirList(vector<string> &dirlist, const char *basePath)
{
    DIR *dir;
    struct dirent *ptr;
    char base[1000];

    if ((dir = opendir(basePath)) == NULL)
    {
        printf("Open dir error...%s\n", basePath);
        return; // exit(1);
    }

    while ((ptr = readdir(dir)) != NULL)
    {
        if (strcmp(ptr->d_name, ".") == 0 || strcmp(ptr->d_name, "..") == 0) ///current dir OR parrent dir
            continue;
        else if (ptr->d_type == 8) //file
        {
#if 0
            string temp = ptr->d_name;
          
 

                    string path = basePath;
                    path += "/";
                    path += ptr->d_name;
                    filelist.push_back(path);
           
                if(filelist.size()>20000)break;
#endif
        }
        else if (ptr->d_type == 10) ///link file
        {
            //printf("d_name:%s/%s\n",basePath,ptr->d_name);
        }
        else if (ptr->d_type == 4) ///dir
        {
            // memset(base,'\0',sizeof(base));
            // strcpy(base,basePath);
            // strcat(base,"/");
            // strcat(base,ptr->d_name);

            dirlist.push_back(ptr->d_name);

            // readDirList(dirlist, base);
        }
    }
    closedir(dir);
    return;
}
void basiclibfunc::save_data(string &filename, int append_mode, off_t offset, U8 *data, int len)
{

    if (isFilePresent(filename) == false)
    {
        //创建文件
        FILE *fp = NULL;
        if ((fp = fopen(filename.c_str(), "wb+")) == NULL)
            return;
        // fseek(fp,offset,SEEK_SET);
        fwrite(data, len, 1, fp);
        fclose(fp);
        return;
    }
    else
    {
        FILE *fp = NULL;
        if (append_mode == 1) //追加模式
        {
            if ((fp = fopen(filename.c_str(), "ab+")) == NULL) //改为追加方式吧
                return;
        }
        else
        {
            if ((fp = fopen(filename.c_str(), "rb+")) == NULL)
                return;
            fseek(fp, offset, SEEK_SET);
        }
        fwrite(data, len, 1, fp);
        fclose(fp);
        return;
    }
}
