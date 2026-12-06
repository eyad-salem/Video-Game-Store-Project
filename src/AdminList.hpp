#pragma once
#ifndef ADMINLIST_HPP
#define ADMINLIST_HPP

#include <string>
#include "Admin.hpp"

// Singly linked list node (next pointer only)
class AdminNode {
public:
    Admin data;
    AdminNode* next;

    AdminNode() : data(), next(0) {}
    explicit AdminNode(const Admin& a) : data(a), next(0) {}
};

class AdminList {
private:
    AdminNode* head;
    AdminNode* tail;   // O(1) append (still a singly linked list)
    int count;

    // non-copyable (owns raw nodes)
    AdminList(const AdminList&);
    AdminList& operator=(const AdminList&);

public:
    AdminList();
    ~AdminList();

    void clear();
    int  size() const;
    bool isEmpty() const;

    // Returns false if adminID or username already exists
    bool addAdmin(const Admin& admin);

    // Next free ID: A5001, A5002, ...
    std::string generateID() const;

    AdminNode* findByID(const std::string& adminID) const;
    AdminNode* findByUsername(const std::string& username) const;

    // Returns the matching node, or NULL (0) on bad credentials
    AdminNode* signIn(const std::string& username, const std::string& password) const;

    // Both return true on success. Default file: admins.txt
    bool loadFromFile(const std::string& filename = "admins.txt");
    bool saveToFile(const std::string& filename = "admins.txt") const;
};

#endif