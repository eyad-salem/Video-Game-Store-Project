#include "Admin.hpp"

using namespace std;

Admin::Admin() : adminID(""), username(""), password("") {}

Admin::Admin(const string& id, const string& user, const string& pass)
    : adminID(id), username(user), password(pass) {
}

string Admin::getAdminID() const { return adminID; }
string Admin::getUsername() const { return username; }
string Admin::getPassword() const { return password; }

void Admin::setUsername(const string& user) { username = user; }
void Admin::setPassword(const string& pass) { password = pass; }

bool Admin::checkPassword(const string& pass) const {
    return password == pass;
}

string Admin::toFileString() const {
    return adminID + "|" + username + "|" + password;
}