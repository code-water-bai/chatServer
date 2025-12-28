#ifndef CHATSERVICE_H
#define CHATSERVICE_H

#include "json.h"
#include "unordered_map"
#include <functional>
#include <muduo/net/TcpServer.h>
#include <muduo/net/EventLoop.h>
#include "usermodle.h"
#include <unordered_map>
#include <mutex>
#include "offmsgmodel.h"
#include "friendmodel.h"
#include "groupmodel.h"

using namespace muduo::net;
using namespace muduo;
using json = nlohmann::json;
using namespace std::placeholders;

class ChatService {
public:
	using Func = std::function<void(const TcpConnectionPtr&, const json&, Timestamp)>;
	void Login(const TcpConnectionPtr& conn, const json&js, Timestamp time);
	void Reg(const TcpConnectionPtr& conn, const json &js, Timestamp time);
	void OneChat(const TcpConnectionPtr& conn, const json& js, Timestamp time);
	void AddFriend(const TcpConnectionPtr& conn, const json& js, Timestamp time);

	void AddGroup(const TcpConnectionPtr& conn, const json& js, Timestamp time);
	void CreatGroup(const TcpConnectionPtr& conn, const json& js, Timestamp time);
	void GroupChat(const TcpConnectionPtr& conn, const json& js, Timestamp time);

	void Logout(const TcpConnectionPtr& conn, const json& js, Timestamp time);

	static ChatService* getChatService();
	Func getFunc(int msgid);
	void clientCloseHandle(const TcpConnectionPtr& Ptr);
	void reset();
private:
	ChatService();
	std::unordered_map<int, Func> FuncMap_;
	UserModle UserModle_;
	std::unordered_map<int, TcpConnectionPtr> UserPtr_;
	std::mutex mutex_;

	OffMsgModel OffMsgModel_;
	FriendModel FriendModel_;
	GroupModel GroupModel_;
};


#endif