#pragma once
#include "Handle_User.hpp"
#include <string>
#include <unordered_map>

class Server {
private:
	std::string server_id;
	std::string server_host_id;
	std::unordered_map<std::string, std::string> users;
public:
	int max_conn;
	int cur_conn;
	Server(int new_max_conn, int new_cur_conn) : max_conn(new_max_conn), cur_conn(new_cur_conn) {}
	std::string get_sID() {
		return server_id;
	}
	std::string get_hID() {
		return server_host_id;
	}
	void set_sID(std::string new_sid) {
		server_id = new_sid;
	}
	void set_hID(std::string new_hid) {
		server_host_id = new_hid;
	}

};

class Local_Server : public Server {
private:
	std::string LAN_code;
};