#include "OrderList.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;
OrderList::OrderList() // a constructor to set head to null and initialize size when we create an object
{
    head = nullptr;
    size = 0;
}

OrderList::~OrderList()
{ // we delete everything when we're done to free the memory
    OrderNode *curr = head;
    while (curr != nullptr)
    {
        OrderNode *nextnode = curr->next;
        delete curr;
        curr = nextnode;
    }
    head = nullptr;
    size = 0;
}
string OrderList::generateID()
{
    string newID = "O" + to_string(5000 + size);
    // check if this id is already taken
    while (findByID(newID) != nullptr)
    {
        int num = stoi(newID.substr(1)) + 1; // stoi convertts string to integer then substr(1) cuts off the first part from the id which is the p and adds 1 to the integer part
        newID = "O" + to_string(num);
    }
    return newID;
}
// Since it's orders therefore it's like a queue first order is served first so FIFO .. inserting from the end and delete from the beginning
void OrderList::addOrder(const Order &o)
{
    OrderNode *neworder = new OrderNode(o);

    if (head == nullptr)
    {
        head = neworder;
        neworder->next = nullptr;
    }
    else
    {
        OrderNode *temp = head;
        while (temp->next != nullptr)
        {
            temp = temp->next;
        }
        temp->next = neworder;
        neworder->next = nullptr;
    }
    size++; // increments the order size by 1
}
OrderNode *OrderList::findByID(const string &orderID) const
{
    OrderNode *temp = head;
    while (temp != nullptr)
    {
        if (temp->data.getOrderID() == orderID)
        {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

void OrderList::displayReceipt(const string &customerID) const
{
    double Totalprice = 0.0;
    bool found = false; // to check if this customer had orders
    OrderNode *temp = head;
    while (temp != nullptr)
    {
        if (temp->data.getCustomerID() == customerID)
        {
            if (!found)
            {
                cout << "Order     Product   Qty   Price     Returned  Total" << endl;
                cout << "--------------------------------------------------------" << endl;
            }
            found = true;
            temp->data.displayReceiptLine();
            Totalprice += temp->data.getTotal();
        }
        temp = temp->next;
    }
    if (found)
    {
        cout << "Total Receipt amount : " << Totalprice << endl;
    }
    else
    {
        cout << "This customer has no Orders!!" << endl;
    }
}
int OrderList::countOrders(const string &customerID) const
{
    int count = 0;
    OrderNode *temp = head;
    while (temp != nullptr)
    {
        if (temp->data.getCustomerID() == customerID)
        {
            count++;
        }
        temp = temp->next;
    }
    return count;
}
bool OrderList::processReturn(const string &orderID, int qty)
{
    OrderNode *target = findByID(orderID);
    if (target == nullptr)
    {
        return false;
    }
    else if (qty <= 0 || qty > target->data.getReturnable())
    {
        return false;
    }
    else
    {
        return target->data.returnItems(qty);
    }
}
void OrderList::loadFromFile(const string &filename)
{
    fstream x;
    x.open(filename, ios::in);
    if (x.is_open())
    {
        string l;
        while (getline(x, l))
        {
            if (l.empty())
            {
                continue;
            }
            stringstream s(l);
            string orderID, customerID, productID, quantity, unitPrice, returnedQty;
            if (getline(s, orderID, '|') && getline(s, customerID, '|') && getline(s, productID, '|') && getline(s, quantity, '|') && getline(s, unitPrice, '|') && getline(s, returnedQty))
            {
                try
                {
                    Order load(orderID, customerID, productID, stoi(quantity), stod(unitPrice), stoi(returnedQty));
                    addOrder(load);
                }
                catch (const exception &)
                {
                    cout << "Skipped invalid line in file orders.txt " << l << endl;
                }
            }
        }
    }
    else
    {
        cout << "File is currently closed. Can't access it." << endl;
    }
    x.close();
}
void OrderList::saveToFile(const string &filename) const
{
    fstream x;
    x.open(filename, ios::out);
    if (x.is_open())
    {
        OrderNode *temp = head;
        while (temp != nullptr)
        {
            x << temp->data.toFileString() << endl;
            temp = temp->next;
        }
    }
    else
    {
        cout << "File is currently closed. Can't access it." << endl;
    }
    x.close();
}