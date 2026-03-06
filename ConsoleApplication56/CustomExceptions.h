#pragma once
#include <exception>
#include <string>

class BudgetException : public std::exception {
protected:
    std::string message;
public:
    BudgetException(const std::string& msg) : message("Budget Error: " + msg) {}
    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

class DatabaseException : public BudgetException {
public:
    DatabaseException(const std::string& msg) : BudgetException("Database - " + msg) {}
};

class ValidationException : public BudgetException {
public:
    ValidationException(const std::string& msg) : BudgetException("Validation - " + msg) {}
};

class InsufficientFundsException : public BudgetException {
public:
    InsufficientFundsException() : BudgetException("Insufficient funds on balance!") {}
};
