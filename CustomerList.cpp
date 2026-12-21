#include "CustomerList.hpp"
#include <iostream>
#include <fstream>

CustomerList::CustomerList() : head(nullptr), tail(nullptr) {}

CustomerList::~CustomerList() { clear(); }

void CustomerList::clear() {
    while (head != nullptr) {
        CustomerNode* tmp = head;
        head = head->next;
        delete tmp;
    }
    tail = nullptr;
}

void CustomerList::appendNode(const Customer& c) {
    CustomerNode* node = new CustomerNode(c);
    if (head == nullptr) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
}

string CustomerList::generateID() const {
    int maxNum = 5000;
    for (CustomerNode* cur = head; cur != nullptr; cur = cur->next) {
        string id = cur->data.getCustomerID();
        if (id.length() > 1) {
            try {
                int num = stoi(id.substr(1));
                if (num > maxNum) maxNum = num;
            }
            catch (...) {
            }
        }
    }
    return "C" + to_string(maxNum + 1);
}

string CustomerList::addCustomer(const string& name, const string& password) {
    string id = generateID();
    appendNode(Customer(id, name, password));
    return id;
}

CustomerNode* CustomerList::findByID(const string& id) const {
    for (CustomerNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getCustomerID() == id) return cur;
    }
    return nullptr;
}

CustomerNode* CustomerList::signIn(const string& id, const string& password) const {
    CustomerNode* node = findByID(id);
    if (node != nullptr && node->data.checkPassword(password)) return node;
    return nullptr;
}

bool CustomerList::isEmpty() const { return head == nullptr; }

void CustomerList::displayAll() const {
    if (head == nullptr) {
        cout << "No customers found.\n";
        return;
    }
    for (CustomerNode* cur = head; cur != nullptr; cur = cur->next)
        cur->data.display();
}

bool CustomerList::loadFromFile(const string& filename) {
    ifstream in(filename.c_str());
    if (!in.is_open()) return false;

    clear();
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty()) continue;

        size_t p1 = line.find('|');
        if (p1 == string::npos) continue;
        size_t p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) continue;

        string id   = line.substr(0, p1);
        string name = line.substr(p1 + 1, p2 - p1 - 1);
        string pass = line.substr(p2 + 1);
        appendNode(Customer(id, name, pass));
    }
    in.close();
    return true;
}

bool CustomerList::saveToFile(const string& filename) const {
    ofstream out(filename.c_str());
    if (!out.is_open()) return false;
    for (CustomerNode* cur = head; cur != nullptr; cur = cur->next)
        out << cur->data.toFileString() << "\n";
    out.close();
    return true;
}
