#ifndef DB_H
#define DB_H

#include <mysql/mysql.h>
#include <string>
#include "muduo/base/Logging.h"

using namespace muduo;

static std::string server = "127.0.0.1";
static std::string user = "root";
static std::string password = "bai147258";
static std::string dbname = "chat";

class MySQL {
public:
	MySQL() 
	{
		conn_ = mysql_init(nullptr);
	}

	~MySQL()
	{
		if (conn_ != nullptr) 
		{
			mysql_close(conn_);
		}
	}

	bool connect()
	{
		MYSQL* p = mysql_real_connect(conn_, server.c_str(),
			user.c_str(), password.c_str(), dbname.c_str(),
			3306, nullptr, 0);
		if (p != nullptr)
		{
			mysql_query(conn_, "set names  utf8mb4");
		}
		return p;
	}

	bool update(string sql) {
		if (mysql_query(conn_, sql.c_str()))
		{
			LOG_INFO << __FILE__ << ":" << __LINE__ <<
				":" << sql << mysql_error(conn_);
			return false;
		}
		return true;
	}

	MYSQL_RES* query(string sql)
	{
		if (mysql_query(conn_, sql.c_str()))
		{
			LOG_INFO << __FILE__ << ":" << __LINE__
				<< ":" << sql << mysql_error(conn_);
			return nullptr;
		}
		return mysql_use_result(conn_);
	}

	 MYSQL* getMYSQL()  { return conn_; }
private:
	MYSQL* conn_;
};



#endif
