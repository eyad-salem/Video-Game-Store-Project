#pragma once
#ifndef ADMINLIST_HPP
#define ADMINLIST_HPP

#include <string>
#include "Admin.hpp"

using namespace std;


class AdminNode {
public:
    Admin data;
    AdminNode* next;

    AdminNode() : data(), next(nullptr) {}
    explicit AdminNode(const Admin& a) : data(a), next(nullptr) {}
};

class AdminList {
private:
    AdminNode* head;
    AdminNode* tail;   
    int count;

    
    AdminList(const AdminList&);
    AdminList& operator=(const AdminList&);

public:
    AdminList();
    ~AdminList();

    void clear();
    int  size() const;
    bool isEmpty() const;

    
    bool addAdmin(const Admin& admin);

    string generateID() const;

    AdminNode* findByID(const string& adminID) const;
    AdminNode* findByUsername(const string& username) const;

   
    AdminNode* signIn(const string& username, const string& password) const;

    
    bool loadFromFile(const string& filename = "admins.txt");
    bool saveToFile(const string& filename = "admins.txt") const;
};

#endif