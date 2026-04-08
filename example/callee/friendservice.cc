#include <iostream>
#include <string>
#include<vector>
#include"mprpcapplication.h"
#include"rpcprovider.h"
#include"friend.pb.h"

/*
UserService原来是一个本地服务，提供了两个进程内的本地方法，Login和GetFriendLists
*/
class FriendService:public fixbug::FriendServiceRpc//使用在rpc服务发布端（rpc服务提供者）
{
public:
    std::vector<std::string> GetFriendsList(uint32_t userid)
    {
        std::cout << "doing GetFriendsList service!" << std::endl;
        std::cout << "userid:" << userid <<  std::endl;
        std::vector<std::string> vec;
        vec.push_back("gao yang");
        vec.push_back("liu hong");
        vec.push_back("wang shuo");

        return vec;
    }


    //重写基类 UserServiceRpc的虚函数，下面这些方法都是框架直接调用的
    void GetFriendsList(::google::protobuf::RpcController* controller,
                       const ::fixbug::GetFriendsListRequest* request,
                       ::fixbug::GetFriendsListResponse* response,
                       ::google::protobuf::Closure* done)
    {
        //框架给业务上报了请求参数GetFriendsListRequest，应用获取相应数据做本地业务
        uint32_t userid=request->userid();

        std::vector<std::string> vec = GetFriendsList(userid);//做本地业务

        //把响应写入
        fixbug::ResultCode *code=response->mutable_result();
        code->set_errcode(0);
        code->set_errmsg("");
        for(std::string &name:vec)
        {
            std::string* p = response->add_friends();
            *p=name;
        }
        

        //执行回调操作 执行响应对象数据的序列化和网络发送（都是由框架完成的）
        done->Run();
    }


};

int main(int argc, char**argv)
{
    //调用框架的初始化操作
    MprpcApplication::Init(argc, argv);
    
    //provider是一个rpc网络服务对象，把FriendService对象发布到rpc节点上
    RpcProvider provider;
    provider.NotifyService(new FriendService());


    //启动一个rpc服务器发布节点,Run以后，进程进入阻塞状态，等待远程derpc调用请求
    provider.Run();

    return 0;
}