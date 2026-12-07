#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <string>

using namespace std;

class Product {
private:
    string productID;
    string name;
    double price;
    int stock;
    string platform;
    string category;

    static string toLower(const string& str);

public:
    Product();
    Product(const string& id, const string& name, double price,
        int stock, const string& platform, const string& category);

    // Getters
    string getProductID() const;
    string getName() const;
    double getPrice() const;
    int getStock() const;
    string getPlatform() const;
    string getCategory() const;

    // Setters
    void setProductID(const string& id);
    void setName(const string& name);
    void setPrice(double price);
    void setStock(int stock);
    void setPlatform(const string& platform);
    void setCategory(const string& category);

    // Stock & Validation Helpers
    bool isAvailable() const;
    bool decreaseStock(int qty);
    void increaseStock(int qty);

    // Group 50 Mandatory Feature Helpers
    bool matchesPlatform(const string& p) const;
    bool matchesCategory(const string& c) const;

    // Display & Persistence
    void display() const;
    string toFileString() const;
};

class ProductNode {
public:
    Product data;
    ProductNode* next;

    ProductNode(const Product& d);
};

class ProductList {
private:
    ProductNode* head;
    int size;

    void clear();
    void printTableHeader() const;

public:
    ProductList();
    ~ProductList();

    int getSize() const;

    // Core Linked List Operations
    void addProduct(const Product& p);
    string generateID() const;
    ProductNode* findByID(const string& id) const;
    bool deleteByID(const string& id);

    // Display & Reports
    void displayAvailable() const;
    void displayAll() const;
    void lowStockReport(int limit) const;

    // Group 50 Mandatory Search Features
    void searchByPlatform(const string& p) const;
    void searchByCategory(const string& c) const;

    // File Persistence
    void loadFromFile(const string& filename = "data/products.txt");
    void saveToFile(const string& filename = "data/products.txt") const;
};

#endif