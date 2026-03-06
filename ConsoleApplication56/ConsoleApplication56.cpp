#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include "CustomExceptions.h"
#include "sqlite3.h"
class DatabaseManager {
private:
    sqlite3* db;

public:
    DatabaseManager(const std::string& path) {
        if (sqlite3_open(path.c_str(), &db) != SQLITE_OK) {
            throw DatabaseException("Не вдалося відкрити базу даних!");
        }
        sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    }

    void addTransaction(int userId, double amount, int categoryId, std::string date) {
        const char* sql = "INSERT INTO transactions (user_id, amount, category_id, date) VALUES (?, ?, ?, ?);";
        sqlite3_stmt* stmt;

        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
            throw DatabaseException("Помилка підготовки запиту");
        }

        sqlite3_bind_int(stmt, 1, userId);
        sqlite3_bind_double(stmt, 2, amount);
        sqlite3_bind_int(stmt, 3, categoryId);
        sqlite3_bind_text(stmt, 4, date.c_str(), -1, SQLITE_STATIC);

        if (sqlite3_step(stmt) != SQLITE_DONE) {
            sqlite3_finalize(stmt);
            throw DatabaseException("Помилка виконання запиту додавання");
        }

        sqlite3_finalize(stmt);
    }

    ~DatabaseManager() {
        sqlite3_close(db);
    }
};
class Logger {
public:
    static void log(const std::string& message) {
        std::cout << "[LOG]: " << message << std::endl;
    }
};

class IDisplayable {
public:
    virtual void display() const = 0;
    virtual ~IDisplayable() = default;
};

class FinancialEntity : public IDisplayable {
protected:
    int id;
    double amount;
public:
    FinancialEntity(int id, double amt) : id(id), amount(amt) {}
    virtual void process() = 0;
};

class Transaction : public FinancialEntity {
private:
    std::string category;
public:
    Transaction(int id, double amt, std::string cat)
        : FinancialEntity(id, amt), category(cat) {
    }

    void display() const override {
        std::cout << "ID: " << id << " | " << amount << " UAH | " << category << std::endl;
    }

    void process() override {
        Logger::log("Виконується транзакція id " + std::to_string(id));
    }

    bool operator>(const Transaction& other) const {
        return this->amount > other.amount;
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");

    try {
        Logger::log("Система запустилась");

        std::vector<std::unique_ptr<Transaction>> history;
        history.push_back(std::make_unique<Transaction>(1, 2500.0, "Зарплата"));
        history.push_back(std::make_unique<Transaction>(2, -500.0, "Їжа"));

        for (const auto& item : history) {
            item->display();
            item->process();
        }

        double testVal = -10;
        if (testVal < 0) {
            throw ValidationException("Negative amount detected");
        }

    }
    catch (const BudgetException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Std Error: " << e.what() << std::endl;
    }
    std::cin.get();
}