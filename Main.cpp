#include <iostream>
#include <string>
#include "Product.hpp"
#include "CustomerList.hpp"
#include "OrderList.hpp"
#include "AdminList.hpp"
using namespace std;
void customerMenu(const string &customerID, const string &customerName, ProductList &products, OrderList &orders);
void adminMenu(const string &adminusername, ProductList &products, CustomerList &customer, OrderList &orders);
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
        cout << "\n===== Video Game Store =====" << endl;
        cout << "1. Customer Login " << endl;
        cout << "2. Admin Login " << endl;
        cout << "3. Register as a new Customer " << endl;
        cout << "0. Exit " << endl;
        cout << "Choose an option: ";
        cin >> login;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            login = -1;
        }
        if (login != 0 && login != 1 && login != 2 && login != 3)
        {
            cout << "This number isn't from the list... Please select 1, 2, 3 or 0" << endl;
        }
        switch (login)
        {
        case 1:
        {
            string cid, pass;
            cout << "Enter Customer ID : ";
            cin >> cid;
            cout << "Enter Password : ";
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
            cout << "Enter Password : ";
            cin >> pass;
            AdminNode *adm = admins.signIn(username, pass);
            if (adm != nullptr)
            {
                adminMenu(adm->data.getUsername(), products, customers, orders);
            }
            else
            {
                cout << "Invalid username or password !!" << endl;
            }
            break;
        }
        case 3:
        {
            string name, pass;
            cout << "Enter your name : ";
            cin.ignore();
            getline(cin, name);
            cout << "Choose a password : ";
            cin >> pass;
            string newID = customers.addCustomer(name, pass);
            cout << "Account created !! Your Customer ID is : " << newID << endl;
            cout << "Use this ID to log in." << endl;
            break;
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
    cout << "\nWelcome, " << customerName << "!" << endl;
    int choice = -1;
    while (choice != 0)
    {
        cout << "\n----- Customer Menu -----" << endl;
        cout << "1. Show Available Games " << endl;
        cout << "2. Buy a Game " << endl;
        cout << "3. Show my Receipt " << endl;
        cout << "4. Return a Game " << endl;
        cout << "5. Search by Platform " << endl;
        cout << "6. Search by Category " << endl;
        cout << "0. Logout " << endl;
        cout << "Choose an option: ";
        cin >> choice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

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
            if (prod == nullptr)
            {
                cout << "Order failed: Product not found." << endl;
            }
            else if (quantity <= 0)
            {
                cout << "Order failed: Quantity must be at least 1." << endl;
            }
            else if (quantity > prod->data.getStock())
            {
                cout << "Order failed: Not enough stock. Only " << prod->data.getStock() << " left." << endl;
            }
            else
            {
                prod->data.decreaseStock(quantity);
                string orderID = orders.generateID();
                orders.addOrder(Order(orderID, customerID, productId, quantity, prod->data.getPrice(), 0));
                cout << "Confirmed !! ORDER ID : " << orderID << endl;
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
                cout << "Game Returned !!" << endl;
                if (prod != nullptr)
                {
                    prod->data.increaseStock(quantity);
                    cout << "Updated stock for " << prod->data.getName() << " : " << prod->data.getStock() << endl;
                }
            }
            else
            {
                cout << "Return failed (Check Order ID or Quantity)" << endl;
            }
            break;
        }
        case 5:
        {
            string platform;
            cout << "Enter Platform (PC, PS5, Xbox, Switch, Multi-Platform) : ";
            cin >> platform;
            products.searchByPlatform(platform);
            break;
        }
        case 6:
        {
            string category;
            cout << "Enter Category (Action, Adventure, Sports, Puzzle, Racing, Strategy, Simulation, Family, Accessory) : ";
            cin >> category;
            products.searchByCategory(category);
            break;
        }
        case 0:
            break;
        default:
            cout << "Choose an option from the listed ones !! " << endl;
        }
    }
}

void adminMenu(const string &adminusername, ProductList &products, CustomerList &customer, OrderList &orders)
{
    cout << "\nWelcome, Admin " << adminusername << "!" << endl;
    int choice = -1;
    while (choice != 0)
    {
        cout << "\n----- Admin Menu -----" << endl;
        cout << "1. Show All products " << endl;
        cout << "2. Show Low stock Items " << endl;
        cout << "3. Show all customers " << endl;
        cout << "4. Add a new customer " << endl;
        cout << "5. Add a new product " << endl;
        cout << "6. Adjust a product " << endl;
        cout << "7. Delete a product " << endl;
        cout << "8. Customer order count " << endl;
        cout << "0. Logout " << endl;
        cout << "Choose an option: ";
        cin >> choice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

        switch (choice)
        {
        case 1:
            products.displayAll();
            break;
        case 2:
        {
            int limit;
            cout << "Show items with stock below : ";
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
            cout << "Enter customer name : ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter password : ";
            cin >> pass;
            string newID = customer.addCustomer(name, pass);
            cout << "Added a new Customer !! Their ID : " << newID << endl;
            break;
        }
        case 5:
            Admin::addProduct(products);
            break;
        case 6:
            Admin::adjustProduct(products);
            break;
        case 7:
            Admin::deleteProduct(products);
            break;
        case 8:
        {
            string cid;
            cout << "Enter Customer ID : ";
            cin >> cid;
            if (customer.findByID(cid) == nullptr)
            {
                cout << "Customer not found." << endl;
            }
            else
            {
                cout << "Customer " << cid << " has " << orders.countOrders(cid) << " order(s)." << endl;
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Invalid choice...Choose an option from the listed ones !!" << endl;
        }
    }
}