#include "Customer.hpp"
#include <iostream>

Customer::Customer() : customerID(""), name(""), password("") {}

Customer::Customer(const string& id, const string& n, const string& p)
    : customerID(id), name(n), password(p) {}

string Customer::getCustomerID() const { return customerID; }
string Customer::getName() const { return name; }
string Customer::getPassword() const { return password; }

void Customer::setName(const string& n) { name = n; }
void Customer::setPassword(const string& p) { password = p; }

bool Customer::checkPassword(const string& pass) const {
    return password == pass;
}

void Customer::display() const {
    cout << "ID: " << customerID << " | Name: " << name << endl;
}

string Customer::toFileString() const {
    return customerID + "|" + name + "|" + password;
}
