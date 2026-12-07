#ifndef CUSTOMERLIST_HPP
#define CUSTOMERLIST_HPP

#include "Customer.hpp"
#include <string>

using namespace std;

class CustomerList {
private:
    CustomerNode* head;
    CustomerNode* tail;

    void appendNode(const Customer& c);
    void clear();

    CustomerList(const CustomerList&);
    CustomerList& operator=(const CustomerList&);

public:
    CustomerList();
    ~CustomerList();

    string addCustomer(const string& name, const string& password);

    string generateID() const;

    CustomerNode* findByID(const string& id) const;

    CustomerNode* signIn(const string& id, const string& password) const;

    bool isEmpty() const;
    void displayAll() const;

    bool loadFromFile(const string& filename);
    bool saveToFile(const string& filename) const;
};

#endif
