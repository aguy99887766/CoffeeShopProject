#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include "sqlite3.h"

using namespace std;

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void enableForeignKeys(sqlite3* db) {
    char* errMsg = nullptr;
    if (sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, &errMsg) != SQLITE_OK) {
        cerr << "Warning: Could not enable foreign keys: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
}

bool AddEmployee(sqlite3* db, string Fname, string Lname, string PhoneNumber, string JobTitle, string HireDate, double HourlyWage) {
    const char* sql = "INSERT INTO Employee (FName, LName, PhoneNumber, JobTitle, HireDate, HourlyWage) "
                      "VALUES (?, ?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, Fname.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, Lname.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, PhoneNumber.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, JobTitle.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, HireDate.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 6, HourlyWage);

    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Insert failed: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return true;
}

bool AddProduct(sqlite3* db, string ProductName, double SellingPrice, int InventoryQuantity) {
    const char* sql = "INSERT INTO Product (ProductName, SellingPrice, InventoryQuantity) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, ProductName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 2, SellingPrice);
    sqlite3_bind_int(stmt, 3, InventoryQuantity);

    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Insert failed: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return true;
}

void addDataMenu(sqlite3* db) {
    int choice = 0;
    while (choice != -1) {
        cout << "\n=== ADD DATA MENU ===\n";
        cout << "1. Add Employee\n";
        cout << "2. Add Product\n";
        cout << "-1. Return to Main Menu\n";
        cout << "Enter number: ";
        if (!(cin >> choice)) {
            clearInputBuffer();
            continue;
        }

        if (choice == 1) {
            string fname, lname, phone, jobTitle, hireDate;
            double hourlyWage;

            clearInputBuffer();
            cout << "First Name: ";
            getline(cin, fname);
            cout << "Last Name: ";
            getline(cin, lname);
            cout << "Phone Number: ";
            getline(cin, phone);
            cout << "Job Title: ";
            getline(cin, jobTitle);
            cout << "Hire Date (YYYY-MM-DD): ";
            getline(cin, hireDate);
            cout << "Hourly Wage: ";
            while (!(cin >> hourlyWage)) {
                cout << "Invalid input. Enter a valid decimal: ";
                clearInputBuffer();
            }

            if (AddEmployee(db, fname, lname, phone, jobTitle, hireDate, hourlyWage)) {
                cout << "Success! Employee added with ID: " << sqlite3_last_insert_rowid(db) << endl;
            }
        } else if (choice == 2) {
            string prodName;
            double sellingPrice;
            int inventoryQty;

            clearInputBuffer();
            cout << "Product Name: ";
            getline(cin, prodName);
            cout << "Selling Price: ";
            while (!(cin >> sellingPrice)) {
                cout << "Invalid input. Enter a valid price: ";
                clearInputBuffer();
            }
            cout << "Initial Inventory Quantity: ";
            while (!(cin >> inventoryQty)) {
                cout << "Invalid input. Enter a whole number: ";
                clearInputBuffer();
            }

            if (AddProduct(db, prodName, sellingPrice, inventoryQty)) {
                cout << "Success! Product added with ID: " << sqlite3_last_insert_rowid(db) << endl;
            }
        } else if (choice != -1) {
            cout << "Invalid option. Try again.\n";
        }
    }
}

bool updateEmployeeWage(sqlite3* db, int empID, double newWage) {
    const char* sql = "UPDATE Employee SET HourlyWage = ? WHERE EmployeeID = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    sqlite3_bind_double(stmt, 1, newWage);
    sqlite3_bind_int(stmt, 2, empID);

    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Error updating employee: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        return false;
    }

    if (sqlite3_changes(db) == 0) {
        cout << "No employee found with ID " << empID << ".\n";
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return true;
}

bool updateProductPriceAndStock(sqlite3* db, int prodID, double newPrice, int newStock) {
    const char* sql = "UPDATE Product SET SellingPrice = ?, InventoryQuantity = ? WHERE ProductID = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    sqlite3_bind_double(stmt, 1, newPrice);
    sqlite3_bind_int(stmt, 2, newStock);
    sqlite3_bind_int(stmt, 3, prodID);

    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Error updating product: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        return false;
    }

    if (sqlite3_changes(db) == 0) {
        cout << "No product found with ID " << prodID << ".\n";
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return true;
}

