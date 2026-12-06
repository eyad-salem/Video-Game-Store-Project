#pragma once
#ifndef FILEMANAGER_HPP
#define FILEMANAGER_HPP

#include <string>

/*
 * The 4 data files (pipe-delimited, one record per line):
 *   products.txt  : productID|name|price|stock|platform|category
 *   customers.txt : customerID|name|password
 *   orders.txt    : orderID|customerID|productID|quantity|unitPrice|returnedQty
 *   admins.txt    : adminID|username|password
 */
class FileManager {
public:
    static const std::string PRODUCTS_FILE;
    static const std::string CUSTOMERS_FILE;
    static const std::string ORDERS_FILE;
    static const std::string ADMINS_FILE;

    static bool fileExists(const std::string& filename);

    // Creates ONLY the files that are missing, filled with seed data.
    // Returns true if all 4 files exist afterwards.
    static bool createDefaultFiles();

private:
    static bool writeProducts();
    static bool writeCustomers();
    static bool writeOrders();
    static bool writeAdmins();
};

#endif
