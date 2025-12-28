#pragma once
#include <vector>
#include <string>
#include "db.h"
#include "user.h"

class FriendModel {
public:
	void AddFriend(int userid, int friendid) {
		char buf[1024] = { 0 };
		sprintf(buf, "insert into friend values(%d , %d)",
			userid, friendid);

		MySQL mysql;
		if (mysql.connect()) {
			mysql.update(buf);
		}
	}
	

	std::vector<User> query(int userid) {
		char buf[1024] = { 0 };

		sprintf(buf, "select a.id,a.name,a.state from users a inner join friend b on b.friendid = a.id where b.userid = %d",userid);

		std::vector<User> vec;
		MySQL mysql;
		if (mysql.connect()) {
			MYSQL_RES* res = mysql.query(buf);
			if (res != nullptr) {
				MYSQL_ROW row;
				while (row = mysql_fetch_row(res)) {
					User user;
					user.setid(atoi(row[0]));
					user.setname(row[1]);
					user.setstate(row[2]);
					vec.push_back(user);
				}
				mysql_free_result(res);
			}
		}
		return vec;
	}

};