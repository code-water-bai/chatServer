#include "chatservice.h"
#include "public.h"
#include "muduo/base/Logging.h"
#include <vector>


void ChatService::Login(const TcpConnectionPtr& conn, const json&js, Timestamp time)
{
	User user;
	int id = js["id"].get<int>();
	std::string pwd = js["password"];
	
	user =  UserModle_.query(id);

	json response;
	if (user.id() == id && user.password() == pwd)
	{
		if (user.state() == "online") {

			response["msgid"] = LOG_MSG_ACK;
			response["errnomsh"] = "user is logining";
			response["errno"] = 2;
			conn->send(response.dump());
			return;

		}

		user.setstate("online");
		if (UserModle_.update(user)) {

			response["msgid"] = LOG_MSG_ACK;
			response["name"] = user.name();
			response["id"] = user.id();
			response["errno"] = 0;

			{
				std::lock_guard<std::mutex> lock(mutex_);
				UserPtr_.insert({ user.id(),conn });
				std::vector<std::string> vec = OffMsgModel_.queMsg(user.id());
				if (vec.size()) {
					response["offlinemsg"] = vec;
					OffMsgModel_.remove(user.id());
				}
			}
		
		

			std::vector<User> vec = FriendModel_.query(id);

			if (vec.size())
			{
				std::vector<std::string> vec2;
				for (auto& user : vec)
				{
					json js;
					js["id"] = user.id();
					js["name"] = user.name();
					js["state"] = user.state();
					vec2.emplace_back(js.dump());
				}
				response["friends"] = vec2;
			}

			vector<Group> groupuserVec = GroupModel_.queryGroups(id);
			if (!groupuserVec.empty())
			{
				// group:[{groupid:[xxx, xxx, xxx, xxx]}]
				vector<string> groupV;
				for (Group& group : groupuserVec)
				{
					json grpjson;
					grpjson["id"] = group.getId();
					grpjson["groupname"] = group.getName();
					grpjson["groupdesc"] = group.getDesc();
					vector<string> userV;
					for (GroupUser& user : group.getUsers())
					{
						json js;
						js["id"] = user.id();
						js["name"] = user.name();
						js["state"] = user.state();
						js["role"] = user.getRole();
						userV.push_back(js.dump());
					}
					grpjson["users"] = userV;
					groupV.push_back(grpjson.dump());
				}

				response["groups"] = groupV;
			}
			
			conn->send(response.dump());
		}
		else 
		{
			response["msgid"] = LOG_MSG_ACK;
			response["errnomsh"] = "database wrong";
			response["errno"] = 3;
			conn->send(response.dump());
			return;
		}
		
	}
	else
	{
		response["msgid"] = LOG_MSG_ACK;
		response["errno"] = 1;
		response["errnomsh"] = "id or passwd is wrong";
		conn->send(response.dump());
	}
}

void ChatService::Reg(const TcpConnectionPtr& conn, const json &js, Timestamp time)
{
	User user;
	std::string name = js["name"];
	std::string pwd = js["password"];
	user.setname(name);
	user.setpassword(pwd);
	bool state = UserModle_.insert(user);

	json response;
	if (state) 
	{
		response["msgid"] = REG_MSG_ACK;
		response["id"] = user.id();
		response["errno"] = 0;
		conn->send(response.dump());
	}
	else
	{
		response["msgid"] = REG_MSG_ACK;
		response["errno"] = 1;
		conn->send(response.dump());
	}

}

void ChatService::OneChat(const TcpConnectionPtr& conn, const json& js, Timestamp time)
{
	int to_id = js["to"].get<int>();
	std::string str = js.dump();
	LOG_INFO << __FILE__ << " " << __LINE__ << str;

	{
		std::lock_guard<std::mutex> lock(mutex_);
		if (UserPtr_.find(to_id) != UserPtr_.end()) {
			auto Ptr_ = UserPtr_[to_id];
			Ptr_->send(js.dump());
			return;
		}
	
		OffMsgModel_.addMsg(to_id,js.dump());
	}

}

void ChatService::AddFriend(const TcpConnectionPtr& conn, const json& js, Timestamp time)
{
	int userid = js["userid"].get<int>();
	int friendid = js["friendid"].get<int>();

	FriendModel_.AddFriend(userid, friendid);
}

