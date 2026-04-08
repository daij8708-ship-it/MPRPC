#include"test.protobuf.pb.h"
#include<iostream>
#include<string>
using namespace fixbug;
int main()
{
    LoginResponse rsp;
    ResultCode* rc = rsp.mutable_result();
    rc->set_errcode(1);
    rc->set_errmsg("登陆处理失败");

    GetFriendListResponse rsp2;
    ResultCode* rc2=rsp2.mutable_result();
    rc->set_errcode(0);
    
    User* user1=rsp2.add_friend_list();
    user1->set_name("zhangsan");
    user1->set_age(20);
    user1->set_sex(User::MAN);

    User* user2=rsp2.add_friend_list();
    user1->set_name("aaa");
    user1->set_age(21);
    user1->set_sex(User::MAN);

    std::cout<<rsp2.friend_list_size()<<std::endl;

    return 0;
}

int main1()
{

    //封装了login请求对象的数据
    fixbug::LoginRequest req;
    req.set_name("zhangsan");
    req.set_pwd("123456");
    
    //对象数据序列化 =》char*
    std::string send_str;
    if(req.SerializeToString(&send_str))
    {

        std::cout<<send_str<<std::endl;
    }

    //从send_str反序列化一个login请求对象
    fixbug::LoginRequest reqB;
    if(reqB.ParseFromString(send_str))
    {
        std::cout<<reqB.name()<<std::endl;
        std::cout<<reqB.pwd()<<std::endl;
    }

    return 0;
}