void updateDataMenu(sqlite3* db) {
    int choice = 0;
    while (choice != -1) {
        cout << "\n=== UPDATE DATA MENU ===\n";
        cout << "1. Update Employee Wage\n";
        cout << "2. Update Product Price & Inventory\n";
        cout << "-1. Return to Main Menu\n";
        cout << "Enter number: ";
        if (!(cin >> choice)) {
            clearInputBuffer();
            continue;
        }

        if (choice == 1) {
            int empID;
            double newWage;
            cout << "\n--- Update Employee Hourly Wage ---\n";
            cout << "Enter EmployeeID to update: ";
            while (!(cin >> empID)) {
                cout << "Invalid ID. Enter a number: ";
                clearInputBuffer();
            }
            cout << "Enter New Hourly Wage: ";
            while (!(cin >> newWage)) {
                cout << "Invalid wage. Enter a decimal number: ";
                clearInputBuffer();
            }
            if (updateEmployeeWage(db, empID, newWage)) {
                cout << "Success! Employee ID " << empID << " updated.\n";
            }
        } else if (choice == 2) {
            int prodID, newStock;
            double newPrice;
            cout << "\n--- Update Product Price & Inventory ---\n";
            cout << "Enter ProductID to update: ";
            while (!(cin >> prodID)) {
                cout << "Invalid ID. Enter a number: ";
                clearInputBuffer();
            }
            cout << "Enter New Selling Price: ";
            while (!(cin >> newPrice)) {
                cout << "Invalid price. Enter a decimal: ";
                clearInputBuffer();
            }
            cout << "Enter New Inventory Quantity: ";
            while (!(cin >> newStock)) {
                cout << "Invalid quantity. Enter an integer: ";
                clearInputBuffer();
            }
            if (updateProductPriceAndStock(db, prodID, newPrice, newStock)) {
                cout << "Success! Product ID " << prodID << " updated.\n";
            }
        } else if (choice != -1) {
            cout << "Invalid option. Try again.\n";
        }
    }
}

