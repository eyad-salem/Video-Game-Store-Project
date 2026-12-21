#include "Admin.hpp"
#include <iostream>

using namespace std;

Admin::Admin() : adminID(""), username(""), password("") {}

Admin::Admin(const string& id, const string& user, const string& pass)
    : adminID(id), username(user), password(pass) {
}

string Admin::getAdminID() const { return adminID; }
string Admin::getUsername() const { return username; }
string Admin::getPassword() const { return password; }

void Admin::setUsername(const string& user) { username = user; }
void Admin::setPassword(const string& pass) { password = pass; }

bool Admin::checkPassword(const string& pass) const {
    return password == pass;
}

string Admin::toFileString() const {
    return adminID + "|" + username + "|" + password;
}

void Admin::addProduct(ProductList& products)
{
    string id = products.generateID(), name, platform, category;
    double price;
    int stock;

    cout << "Enter product name : ";
    getline(cin >> ws, name);
    cout << "Enter price : ";
    cin >> price;
    cout << "Enter stock : ";
    cin >> stock;
    cout << "Enter platform : ";
    getline(cin >> ws, platform);
    cout << "Enter category : ";
    getline(cin >> ws, category);

    if (cin.fail() || price < 0 || stock < 0 || (name + platform + category).find('|') != string::npos)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, product not added." << endl;
        return;
    }

    products.addProduct(Product(id, name, price, stock, platform, category));
    products.saveToFile("products.txt");
    cout << "Product added !! ID : " << id << endl;
}

void Admin::adjustProduct(ProductList& products)
{
    string id;
    cout << "Enter Product ID to adjust : ";
    cin >> id;
    ProductNode* prod = products.findByID(id);
    if (prod == nullptr)
    {
        cout << "Product not found." << endl;
        return;
    }

    int field;
    cout << "\nAdjusting: " << prod->data.getName() << endl;
    cout << "1. Name \n2. Price \n3. Stock \n4. Platform \n5. Category " << endl;
    cout << "Choose what to change: ";
    cin >> field;
    if (cin.fail() || field < 1 || field > 5)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid choice." << endl;
        return;
    }

    string value;
    cout << "New value : ";
    getline(cin >> ws, value);

    try
    {
        if (value.find('|') != string::npos || ((field == 2 || field == 3) && stod(value) < 0))
        {
            cout << "Invalid value." << endl;
            return;
        }
        if (field == 1)
            prod->data.setName(value);
        else if (field == 2)
            prod->data.setPrice(stod(value));
        else if (field == 3)
            prod->data.setStock(stoi(value));
        else if (field == 4)
            prod->data.setPlatform(value);
        else
            prod->data.setCategory(value);
    }
    catch (...)
    {
        cout << "Invalid number." << endl;
        return;
    }

    products.saveToFile("products.txt");
    cout << "Product updated !!" << endl;
}

void Admin::deleteProduct(ProductList& products)
{
    string id;
    cout << "Enter Product ID to delete : ";
    cin >> id;
    if (products.deleteByID(id))
    {
        products.saveToFile("products.txt");
        cout << "Product deleted !!" << endl;
    }
    else
    {
        cout << "Product not found." << endl;
    }
}