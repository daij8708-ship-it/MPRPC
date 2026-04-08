#include<iostream>
#include"mprpcapplication.h"
#include"user.pb.h"
#include"mprpcchannel.h"


int main(int argc, char** argv)
{
    //整个程序启动以后，想使用mprpc框架来享受rpc服务调用，一定要先调用框架的初始化函数
    MprpcApplication::Init(argc,argv);

    //演示调用远程发布的rpc方法Login

    fixbug::UserServiceRpc_Stub stub(new MprpcChannel());

    //rpc方法的请求参数
    fixbug::LoginRequest request;
    request.set_name("zhang san");
    request.set_pwd("123456");

    //rpc方法的响应
    fixbug::LoginResponse response;


    //发起rpc方法的调用，同步的rpc调用过程 MprpcChannel::callmethod
    stub.Login(nullptr,&request,&response,nullptr); //RpcChannel->RpcChannel::callMethod 集中来做所有rpc方法调用的参数序列化和网络发送

    //一次rpc调用完成，读调用的结果
    if(response.result().errcode()==0)
    {
        std::cout<<"rpc login success:"<<response.success()<<std::endl;
    }
    else
    {
        std::cout<<"rpc login error:"<<response.result().errmsg()<<std::endl;

    }

    //演示调用远程发布的rpc方法Register
    //rpc方法的请求参数
    fixbug::RegisterRequest req;
    req.set_id(2000);
    req.set_name("mprpc");
    req.set_pwd("123456");

    //rpc方法的响应
    fixbug::RegisterResponse res;

    //发起rpc方法的调用，同步的rpc调用过程 MprpcChannel::callmethod
    stub.Register(nullptr,&req,&res,nullptr); //RpcChannel->RpcChannel::callMethod 集中来做所有rpc方法调用的参数序列化和网络发送

    //一次rpc调用完成，读调用的结果
    if(res.result().errcode()==0)
    {
        std::cout<<"rpc Register success:"<<res.success()<<std::endl;
    }
    else
    {
        std::cout<<"rpc Register error:"<<res.result().errmsg()<<std::endl;

    }

    return 0;
}