#include "AdminList.hpp"
#include <fstream>
#include <cstdlib>
#include <sstream>

AdminList::AdminList() : head(0), tail(0), count(0) {}

AdminList::~AdminList() { clear(); }

void AdminList::clear() {
    while (head != 0) {
        AdminNode* tmp = head;
        head = head->next;
        delete tmp;
    }
    tail = 0;
    count = 0;
}

int  AdminList::size() const { return count; }
bool AdminList::isEmpty() const { return head == 0; }

bool AdminList::addAdmin(const Admin& admin) {
    if (findByID(admin.getAdminID()) != 0) return false;
    if (findByUsername(admin.getUsername()) != 0) return false;

    AdminNode* node = new AdminNode(admin);
    if (head == 0) head = tail = node;
    else { tail->next = node; tail = node; }
    ++count;
    return true;
}

std::string AdminList::generateID() const {
    int maxNum = 5000;
    for (AdminNode* cur = head; cur != 0; cur = cur->next) {
        std::string id = cur->data.getAdminID();
        if (id.size() > 1) {
            int n = std::atoi(id.c_str() + 1);
            if (n > maxNum) maxNum = n;
        }
    }
    std::ostringstream oss;
    oss << "A" << (maxNum + 1);
    return oss.str();
}

AdminNode* AdminList::findByID(const std::string& adminID) const {
    for (AdminNode* cur = head; cur != 0; cur = cur->next)
        if (cur->data.getAdminID() == adminID) return cur;
    return 0;
}

AdminNode* AdminList::findByUsername(const std::string& username) const {
    for (AdminNode* cur = head; cur != 0; cur = cur->next)
        if (cur->data.getUsername() == username) return cur;
    return 0;
}

AdminNode* AdminList::signIn(const std::string& username, const std::string& password) const {
    AdminNode* node = findByUsername(username);
    if (node != 0 && node->data.checkPassword(password)) return node;
    return 0;
}

bool AdminList::loadFromFile(const std::string& filename) {
    std::ifstream in(filename.c_str());
    if (!in.is_open()) return false;

    clear();
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty()) continue;

        // split into exactly 3 fields: adminID|username|password
        std::string::size_type p1 = line.find('|');
        if (p1 == std::string::npos) continue;
        std::string::size_type p2 = line.find('|', p1 + 1);
        if (p2 == std::string::npos) continue;

        std::string id = line.substr(0, p1);
        std::string user = line.substr(p1 + 1, p2 - p1 - 1);
        std::string pass = line.substr(p2 + 1);
        addAdmin(Admin(id, user, pass));
    }
    in.close();
    return true;
}

bool AdminList::saveToFile(const std::string& filename) const {
    std::ofstream out(filename.c_str());
    if (!out.is_open()) return false;
    for (AdminNode* cur = head; cur != 0; cur = cur->next)
        out << cur->data.toFileString() << "\n";
    out.close();
    return true;
}