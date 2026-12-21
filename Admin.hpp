#ifndef ADMIN_HPP
#define ADMIN_HPP

#include <string>

using namespace std;

class Admin
{
private:
    string adminID;
    string username;
    string password;

public:
    Admin();
    Admin(const string &id, const string &user, const string &pass);

    string getAdminID() const;
    string getUsername() const;
    string getPassword() const;

    void setUsername(const string &user);
    void setPassword(const string &pass);

    bool checkPassword(const string &pass) const;
    string toFileString() const;
};

#endif
