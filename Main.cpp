#include <iostream>
#include <string>
#include "Product.hpp"
#include "CustomerList.hpp"
#include "OrderList.hpp"
#include "AdminList.hpp"
using namespace std;
void customerMenu(const string &customerID, const string &customerName, ProductList &products, OrderList &orders);
void adminMenu(const string &adminusername, ProductList &products, CustomerList &customer);
int main()
{
    ProductList products;
    CustomerList customers;
    OrderList orders;
    AdminList admins;

    products.loadFromFile("products.txt");
    customers.loadFromFile("customers.txt");
    orders.loadFromFile("orders.txt");
    admins.loadFromFile("admins.txt");

    int login = -1;
    while (login != 0)
    {
        cout << "--- Video Game Store ---" << endl;
        cout << "1. Customer Login " << endl;
        cout << "2. Admin Login " << endl;
        cout << "0. Exit " << endl;
        cout << "Choose an option " << endl;
        cin >> login;
        if (login != 0 && login != 1 && login != 2)
        {
            cout << "This number isn't from the list... Please select an option from 1,2 or 0" << endl;
        }
        switch (login)
        {
        case 1:
        {
            string cid, pass;
            cout << " Enter Customer ID : ";
            cin >> cid;
            cout << endl;
            cout << "Enter Password :";
            cin >> pass;
            CustomerNode *cust = customers.signIn(cid, pass);
            if (cust != nullptr)
            {
                customerMenu(cust->data.getCustomerID(), cust->data.getName(), products, orders);
            }
            else
            {
                cout << "Invalid ID or Password !! " << endl;
            }
            break;
        }
        case 2:
        {
            string username, pass;
            cout << "Enter Admin username : ";
            cin >> username;
            cout << endl;
            cout << " Enter Password : ";
            cin >> pass;
            AdminNode *adm = admins.signIn(username, pass);
            if (adm != nullptr)
            {
                adminMenu(adm->data.getUsername(), products, customers);
            }
            else
            {
                cout << "Invalid username or password !!" << endl;
            }
        }
        }
    }
    products.saveToFile("products.txt");
    customers.saveToFile("customers.txt");
    orders.saveToFile("orders.txt");
    admins.saveToFile("admins.txt");
}
void customerMenu(const string &customerID, const string &customerName, ProductList &products, OrderList &orders)
{
    cout << "Welcome " << customerName << endl;
    int choice = -1;
    while (choice != 0)
    {
        cout << " --- Customer Menu --- " << endl;
        cout << "1. Show Available Games " << endl;
        cout << "2. Buy a Game " << endl;
        cout << "3. Show my Receipt " << endl;
        cout << "4. Return a Game " << endl;
        cout << "0. Logout " << endl;
        cout << "Pleas choose an option!!" << endl;
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            products.displayAvailable();
            break;
        }
        case 2:
        {
            string productId;
            int quantity;
            cout << "Enter Product ID : ";
            cin >> productId;
            cout << "Enter Quantity : ";
            cin >> quantity;
            ProductNode *prod = products.findByID(productId);
            if (prod != nullptr && prod->data.decreaseStock(quantity))
            {
                string orderID = orders.generateID();
                orders.addOrder(Order(orderID, customerID, productId, quantity, prod->data.getPrice(), 0));
                cout << "Confirmed !! ORDER ID : " << orderID << endl;
            }
            else
            {
                cout << "Order failed (Check ID or Stock )" << endl;
            }

            break;
        }

        case 3:
        {
            orders.displayReceipt(customerID);
            break;
        }
        case 4:
        {
            string orderID;
            int quantity;
            cout << "Enter Order ID : ";
            cin >> orderID;
            cout << "Enter Return Quantity : ";
            cin >> quantity;
            OrderNode *ord = orders.findByID(orderID);
            if (ord != nullptr && ord->data.getCustomerID() == customerID && orders.processReturn(orderID, quantity))
            {
                ProductNode *prod = products.findByID(ord->data.getProductID());
                if (prod != nullptr)
                {
                    prod->data.increaseStock(quantity);
                }
                cout << "Game Returned !!" << endl;
            }
            else
            {
                cout << "Retun process failed!!" << endl;
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Choose an option from the listed ones !! " << endl;
        }
    }
}

void adminMenu(const string &adminusername, ProductList &products, CustomerList &customer)
{
    cout << " Hi there !! Admin : " << adminusername << endl;
    int choice = -1;
    while (choice != 0)
    {
        cout << " --- Admin Menu --- " << endl;
        cout << "1. Show All products " << endl;
        cout << "2. Show Low stock Items " << endl;
        cout << "3. Show all customers " << endl;
        cout << "4. Add a new customer " << endl;
        cout << "choose an option " << endl;
        cin >> choice;

        switch (choice)
        {
        case 1:
            products.displayAll();
            break;
        case 2:
        {
            int limit;
            cout << " Choose to display stocks under Number ? ";
            cin >> limit;
            products.lowStockReport(limit);
            break;
        }
        case 3:
            customer.displayAll();
            break;
        case 4:
        {
            string name, pass;
            cout << " Enter customer name ";
            cin.ignore();
            getline(cin, name);
            cout << endl;
            cout << "Enter password : ";
            cin >> pass;
            string newID = customer.addCustomer(name, pass);
            cout << " Added a new Customer !! Their ID : " << newID << endl;
        }
        default:
            cout << "Invalid choice...Choose an option from the listed ones !!" << endl;
        }
    }
}