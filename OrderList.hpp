#ifndef ORDERLIST_HPP
#define ORDERLIST_HPP

#include <string>
#include "Order.hpp"
using namespace std;

class OrderList
{
private:
    OrderNode *head;
    int size;

public:
    OrderList();
    ~OrderList();

    // add
    string generateID();
    void addOrder(const Order &o);

    // Search
    OrderNode *findByID(const string &orderID) const;

    // Receipt and counting
    void displayReceipt(const string &customerID) const;
    int countOrders(const string &customerID) const;

    // Returns: returns false if order not found or qty > returnable
    bool processReturn(const string &orderID, int qty);

    void loadFromFile(const string &filename = "orders.txt");
    void saveToFile(const string &filename = "orders.txt") const;
};

#endif
