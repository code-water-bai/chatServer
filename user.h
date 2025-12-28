#pragma once
#include <string>

class User {
public:
	
	
	User(int id = -1,const std::string& name = "", const std::string& password = "",
		std::string state = "offline")
		:id_(id)
		,name_(name)
		,password_(password)
		,state_(state){}
	
	void setid(int id) { id_ = id; }
	void setname(const std::string& name) { name_ = name; }
	void setpassword(const std::string password) { password_ = password; }
	void setstate(std::string state) { state_ = state; }

	int id() { return id_; }
	std::string name() { return name_; }
	std::string password() { return password_; }
	std::string state() { return state_;  }
protected:
	int id_;
	std::string name_;
	std::string password_;
	std::string state_;
};