#ifndef CUSTOMER_HPP
#define CUSTOMER_HPP

#include <string>

using namespace std;

class Customer {
private:
    string customerID;
    string name;
    string password;

public:
    Customer();
    Customer(const string& id, const string& name, const string& password);

    string getCustomerID() const;
    string getName() const;
    string getPassword() const;

    void setName(const string& n);
    void setPassword(const string& p);

    bool checkPassword(const string& pass) const;
    void display() const;
    string toFileString() const;
};

struct CustomerNode {
    Customer data;
    CustomerNode* next;
    CustomerNode(const Customer& c) : data(c), next(nullptr) {}
};

#endif
