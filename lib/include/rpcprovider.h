#pragma once
#include"google/protobuf/service.h"
#include<memory>
#include<muduo/net/TcpServer.h>
#include<muduo/net/EventLoop.h>
#include<muduo/net/InetAddress.h>
#include<muduo/net/TcpConnection.h>
#include<functional>
#include<google/protobuf/descriptor.h>
#include<string>
#include<unordered_map>
#include"logger.h"
//框架提供的专门服务发布rpc服务的网络对象类

class RpcProvider
{
public:
    RpcProvider();

    //这里是框架提供给外部使用的，可以发布rpc方法的函数接口
    void NotifyService(google::protobuf::Service* service);

    //启动rpc服务节点，开始提供rpc远程网络接口服务
    void Run();


    //
private:

    void onConnectionCallback(const muduo::net::TcpConnectionPtr& conn);

    void onMessageCallback(const muduo::net::TcpConnectionPtr& conn,
                            muduo::net::Buffer* buf,
                            muduo::Timestamp time);
    //组合EventLoop
    muduo::net::EventLoop m_eventLoop;

    //服务类型信息
    struct ServiceInfo
    {
        google::protobuf::Service* m_service;//保存服务对象
        std::unordered_map<std::string,const google::protobuf::MethodDescriptor*> m_methodMap;//保存服务方法
    };
    //存储注册成功的服务对象和其服务方法的所有信息
    std::unordered_map<std::string, ServiceInfo> m_serviceMap;


    //Closure的回调操作，yongyuxuliehuarpc的响应和网络发送
    void sendRpcResponse(const muduo::net::TcpConnectionPtr& conn,google::protobuf::Message* response);
};