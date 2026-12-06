#include "FileManager.hpp"
#include <fstream>

const std::string FileManager::PRODUCTS_FILE = "products.txt";
const std::string FileManager::CUSTOMERS_FILE = "customers.txt";
const std::string FileManager::ORDERS_FILE = "orders.txt";
const std::string FileManager::ADMINS_FILE = "admins.txt";

bool FileManager::fileExists(const std::string& filename) {
    std::ifstream f(filename.c_str());
    return f.good();
}

bool FileManager::writeProducts() {
    std::ofstream out(PRODUCTS_FILE.c_str());
    if (!out.is_open()) return false;
    // productID|name|price|stock|platform|category
    out << "P5001|The Witcher 3|29.99|15|PC|RPG\n"
        << "P5002|God of War Ragnarok|59.99|10|PS5|Action\n"
        << "P5003|Halo Infinite|49.99|8|Xbox|Action\n"
        << "P5004|Zelda Tears of the Kingdom|69.99|12|Switch|Adventure\n"
        << "P5005|FIFA 24|59.99|20|Multi-Platform|Sports\n"
        << "P5006|Elden Ring|59.99|9|Multi-Platform|RPG\n"
        << "P5007|Spider-Man 2|69.99|7|PS5|Action\n"
        << "P5008|Forza Horizon 5|39.99|11|Xbox|Sports\n"
        << "P5009|Mario Kart 8 Deluxe|49.99|14|Switch|Sports\n"
        << "P5010|DualSense Controller|69.99|25|PS5|Accessory\n"
        << "P5011|Xbox Wireless Controller|59.99|3|Xbox|Accessory\n"
        << "P5012|Gaming Headset|39.99|2|Multi-Platform|Accessory\n";
    out.close();
    return true;
}

bool FileManager::writeCustomers() {
    std::ofstream out(CUSTOMERS_FILE.c_str());
    if (!out.is_open()) return false;
    // customerID|name|password
    out << "C5001|Ahmed Hassan|pass123\n"
        << "C5002|Sara Ali|pass456\n"
        << "C5003|Omar Khaled|pass789\n";
    out.close();
    return true;
}

bool FileManager::writeOrders() {
    std::ofstream out(ORDERS_FILE.c_str());
    if (!out.is_open()) return false;
    // starts empty; format: orderID|customerID|productID|quantity|unitPrice|returnedQty
    out.close();
    return true;
}

bool FileManager::writeAdmins() {
    std::ofstream out(ADMINS_FILE.c_str());
    if (!out.is_open()) return false;
    // adminID|username|password
    out << "A5001|admin|admin123\n";
    out.close();
    return true;
}

bool FileManager::createDefaultFiles() {
    bool ok = true;
    if (!fileExists(PRODUCTS_FILE))  ok = writeProducts() && ok;
    if (!fileExists(CUSTOMERS_FILE)) ok = writeCustomers() && ok;
    if (!fileExists(ORDERS_FILE))    ok = writeOrders() && ok;
    if (!fileExists(ADMINS_FILE))    ok = writeAdmins() && ok;
    return ok;
}