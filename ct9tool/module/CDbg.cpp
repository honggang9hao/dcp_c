#include "CDbg.h"
#if ((defined USART_DEBUG) && (USART_DEBUG == __ON__))
#endif

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "../CWin/driver.h"
#include <sys/time.h>
#include <sys/stat.h>
#include <sys/types.h>

//串口调试,20181220添加,开启宏位置：driver.h
//30黑色 31红色 32绿色 33黄色 34蓝色 35品红 36青色 37白色
#if ((defined USART_DEBUG) && (USART_DEBUG == __ON__))
uint8_t Dprintf(uint8_t enable_flag, const char *tag, const char *format, ...)
{
    static uint32_t log_count = 0;
    if (enable_flag & 0x01)
    {
        va_list args;
        va_start(args, tag);
        if (strlen(tag) > 2)
        {
            char tmp_str[50] = {0};
            snprintf(tmp_str, 50, "\033[35m[APP ]{%08d %08d.%02d s}:\033[0m", log_count++, g_CSuperTimer.s_ullBasicCounter / 100, g_CSuperTimer.s_ullBasicCounter % 100);
            vprintf((const char *)tmp_str, args);
        }
        if (enable_flag & 0x02)
            vprintf("\033[33m", args);
        else if (enable_flag & 0x04)
            vprintf("\033[34m", args);
        else if (enable_flag & 0x08)
            vprintf("\033[35m", args);
        else if (enable_flag & 0x10)
            vprintf("\033[36m", args);
        else if (enable_flag & 0x20)
            vprintf("\033[37m", args);
        else if (enable_flag & 0x40)
            vprintf("\033[31m", args);
        else if (enable_flag & 0x80)
            vprintf("\033[30m", args);
        else
            vprintf("\033[32m", args);

        vprintf(tag, args);
        vprintf(format, args);

        vprintf("\033[0m", args);
        va_end(args);
    }
    else
        return 1;
    return 0;
}
#endif

bool LOG::isFolderExist(char *folder)
{
    int ret = 0;
    ret = access(folder, 0);
    if (ret == 0)
        ret = true;
    else
        ret = false;
    return ret;
}

int32_t LOG::createDirectory(char *directoryPath)
{
    uint32_t dirPathLen = 0;
    if (directoryPath != NULL)
        dirPathLen = strlen(directoryPath);

    if (dirPathLen > FILENAME_MAX)
        return -1;

    char tmpDirPath[FILENAME_MAX] = {0};
    for (uint32_t i = 0; i < dirPathLen; ++i)
    {
        tmpDirPath[i] = directoryPath[i];
        if (tmpDirPath[i] == '\\' || tmpDirPath[i] == '/')
        {
            if (!isFolderExist(tmpDirPath))
            {
                int ret = mkdir(tmpDirPath, 0777);
                if (ret != 0)
                    return -1;
            }
        }
    }
    return 0;
}

LOG::LOG()
{
    Log = nullptr;
    logBuffer = "";
    mFileHandle = nullptr;
    memset(log_file, 0, sizeof(log_file));
    memset(log_dir, 0, sizeof(log_dir));
    pthread_mutex_init(&log_mutex, NULL);
    m_year = 0;
    m_month = 0;
    m_day = 0;
}

int LOG::init(LOGLEVEL loglevel, uint8_t logtarget, char *dir)
{
    /*   if(logtarget == LOG_TARGET_NONE || loglevel == LOG_LEVEL_NONE)
        return 0;
    pthread_mutex_lock(&log_mutex);
    setLogLevel(loglevel);
    setLogTarget(logtarget);
    
    struct tm *plocal;
    time_t timer;
    timer = time(NULL);
    plocal = localtime(&timer);
    m_year = plocal->tm_year + 1900;
    m_month = plocal->tm_mon + 1;
    m_day = plocal->tm_mday;
    char buffer[50] = {0};
    snprintf(buffer,50,"%slog-%04d-%02d-%02d.txt",dir,m_year,m_month,m_day);
    memcpy(log_dir,dir,strlen(dir));
    memcpy(log_file,buffer,strlen(buffer));
    int ret = createFile(log_file);
    pthread_mutex_unlock(&log_mutex);
    SetTimer(0,6000,this);//60s检测一次*/

    return 0;
}

void LOG::uninit()
{
    if (nullptr != mFileHandle)
        fclose(mFileHandle);
    setLogLevel(LOG_LEVEL_NONE);
    setLogTarget(LOG_TARGET_NONE);
}
LOG *LOG::OBJ(void)
{
    static LOG m_log;
    return &m_log;
}

LOGLEVEL LOG::getLogLevel()
{
    return logLevel;
}

void LOG::setLogLevel(LOGLEVEL iLogLevel)
{
    logLevel = iLogLevel;
}

uint8_t LOG::getLogTarget()
{
    return logTarget;
}

