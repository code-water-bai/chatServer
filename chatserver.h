#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <muduo/net/TcpServer.h>
#include <muduo/net/EventLoop.h>

using namespace muduo::net;
using namespace muduo;

class ChatServer {
public:
	ChatServer( EventLoop* loop, const InetAddress& addr, const string& name);
	void start();
	void onConnection(const TcpConnectionPtr& Ptr);
	void onMessage(const TcpConnectionPtr& Ptr, Buffer* buf, Timestamp time);
	
private:
	TcpServer server_;
	EventLoop* loop_;
};

#endif