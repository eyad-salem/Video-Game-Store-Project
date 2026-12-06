#include "Product.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

// ==========================================
// Product Implementation
// ========================================== 

Product::Product()
    : productID(""), name(""), price(0.0), stock(0), platform(""), category("") {}

Product::Product(const string& id, const string& name, double price,
    int stock, const string& platform, const string& category)
    : productID(id), name(name), price(price), stock(stock),
    platform(platform), category(category) {}

string Product::toLower(const string& str) {
    string result = str;
    for (size_t i = 0; i < result.length(); ++i) {
        result[i] = static_cast<char>(tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

// Getters
string Product::getProductID() const { return productID; }
string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getStock() const { return stock; }
string Product::getPlatform() const { return platform; }
string Product::getCategory() const { return category; }

// Setters
void Product::setProductID(const string& id) { productID = id; }
void Product::setName(const string& name) { this->name = name; }
void Product::setPrice(double price) { if (price >= 0.0) this->price = price; }
void Product::setStock(int stock) { if (stock >= 0) this->stock = stock; }
void Product::setPlatform(const string& platform) { this->platform = platform; }
void Product::setCategory(const string& category) { this->category = category; }

// Stock Helpers
bool Product::isAvailable() const {
    return stock > 0;
}

bool Product::decreaseStock(int qty) {
    if (qty <= 0 || qty > stock) {
        return false;
    }
    stock -= qty;
    return true;
}

void Product::increaseStock(int qty) {
    if (qty > 0) {
        stock += qty;
    }
}

// Group 50 Feature Matching (Case-Insensitive)
bool Product::matchesPlatform(const string& p) const {
    return toLower(platform) == toLower(p);
}

bool Product::matchesCategory(const string& c) const {
    return toLower(category) == toLower(c);
}

// Console Output
void Product::display() const {
    cout << left
        << setw(8) << productID
        << setw(22) << name
        << setw(10) << fixed << setprecision(2) << price
        << setw(8) << stock
        << setw(16) << platform
        << setw(15) << category << "\n";
}

// Pipe-Delimited Serialization: productID|name|price|stock|platform|category
string Product::toFileString() const {
    ostringstream oss;
    oss << productID << "|"
        << name << "|"
        << fixed << setprecision(2) << price << "|"
        << stock << "|"
        << platform << "|"
        << category;
    return oss.str();
}

// ==========================================
// ProductNode Implementation
// ==========================================

ProductNode::ProductNode(const Product& d) : data(d), next(nullptr) {}

// ==========================================
// ProductList Implementation
// ==========================================

ProductList::ProductList() : head(nullptr), size(0) {}

ProductList::~ProductList() {
    clear();
}

void ProductList::clear() {
    ProductNode* current = head;
    while (current != nullptr) {
        ProductNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    size = 0;
}

int ProductList::getSize() const {
    return size;
}

void ProductList::printTableHeader() const {
    cout << left
        << setw(8) << "ID"
        << setw(22) << "Name"
        << setw(10) << "Price"
        << setw(8) << "Stock"
        << setw(16) << "Platform"
        << setw(15) << "Category" << "\n";
    cout << string(79, '-') << "\n";
}

void ProductList::addProduct(const Product& p) {
    ProductNode* newNode = new ProductNode(p);
    if (head == nullptr) {
        head = newNode;
    }
    else {
        ProductNode* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
    size++;
}

string ProductList::generateID() const {
    int maxNum = 5000;
    ProductNode* current = head;
    while (current != nullptr) {
        string id = current->data.getProductID();
        if (id.length() > 1 && (id[0] == 'P' || id[0] == 'p')) {
            try {
                int num = stoi(id.substr(1));
                if (num > maxNum) {
                    maxNum = num;
                }
            }
            catch (...) {
                // Ignore non-numeric suffixes
            }
        }
        current = current->next;
    }
    return "P" + to_string(maxNum + 1);
}

ProductNode* ProductList::findByID(const string& id) const {
    ProductNode* current = head;
    while (current != nullptr) {
        if (current->data.getProductID() == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool ProductList::deleteByID(const string& id) {
    if (head == nullptr) return false;

    if (head->data.getProductID() == id) {
        ProductNode* temp = head;
        head = head->next;
        delete temp;
        size--;
        return true;
    }

    ProductNode* current = head;
    while (current->next != nullptr) {
        if (current->next->data.getProductID() == id) {
            ProductNode* temp = current->next;
            current->next = temp->next;
            delete temp;
            size--;
            return true;
        }
        current = current->next;
    }
    return false;
}

void ProductList::displayAvailable() const {
    bool found = false;
    ProductNode* current = head;
    while (current != nullptr) {
        if (current->data.isAvailable()) {
            if (!found) {
                printTableHeader();
                found = true;
            }
            current->data.display();
        }
        current = current->next;
    }
    if (!found) {
        cout << "No available products in stock.\n";
    }
}

void ProductList::displayAll() const {
    if (head == nullptr) {
        cout << "Product catalog is empty.\n";
        return;
    }
    printTableHeader();
    ProductNode* current = head;
    while (current != nullptr) {
        current->data.display();
        current = current->next;
    }
}

void ProductList::lowStockReport(int limit) const {
    bool found = false;
    ProductNode* current = head;
    while (current != nullptr) {
        if (current->data.getStock() < limit) {
            if (!found) {
                cout << "\n--- Low Stock Report (Stock < " << limit << ") ---\n";
                printTableHeader();
                found = true;
            }
            current->data.display();
        }
        current = current->next;
    }
    if (!found) {
        cout << "No products found with stock below " << limit << ".\n";
    }
}

void ProductList::searchByPlatform(const string& p) const {
    bool found = false;
    ProductNode* current = head;
    while (current != nullptr) {
        if (current->data.matchesPlatform(p)) {
            if (!found) {
                cout << "\n--- Products for Platform: " << p << " ---\n";
                printTableHeader();
                found = true;
            }
            current->data.display();
        }
        current = current->next;
    }
    if (!found) {
        cout << "No products found for platform \"" << p << "\".\n";
    }
}

void ProductList::searchByCategory(const string& c) const {
    bool found = false;
    ProductNode* current = head;
    while (current != nullptr) {
        if (current->data.matchesCategory(c)) {
            if (!found) {
                cout << "\n--- Products in Category: " << c << " ---\n";
                printTableHeader();
                found = true;
            }
            current->data.display();
        }
        current = current->next;
    }
    if (!found) {
        cout << "No products found in category \"" << c << "\".\n";
    }
}

void ProductList::loadFromFile(const string& filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        return;
    }

    clear();
    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, name, priceStr, stockStr, platform, category;

        if (getline(ss, id, '|') &&
            getline(ss, name, '|') &&
            getline(ss, priceStr, '|') &&
            getline(ss, stockStr, '|') &&
            getline(ss, platform, '|') &&
            getline(ss, category)) {
            try {
                double price = stod(priceStr);
                int stock = stoi(stockStr);
                addProduct(Product(id, name, price, stock, platform, category));
            }
            catch (...) {
                // Skip malformed lines
            }
        }
    }
    inFile.close();
}

void ProductList::saveToFile(const string& filename) const {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cerr << "Error: Could not open " << filename << " for writing.\n";
        return;
    }

    ProductNode* current = head;
    while (current != nullptr) {
        outFile << current->data.toFileString() << "\n";
        current = current->next;
    }
    outFile.close();
}