void LOG::setLogTarget(uint8_t iLogTarget)
{
    logTarget = iLogTarget;
}
int LOG::createFile(char *dir_name)
{
    if (isFolderExist(dir_name) == false)
    {
        if (createDirectory(dir_name) == 0)
        {
            mFileHandle = fopen(dir_name, "w+");
            if (mFileHandle == nullptr)
                return -1;
            fclose(mFileHandle);
            mFileHandle = nullptr;
        }
        else
            return -1;
    }
    return 0;
}

int LOG::writeLog(
    uint8_t color,           // log颜色
    LOGLEVEL loglevel,       // Log级别
    unsigned char *fileName, // 函数所在文件名
    unsigned char *function, // 函数名
    int lineNumber,          // 行号
    const char *format,      // 格式化
    ...)
{
    if (logTarget == LOG_TARGET_NONE || loglevel > logLevel)
        return 0;
    pthread_mutex_lock(&log_mutex);
    int ret = 0;
    char timeBuffer[100];
    struct tm *plocal;
    time_t timer;
    timer = time(NULL);
    plocal = localtime(&timer);
    logBuffer += string(asctime(plocal));
    snprintf(timeBuffer, 100, "\033[%dm", color);
    logBuffer += string(timeBuffer);
    // LOG级别
    char *t_logLevel;
    if (loglevel == LOG_LEVEL_DEBUG)
    {
        t_logLevel = (char *)"DEBUG";
    }
    else if (loglevel == LOG_LEVEL_INFO)
    {
        t_logLevel = (char *)"INFO";
    }
    else if (loglevel == LOG_LEVEL_WARNING)
    {
        t_logLevel = (char *)"WARNING";
    }
    else if (loglevel == LOG_LEVEL_ERROR)
    {
        t_logLevel = (char *)"ERROR";
    }

    // [进程号][线程号][Log级别][文件名][函数名:行号]
    char locInfo[100];
    char *format2 = "[PID:%4d][TID:%4d][%s][%-s][%s:%4d]";
    ret = snprintf(locInfo, 100, format2,
                   getpid(),
                   pthread_self(),
                   t_logLevel,
                   fileName,
                   function,
                   lineNumber);
    logBuffer += string(locInfo);
    logBuffer += string("\033[0m");
    // 日志正文
    if (LOG_LEVEL_NTAG == loglevel)
        logBuffer.clear();
    char logInfo2[256];
    va_list ap;
    va_start(ap, format);
    ret = vsnprintf(logInfo2, 256, format, ap);
    va_end(ap);

    logBuffer += string(logInfo2);
    if (LOG_LEVEL_NTAG != loglevel)
        logBuffer += string("\n");

    outputToTarget();
    pthread_mutex_unlock(&log_mutex);
    return 0;
}
void LOG::outputToTarget()
{
    if (log_file[0] == 0)
        return;
    if (logTarget & LOG_TARGET_FILE)
    {
        mFileHandle = fopen(log_file, "a+");
        fwrite(logBuffer.c_str(), logBuffer.length(), 1, mFileHandle);
        fflush(mFileHandle);
        fclose(mFileHandle);
    }
    if (logTarget & LOG_TARGET_CONSOLE)
        printf("%s", logBuffer.c_str());
    logBuffer.clear();
}
void LOG::TimerEvent(u32 ulTimeNum)
{
    struct tm *plocal;
    time_t timer;
    timer = time(NULL);
    plocal = localtime(&timer);
    struct stat log_file_stat = {0};
    switch (ulTimeNum)
    {
    case 0: //日期变化，重新生产日志文档
        if (m_year != (plocal->tm_year + 1900) || m_month != (plocal->tm_mon + 1) || m_day != plocal->tm_mday)
        {
            pthread_mutex_lock(&log_mutex);
            m_year = (plocal->tm_year + 1900);
            m_month = plocal->tm_mon + 1;
            m_day = plocal->tm_mday;
            update_log_file(); //根新系统日志文件

            char buffer[50] = {0};
            snprintf(buffer, 50, "%slog-%04d-%02d-%02d.txt", log_dir, m_year, m_month, m_day);
            memset(log_file, 0, sizeof(log_file));
            if (createFile(buffer) == 0)
                memcpy(log_file, buffer, strlen(buffer));
            pthread_mutex_unlock(&log_mutex);
        }
        pthread_mutex_lock(&log_mutex);
        if (stat(log_file, &log_file_stat) < 0)
            ; //printf("stat %s error",log_file);
        else
        {
            if (log_file_stat.st_size >= (1024 * 1024 * 10)) //log文件大于10Mhz,则删除，保护系统
            {
                mFileHandle = fopen(log_file, "w+");
                fclose(mFileHandle);
            }
        }
        pthread_mutex_unlock(&log_mutex);
        break;

    case 1: //日期变化，重新生产日志文档
    {
    }
    default:
        break;
    }
}
void LOG::update_log_file(void)
{
    g_Bsp_Ifile.update_log_file();
}
