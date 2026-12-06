#p#ifndef ADMIN_HPP
#define ADMIN_HPP

#include <string>


class Admin {
private:
    std::string adminID;
    std::string username;
    std::string password;

public:
    Admin();
    Admin(const std::string& id, const std::string& user, const std::string& pass);

    std::string getAdminID() const;
    std::string getUsername() const;
    std::string getPassword() const;

    void setUsername(const std::string& user);
    void setPassword(const std::string& pass);

    bool checkPassword(const std::string& pass) const;
    std::string toFileString() const;
};

#endif
ragma once
