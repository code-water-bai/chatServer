#pragma once
#include "user.h"
#include "db.h"
#include <iostream>

class UserModle {
public:
	bool insert( User& user) {

		char buf[1024] = { 0 };
		sprintf(buf, "insert into users(name , password , state) values('%s' , '%s' , '%s')",
			user.name().c_str(), user.password().c_str(), user.state().c_str());

		MySQL mysql;
		if (mysql.connect()) {
			if (mysql.update(buf)) {
				int cur_id = mysql_insert_id(mysql.getMYSQL());
				user.setid(cur_id);
				return true;
			}
		}

		return false;
	}

	User query(int id) {
		char buf[1024] = { 0 };
		
		sprintf(buf, "select * from users where id = %d", id);

		MySQL mysql;
		if (mysql.connect()) {
			MYSQL_RES* res = mysql.query(buf);
			if (res != nullptr) {
				MYSQL_ROW row = mysql_fetch_row(res);
				if (row != nullptr) {
					User user;
					user.setid(atoi(row[0]));
					user.setname(row[1]);
					user.setpassword(row[2]);
					user.setstate(row[3]);
					mysql_free_result(res);
					return user;
				}
			}
		}
		return User();
	}

	bool update(User user) {

		char buf[1024] = { 0 };
		sprintf(buf, "update users set state = '%s' where id = %d",
			user.state().c_str(),user.id());

		MySQL mysql;
		if (mysql.connect()) {
			if (mysql.update(buf)) {
				return true;
			}
		}

		return false;

	}

	void reset() {
		char buf[1024] = "update users set state = 'offline' where state = 'online'";
		
		MySQL mysql;
		if (mysql.connect()) {
			mysql.update(buf);
		}
	}
};