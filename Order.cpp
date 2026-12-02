#include "Order.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

Order::Order() {
    orderID = "";
    customerID = "";
    productID = "";
    quantity = 0;
    unitPrice = 0.0;
    returnedQty = 0;
}

Order::Order(string orderID, string customerID, string productID,
    int quantity, double unitPrice, int returnedQty) {
    this->orderID = orderID;
    this->customerID = customerID;
    this->productID = productID;
    this->quantity = quantity;
    this->unitPrice = unitPrice;
    this->returnedQty = returnedQty;
}

string Order::getOrderID() const    { return orderID; }
string Order::getCustomerID() const { return customerID; }
string Order::getProductID() const  { return productID; }
int    Order::getQuantity() const   { return quantity; }
double Order::getUnitPrice() const  { return unitPrice; }
int    Order::getReturnedQty() const { return returnedQty; }

double Order::getTotal() const {
    return (quantity - returnedQty) * unitPrice;
}
int Order::getReturnable() const {
    return quantity - returnedQty;
}

bool Order::returnItems(int qty) {
    if (qty <= 0 || qty > getReturnable()) {
        return false;   
    }
    returnedQty += qty;
    return true;
}

void Order::displayReceiptLine() const {
    cout << left
         << setw(10) << orderID
         << setw(10) << productID
         << setw(6)  << quantity
         << setw(10) << fixed << setprecision(2) << unitPrice
         << setw(10) << returnedQty
         << setw(10) << getTotal()
         << endl;
}

string Order::toFileString() const {
    ostringstream out;
    out << orderID << "|" << customerID << "|" << productID << "|"
        << quantity << "|" << fixed << setprecision(2) << unitPrice << "|"
        << returnedQty;
    return out.str();
}