bool deleteProduct(sqlite3* db, int prodID) {
    char* errMsg = nullptr;
    if (sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, &errMsg) != SQLITE_OK) {
        cerr << "Failed to start transaction: " << errMsg << endl;
        sqlite3_free(errMsg);
        return false;
    }

    const char* deleteOrderItemsSql = "DELETE FROM OrderItem WHERE ProductID = ?;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, deleteOrderItemsSql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_bind_int(stmt, 1, prodID);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Cannot delete product order items: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_finalize(stmt);

    const char* deleteProductSql = "DELETE FROM Product WHERE ProductID = ?;";
    stmt = nullptr;
    if (sqlite3_prepare_v2(db, deleteProductSql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_bind_int(stmt, 1, prodID);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Cannot delete product: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    if (sqlite3_changes(db) == 0) {
        cout << "No product found with ID " << prodID << ".\n";
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_finalize(stmt);

    if (sqlite3_exec(db, "COMMIT;", nullptr, nullptr, &errMsg) != SQLITE_OK) {
        cerr << "Failed to commit transaction: " << errMsg << endl;
        sqlite3_free(errMsg);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    return true;
}

bool deleteEmployee(sqlite3* db, int empID) {
    char* errMsg = nullptr;
    if (sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, &errMsg) != SQLITE_OK) {
        cerr << "Failed to start transaction: " << errMsg << endl;
        sqlite3_free(errMsg);
        return false;
    }

    const char* deletePaymentsSql =
        "DELETE FROM Payment WHERE OrderID IN (SELECT OrderID FROM CustomerOrder WHERE EmployeeID = ?);";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, deletePaymentsSql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_bind_int(stmt, 1, empID);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Cannot delete employee payments: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_finalize(stmt);

    const char* deleteOrderItemsSql =
        "DELETE FROM OrderItem WHERE OrderID IN (SELECT OrderID FROM CustomerOrder WHERE EmployeeID = ?);";
    stmt = nullptr;
    if (sqlite3_prepare_v2(db, deleteOrderItemsSql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_bind_int(stmt, 1, empID);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Cannot delete employee order items: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_finalize(stmt);

    const char* deleteOrdersSql = "DELETE FROM CustomerOrder WHERE EmployeeID = ?;";
    stmt = nullptr;
    if (sqlite3_prepare_v2(db, deleteOrdersSql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_bind_int(stmt, 1, empID);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Cannot delete employee orders: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_finalize(stmt);

    const char* deleteEmployeeSql = "DELETE FROM Employee WHERE EmployeeID = ?;";
    stmt = nullptr;
    if (sqlite3_prepare_v2(db, deleteEmployeeSql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_bind_int(stmt, 1, empID);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Cannot delete employee: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    if (sqlite3_changes(db) == 0) {
        cout << "No employee found with ID " << empID << ".\n";
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_finalize(stmt);

    if (sqlite3_exec(db, "COMMIT;", nullptr, nullptr, &errMsg) != SQLITE_OK) {
        cerr << "Failed to commit transaction: " << errMsg << endl;
        sqlite3_free(errMsg);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    return true;
}

void deleteDataMenu(sqlite3* db) {
    int choice = 0;
    while (choice != -1) {
        cout << "\n=== DELETE DATA MENU ===\n";
        cout << "1. Delete a Product\n";
        cout << "2. Delete an Employee\n";
        cout << "-1. Return to Main Menu\n";
        cout << "Enter number: ";
        if (!(cin >> choice)) {
            clearInputBuffer();
            continue;
        }

        if (choice == 1) {
            int prodID;
            cout << "\n--- Delete a Product ---\n";
            cout << "Enter ProductID to delete: ";
            while (!(cin >> prodID)) {
                cout << "Invalid ID. Enter a number: ";
                clearInputBuffer();
            }
            if (deleteProduct(db, prodID)) {
                cout << "Success! Product ID " << prodID << " deleted.\n";
            }
        } else if (choice == 2) {
            int empID;
            cout << "\n--- Delete an Employee ---\n";
            cout << "Enter EmployeeID to delete: ";
            while (!(cin >> empID)) {
                cout << "Invalid ID. Enter a number: ";
                clearInputBuffer();
            }
            if (deleteEmployee(db, empID)) {
                cout << "Success! Employee ID " << empID << " deleted.\n";
            }
        } else if (choice != -1) {
            cout << "Invalid option. Try again.\n";
        }
    }
}

struct CartItem {
    int productID;
    int quantity;
    double unitPrice;
};


void processTransactionMenu(sqlite3* db) {
    int empID;
    string orderDate, orderTime, paymentMethod;
    vector<CartItem> cart;

    cout << "\n=== PROCESS SALE TRANSACTION ===\n";
    cout << "Enter EmployeeID handling the order: ";
    while (!(cin >> empID)) {
        cout << "Invalid ID. Enter a number: ";
        clearInputBuffer();
    }

    clearInputBuffer();
    cout << "Enter Order Date (YYYY-MM-DD): ";
    getline(cin, orderDate);
    cout << "Enter Order Date & Time (YYYY-MM-DD HH:MM:SS): ";
    getline(cin, orderTime);

    char addMore = 'y';
    double orderTotal = 0.0;

    while (addMore == 'y' || addMore == 'Y') {
        int prodID, qty;
        cout << "Enter ProductID: ";
        while (!(cin >> prodID)) {
            cout << "Invalid ID: ";
            clearInputBuffer();
        }
        cout << "Enter Quantity: ";
        while (!(cin >> qty) || qty <= 0) {
            cout << "Enter a positive quantity: ";
            clearInputBuffer();
        }

        const char* checkSql = "SELECT SellingPrice, InventoryQuantity FROM Product WHERE ProductID = ?;";
        sqlite3_stmt* checkStmt;
        if (sqlite3_prepare_v2(db, checkSql, -1, &checkStmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_int(checkStmt, 1, prodID);
            if (sqlite3_step(checkStmt) == SQLITE_ROW) {
                double price = sqlite3_column_double(checkStmt, 0);
                int stock = sqlite3_column_int(checkStmt, 1);

                if (stock >= qty) {
                    cart.push_back({prodID, qty, price});
                    orderTotal += (price * qty);
                    cout << "Added to order ($" << fixed << setprecision(2) << price << " each).\n";
                } else {
                    cout << "Insufficient stock! Only " << stock << " available.\n";
                }
            } else {
                cout << "ProductID " << prodID << " not found.\n";
            }
        }
        sqlite3_finalize(checkStmt);

        cout << "Add another item to this order? (y/n): ";
        cin >> addMore;
    }

    if (cart.empty()) {
        cout << "Order cancelled (no items added).\n";
        return;
    }

    clearInputBuffer();
    cout << "Order Total: $" << fixed << setprecision(2) << orderTotal << endl;
    cout << "Enter Payment Method (e.g., Credit Card, Cash, Mobile Pay): ";
    getline(cin, paymentMethod);

    char* errMsg = nullptr;
    if (sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, &errMsg) != SQLITE_OK) {
        cerr << "Failed to start transaction: " << errMsg << endl;
        sqlite3_free(errMsg);
        return;
    }

    bool success = true;
    int newOrderID = -1;

    const char* orderSql = "INSERT INTO CustomerOrder (OrderDate, OrderTime, TotalAmount, EmployeeID) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* orderStmt;
    if (sqlite3_prepare_v2(db, orderSql, -1, &orderStmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(orderStmt, 1, orderDate.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(orderStmt, 2, orderTime.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(orderStmt, 3, orderTotal);
        sqlite3_bind_int(orderStmt, 4, empID);

        if (sqlite3_step(orderStmt) == SQLITE_DONE) {
            newOrderID = static_cast<int>(sqlite3_last_insert_rowid(db));
        } else {
            cerr << "Failed to create CustomerOrder: " << sqlite3_errmsg(db) << endl;
            success = false;
        }
    }
    sqlite3_finalize(orderStmt);

    if (success) {
        const char* itemSql = "INSERT INTO OrderItem (OrderID, ProductID, Quantity, UnitPrice) VALUES (?, ?, ?, ?);";
        const char* invSql = "UPDATE Product SET InventoryQuantity = InventoryQuantity - ? WHERE ProductID = ?;";

        for (const auto& item : cart) {
            sqlite3_stmt* itemStmt;
            if (sqlite3_prepare_v2(db, itemSql, -1, &itemStmt, nullptr) == SQLITE_OK) {
                sqlite3_bind_int(itemStmt, 1, newOrderID);
                sqlite3_bind_int(itemStmt, 2, item.productID);
                sqlite3_bind_int(itemStmt, 3, item.quantity);
                sqlite3_bind_double(itemStmt, 4, item.unitPrice);

                if (sqlite3_step(itemStmt) != SQLITE_DONE) {
                    cerr << "Failed to insert OrderItem: " << sqlite3_errmsg(db) << endl;
                    success = false;
                }
            }
            sqlite3_finalize(itemStmt);

            sqlite3_stmt* invStmt;
            if (success && sqlite3_prepare_v2(db, invSql, -1, &invStmt, nullptr) == SQLITE_OK) {
                sqlite3_bind_int(invStmt, 1, item.quantity);
                sqlite3_bind_int(invStmt, 2, item.productID);

                if (sqlite3_step(invStmt) != SQLITE_DONE) {
                    cerr << "Failed to update inventory: " << sqlite3_errmsg(db) << endl;
                    success = false;
                }
            }
            sqlite3_finalize(invStmt);

            if (!success) break;
        }
    }

    if (success) {
        const char* paySql = "INSERT INTO Payment (OrderID, PaymentDate, PaymentAmount, PaymentMethod) VALUES (?, ?, ?, ?);";
        sqlite3_stmt* payStmt;
        if (sqlite3_prepare_v2(db, paySql, -1, &payStmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_int(payStmt, 1, newOrderID);
            sqlite3_bind_text(payStmt, 2, orderTime.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_double(payStmt, 3, orderTotal);
            sqlite3_bind_text(payStmt, 4, paymentMethod.c_str(), -1, SQLITE_TRANSIENT);

            if (sqlite3_step(payStmt) != SQLITE_DONE) {
                cerr << "Failed to record Payment: " << sqlite3_errmsg(db) << endl;
                success = false;
            }
        }
        sqlite3_finalize(payStmt);
    }

    if (success) {
        sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);
        cout << "Transaction COMMITTED! Order #" << newOrderID << " completed successfully.\n";
    } else {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        cout << "Transaction ROLLED BACK due to errors. No database changes were saved.\n";
    }
}


void reportOrderReceipts(sqlite3* db) {
    cout << "\n=== REPORT: ORDER & PAYMENT SUMMARY ===\n";
    const char* sql = 
        "SELECT co.OrderID, co.OrderDate, e.FName || ' ' || e.LName AS Cashier, "
        "co.TotalAmount, p.PaymentMethod "
        "FROM CustomerOrder co "
        "JOIN Employee e ON co.EmployeeID = e.EmployeeID "
        "LEFT JOIN Payment p ON co.OrderID = p.OrderID "
        "ORDER BY co.OrderID;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        cout << left << setw(10) << "OrderID" 
             << setw(14) << "Date" 
             << setw(22) << "Employee" 
             << setw(12) << "Total" 
             << setw(18) << "Payment Method" << endl;
        cout << string(76, '-') << endl;

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int orderId = sqlite3_column_int(stmt, 0);
            const unsigned char* date = sqlite3_column_text(stmt, 1);
            const unsigned char* empName = sqlite3_column_text(stmt, 2);
            double total = sqlite3_column_double(stmt, 3);
            const unsigned char* method = sqlite3_column_text(stmt, 4);

            cout << left << setw(10) << orderId
                 << setw(14) << (date ? reinterpret_cast<const char*>(date) : "N/A")
                 << setw(22) << (empName ? reinterpret_cast<const char*>(empName) : "N/A")
                 << "$" << setw(11) << fixed << setprecision(2) << total
                 << setw(18) << (method ? reinterpret_cast<const char*>(method) : "Unpaid") << endl;
        }
    } else {
        cerr << "Report query failed: " << sqlite3_errmsg(db) << endl;
    }
    sqlite3_finalize(stmt);
}

void reportItemizedOrderDetails(sqlite3* db) {
    cout << "\n=== REPORT: ITEMIZED ORDER DETAILS ===\n";
    const char* sql =
        "SELECT co.OrderID, co.OrderDate, pr.ProductName, oi.Quantity, oi.UnitPrice, "
        "(oi.Quantity * oi.UnitPrice) AS LineTotal "
        "FROM OrderItem oi "
        "JOIN Product pr ON oi.ProductID = pr.ProductID "
        "JOIN CustomerOrder co ON oi.OrderID = co.OrderID "
        "ORDER BY co.OrderID, pr.ProductName;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        cout << left << setw(10) << "OrderID"
             << setw(14) << "Date"
             << setw(25) << "Product"
             << setw(8) << "Qty"
             << setw(12) << "Unit Price"
             << setw(12) << "Line Total" << endl;
        cout << string(81, '-') << endl;

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int orderId = sqlite3_column_int(stmt, 0);
            const unsigned char* date = sqlite3_column_text(stmt, 1);
            const unsigned char* prodName = sqlite3_column_text(stmt, 2);
            int qty = sqlite3_column_int(stmt, 3);
            double unitPrice = sqlite3_column_double(stmt, 4);
            double lineTotal = sqlite3_column_double(stmt, 5);

            cout << left << setw(10) << orderId
                 << setw(14) << (date ? reinterpret_cast<const char*>(date) : "N/A")
                 << setw(25) << (prodName ? reinterpret_cast<const char*>(prodName) : "N/A")
                 << setw(8) << qty
                 << "$" << setw(11) << fixed << setprecision(2) << unitPrice
                 << "$" << setw(11) << fixed << setprecision(2) << lineTotal << endl;
        }
    } else {
        cerr << "Report query failed: " << sqlite3_errmsg(db) << endl;
    }
    sqlite3_finalize(stmt);
}

void quitDatabase(sqlite3* db) {
    cout << "Closing database and exiting...\n";
    sqlite3_close(db);
}



void Menu(sqlite3* db) {
    int number = 0;
    while (number != -1) {
        cout << "\n============================================\n";
        cout << "   DAILY GRIND COFFEE - DATABASE MANAGER    \n";
        cout << "============================================\n";
        cout << "1. Add Data Menu\n";
        cout << "2. Update Data Menu\n";
        cout << "3. Delete Data Menu\n";
        cout << "4. Process Transaction Menu\n";
        cout << "5. Report: Order & Payment Summary (JOIN)\n";
        cout << "6. Report: Itemized Order Details (JOIN)\n";
        cout << "-1. Quit Database\n";
        cout << "Enter number: ";

        if (!(cin >> number)) {
            clearInputBuffer();
            cout << "Invalid input. Please enter a valid menu number.\n";
            continue;
        }

        switch (number) {
            case 1: addDataMenu(db); break;
            case 2: updateDataMenu(db); break;
            case 3: deleteDataMenu(db); break;
            case 4: processTransactionMenu(db); break;
            case 5: reportOrderReceipts(db); break;
            case 6: reportItemizedOrderDetails(db); break;
            case -1: quitDatabase(db); break;
            default: cout << "Invalid choice. Try again.\n";
        }
    }
}

int main() {
    sqlite3* db;
    const char* dbFilename = "coffeeshop.db";

    if (sqlite3_open(dbFilename, &db) != SQLITE_OK) {
        cerr << "Error opening database: " << sqlite3_errmsg(db) << endl;
        return 1;
    }

    enableForeignKeys(db);
    Menu(db);

    return 0;
}