void ChatService::AddGroup(const TcpConnectionPtr& conn, const json& js, Timestamp time)
{
	int userid = js["id"].get<int>();
	int groupid = js["groupid"].get<int>();
	GroupModel_.addGroup(userid, groupid, "normal");
}

void ChatService::CreatGroup(const TcpConnectionPtr& conn, const json& js, Timestamp time)
{
	int userid = js["id"].get<int>();
	string name = js["groupname"];
	string desc = js["groupdesc"];

	// 存储新创建的群组信息
	Group group(-1, name, desc);
	if (GroupModel_.createGroup(group))
	{
		// 存储群组创建人信息
		GroupModel_.addGroup(userid, group.getId(), "creator");
	}
}

void ChatService::GroupChat(const TcpConnectionPtr& conn, const json& js, Timestamp time)
{
	int userid = js["id"].get<int>();
	int groupid = js["groupid"].get<int>();
	vector<int> useridVec = GroupModel_.queryGroupUsers(userid, groupid);

	lock_guard<mutex> lock(mutex_);
	for (int id : useridVec)
	{
		auto it = UserPtr_.find(id);
		if (it != UserPtr_.end())
		{
			// 转发群消息
			it->second->send(js.dump());
		}
		else
		{
			// 查询toid是否在线 
			/*User user = UserModle_.query(id);
			if (user.state() == "online")
			{
				_redis.publish(id, js.dump());
			}*/
			
				// 存储离线群消息
				OffMsgModel_.addMsg(id, js.dump());
		}
	}
}

void ChatService::Logout(const TcpConnectionPtr& conn, const json& js, Timestamp time)
{
	
	
		int userid = js["id"].get<int>();

		{
			lock_guard<mutex> lock(mutex_);
			auto it = UserPtr_.find(userid);
			if (it != UserPtr_.end())
			{
				UserPtr_.erase(it);
			}
		}

		// 用户注销，相当于就是下线，在redis中取消订阅通道
		//_redis.unsubscribe(userid);

		// 更新用户的状态信息
		User user(userid, "", "", "offline");
		UserModle_.update(user);
	

}

ChatService* ChatService::getChatService()
{
	static ChatService only_instance;
	return &only_instance;
}

ChatService::Func ChatService::getFunc(int msgid)
{
	auto it = FuncMap_.find(msgid);
	if (it == FuncMap_.end()) {
		LOG_ERROR << "msgid " << msgid << "can't find";
		return [=](const TcpConnectionPtr& conn, const json js, Timestamp time)->void {

			};
	}
	else 
	{
		return it->second;
	}
}

void ChatService::clientCloseHandle(const TcpConnectionPtr& Ptr)
{
	User user;
	{
		std::lock_guard<std::mutex> lock(mutex_);
		for (auto it = UserPtr_.begin(); it != UserPtr_.end(); it++) {
			
			if (it->second == Ptr) {
				user.setid(it->first);
				UserPtr_.erase(it);
				break;
			}
		}
	}

	if (user.id() != -1) {
		user.setstate("offline");
		UserModle_.update(user);
	}
}

void ChatService::reset()
{
	UserModle_.reset();
}

ChatService::ChatService()
{
	FuncMap_.insert({ LOG_MSG,std::bind(&ChatService::Login,this,_1,_2,_3) });
	FuncMap_.insert({ REG_MSG,std::bind(&ChatService::Reg,this,_1,_2,_3) });
	FuncMap_.insert({ ONE_CHAT_MSG,std::bind(&ChatService::OneChat,this,_1,_2,_3) });
	FuncMap_.insert({ ADD_FRIEND_MSG,std::bind(&ChatService::AddFriend,this,_1,_2,_3) });

	FuncMap_.insert({ CREATE_GROUP_MSG,std::bind(&ChatService::CreatGroup,this,_1,_2,_3) });
	FuncMap_.insert({ ADD_GROUP_MSG,std::bind(&ChatService::AddGroup,this,_1,_2,_3) });
	FuncMap_.insert({ GROUP_CHAT_MSG,std::bind(&ChatService::GroupChat,this,_1,_2,_3) });

	FuncMap_.insert({ LOGINOUT_MSG,std::bind(&ChatService::Logout,this,_1,_2,_3) });
}
