#ifndef ORDER_HPP
#define ORDER_HPP

#include <string>
using namespace std;

class Order
{
private:
    string orderID;
    string customerID;
    string productID;
    int quantity;
    double unitPrice;
    int returnedQty;

public:
    Order();
    Order(string orderID, string customerID, string productID,
          int quantity, double unitPrice, int returnedQty = 0);

    string getOrderID() const;
    string getCustomerID() const;
    string getProductID() const;
    int getQuantity() const;
    double getUnitPrice() const;
    int getReturnedQty() const;

    double getTotal() const;
    int getReturnable() const;
    bool returnItems(int qty);
    void displayReceiptLine() const;
    string toFileString() const;
};

class OrderNode
{
public:
    Order data;
    OrderNode *next;

    OrderNode(const Order &o) : data(o), next(nullptr) {}
};

#endif
