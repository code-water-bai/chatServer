#pragma once

enum MSG_TYPE {
	LOG_MSG= 1,//登陆消息1
	REG_MSG, //注册消息2
	REG_MSG_ACK, //注册回复消息3
	LOG_MSG_ACK,//登录回复消息4
	ONE_CHAT_MSG,//聊天消息5
	ADD_FRIEND_MSG,//添加好友的消息6


	CREATE_GROUP_MSG,//创建群组
	ADD_GROUP_MSG,//加入群组
	GROUP_CHAT_MSG,//群组聊天

	LOGINOUT_MSG,//退出
	

};