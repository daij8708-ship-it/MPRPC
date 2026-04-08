#include"mprpcchannel.h"
#include<string>
#include"rpcheader.pb.h"
#include <sys/types.h>         
#include <sys/socket.h>
#include<error.h>
#include"mprpcapplication.h"
#include <netinet/in.h>
#include <arpa/inet.h>
#include<unistd.h>
#include"mprpccontroller.h"
#include"zookeeperutil.h"




/*
数据格式：
header_size + service_name + method_name + args_size + args
*/
 //所有通过stub代理对象调用的rpc方法，都走到这里了，统一做rpc方法调用的数据序列化和网络发送
void MprpcChannel::CallMethod(const google::protobuf::MethodDescriptor* method,
                          google::protobuf::RpcController* controller, const google::protobuf::Message* request,
                          google::protobuf::Message* response, google::protobuf::Closure* done)
{
    const google::protobuf::ServiceDescriptor* sd = method->service();
    std::string service_name = sd->name();//service_name
    std::string method_name=method->name();//method_name

    //获取参数序列化字符串长度
    uint32_t args_size=0;
    std::string args_str;
    if(request->SerializeToString(&args_str))
    {
        args_size=args_str.size();
    }
    else
    {
        controller->SetFailed("serialize request error!");
        return;
    }


    //定义rpc的请求header
    mprpc::RpcHeader rpcheader;
    rpcheader.set_service_name(service_name);
    rpcheader.set_method_name(method_name);
    rpcheader.set_args_size(args_size);

    uint32_t header_size=0;
    std::string rpc_header_str;
    if(rpcheader.SerializeToString(&rpc_header_str))
    {
        header_size=rpc_header_str.size();
    }
    else
    {
        controller->SetFailed("serialize rpc header error!");
        return;
    }

    //组织待发送的rpc请求的字符串
    std::string send_rpc_str;
    send_rpc_str.insert(0,std::string((char*)&header_size,4));
    send_rpc_str+=rpc_header_str;
    send_rpc_str+=args_str;

    //打印调试信息
    std::cout<<"================================="<<std::endl;
    std::cout<<"header_size:"<<header_size<<std::endl;
    std::cout<<"rpc_header_str:"<<rpc_header_str<<std::endl;
    std::cout<<"service_name:"<<service_name<<std::endl;
    std::cout<<"method_name:"<<method_name<<std::endl;
    std::cout<<"args_str:"<<args_str<<std::endl;
    std::cout<<"================================="<<std::endl;

    int clientfd = socket(AF_INET,SOCK_STREAM,0);
    if(-1==clientfd)
    {
        char errTex[512]={0};
        sprintf(errTex,"create socket error! error:%d",errno);
        controller->SetFailed(errTex);
        return;
    }
    //读取配置文件rpcserver的信息
    //std::string ip=MprpcApplication::GetInstance().GetMprpcConfig().Load("rpcserverip");
    //uint16_t port=atoi(MprpcApplication::GetInstance().GetMprpcConfig().Load("rpcserverport").c_str());
    //rpc调用方像调用service_name的method_name服务，需要查询zk上该服务所在的host信息
    ZkClient zkCli;
    zkCli.Start();
    std::string method_path="/"+service_name+"/"+method_name;
    std::string host_data=zkCli.GetData(method_path.c_str());
    if(host_data=="")
    {
        controller->SetFailed(method_path+" is not exist!");
        return;
    }
    int idx=host_data.find(":");
    if(-1==idx)
    {
        controller->SetFailed(method_path+" address is invalid!");
        return;
    }
    std::string ip=host_data.substr(0,idx);
    uint32_t port = atoi(host_data.substr(idx+1,host_data.size()-idx).c_str());
    struct sockaddr_in server_addr;
    server_addr.sin_addr.s_addr=inet_addr(ip.c_str());
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);

    //连接rpc服务节点
    if(-1==connect(clientfd,(struct sockaddr*)&server_addr,sizeof(server_addr)))
    {
        char errTex1[512]={0};
        sprintf(errTex1,"connect error! error:%d",errno);
        controller->SetFailed(errTex1);
        close(clientfd);
        return;
    }

    //发送rpc请求
    if(-1==send(clientfd,send_rpc_str.c_str(),send_rpc_str.size(),0))
    {
        char errTex2[512]={0};
        sprintf(errTex2,"send error! error:%d",errno);
        controller->SetFailed(errTex2);
        close(clientfd);
        return;
    }


    //接收rpc的响应值
    char recv_buf[1024]={0};
    int recv_size=0;
    if(-1==(recv_size = recv(clientfd,&recv_buf,1024,0)))
    {
        char errTex3[512]={0};
        sprintf(errTex3,"recv error! error:%d",errno);
        controller->SetFailed(errTex3);
        close(clientfd);
        return;
    }

    //反序列化rpc调用的响应数据
    //std::string response_str(recv_buf,0,recv_size);  //bug出现问题，recv_buf中遇到、0后面的数据就存不下来
    //if(!response->ParseFromString(response_str))
    if(!response->ParseFromArray(recv_buf,recv_size))
    {
        char errTex4[512]={0};
        snprintf(errTex4,recv_size, "parse error! error:%d response_str:%s",errno, recv_buf);
        controller->SetFailed(errTex4);
        close(clientfd);
        return;
    }
    close(clientfd);
}