#include "chatserver.h"
#include <functional>
#include "json.h"
#include "chatservice.h"

using json = nlohmann::json;

using namespace std::placeholders;
ChatServer::ChatServer(EventLoop* loop, const InetAddress& addr, const string& name)
	:server_(loop,addr,name)
	,loop_(loop)
{
	server_.setConnectionCallback(std::bind(&ChatServer::onConnection,this, _1));

	server_.setMessageCallback(std::bind(&ChatServer::onMessage,this, _1,_2,_3));

	server_.setThreadNum(4);
}

void ChatServer::start()
{
	server_.start();
}

void ChatServer::onConnection(const TcpConnectionPtr& Ptr)
{
	if (!Ptr->connected()) {
		ChatService::getChatService()->clientCloseHandle(Ptr);
		Ptr->shutdown();
	}

}

void ChatServer::onMessage(const TcpConnectionPtr& Ptr, Buffer* buf, Timestamp time)
{
	string msg = buf->retrieveAllAsString();
	json cur_json = json::parse(msg);
		
	auto func = ChatService::getChatService()->getFunc(cur_json["msgid"].get<int>());
	func(Ptr, cur_json, time);
}
