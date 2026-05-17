#pragma once
#include <string>
class User {
private:
	std::string username;
	std::string password;
	std::string id;
public:
	User() {}
	const std::string& getUsername() const {
		return username;
	}
	const std::string& getPassword() const {
		return password;
	}
	void setUsername(const std::string& new_Username) {
		username = new_Username;
	}
	void setPassword(const std::string& new_Password) {
		password = new_Password;
	}
};