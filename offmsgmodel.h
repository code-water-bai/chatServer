#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include <mutex>
#include "db.h"

class OffMsgModel {
public:

	void addMsg(int id, std::string msg) {
		//LOG_INFO << msg;
		char buf[1024] = { 0 };
		sprintf(buf, "insert into offlinemessage(userid,message) values(%d ,'%s')",id,msg.c_str());

		MySQL mysql;
		if (mysql.connect()) {
			mysql.update(buf);
		}
		
	}

	void remove(int id) {
		char buf[1024] = { 0 };
		sprintf(buf, "delete from offlinemessage where userid = %d",
			id);

		MySQL mysql;
		if (mysql.connect()) {
			mysql.update(buf);
		}
	}
	
	std::vector<std::string> queMsg(int id) {

		char buf[1024] = { 0 };

		sprintf(buf, "select message from offlinemessage where userid = %d", id);
		std::vector<std::string> vec;
		MySQL mysql;
		if (mysql.connect()) {
			MYSQL_RES* res = mysql.query(buf);
			if (res != nullptr) {
				MYSQL_ROW row;

				while ((row = mysql_fetch_row(res)) != nullptr) {
					vec.emplace_back(row[0]);
				}

				mysql_free_result(res);
				return vec;
			}
			return vec;
		}
		

	}


};