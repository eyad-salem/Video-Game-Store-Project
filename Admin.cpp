#include "Admin.hpp"

Admin::Admin() : adminID(""), username(""), password("") {}

Admin::Admin(const std::string& id, const std::string& user, const std::string& pass)
    : adminID(id), username(user), password(pass) {
}

std::string Admin::getAdminID() const { return adminID; }
std::string Admin::getUsername() const { return username; }
std::string Admin::getPassword() const { return password; }

void Admin::setUsername(const std::string& user) { username = user; }
void Admin::setPassword(const std::string& pass) { password = pass; }

bool Admin::checkPassword(const std::string& pass) const {
    return password == pass;
}

std::string Admin::toFileString() const {
    return adminID + "|" + username + "|" + password;
}