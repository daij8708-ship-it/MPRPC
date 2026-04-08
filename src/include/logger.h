#pragma once
#include"lockqueue.h"
#include<string>

//Mprpc框架的日志系统
enum LogLevel
{
    INFO,
    ERROR,
};
class Logger
{
public:

//获取日志的单例
static Logger& GetInstance();
//设置日志级别
void SetLogLevel(LogLevel level);


//写日志
void Log(std::string msg);
private:
    Logger();
    Logger(const Logger&)=delete;
    Logger(Logger&&)=delete;

    int m_logLevel_;//记录日志级别

    LockQueue<std::string> m_lockQue_;//日志缓冲队列
};

// 定义宏
#define LOG_INFO(logmsgformat, ...)                     \
    do                                                  \
    {                                                   \
        Logger &logger = Logger::GetInstance();         \
        logger.SetLogLevel(INFO);                       \
        char c[1024] = {0};                             \
        snprintf(c, 1024, logmsgformat, ##__VA_ARGS__); \
        logger.Log(c);                                  \
    } while (0)

#define LOG_ERROR(logmsgformat, ...)                    \
    do                                                  \
    {                                                   \
        Logger &logger = Logger::GetInstance();         \
        logger.SetLogLevel(ERROR);                      \
        char c[1024] = {0};                             \
        snprintf(c, 1024, logmsgformat, ##__VA_ARGS__); \
        logger.Log(c);                                  \
    } while (0)