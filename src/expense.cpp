#include "expense.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <regex>
#include <sstream>

namespace ExpenseTracker {

// Expense member functions 
bool Expense::isValid() const {
    return id > 0
        && amount > 0.0
        && isValidCategory(category)
        && isValidDate(date)
        && !description.empty();
}

std::string Expense::toString() const {
    std::ostringstream oss;
    oss << "[" << id << "] "
        << date << " | "
        << std::left << std::setw(14) << category << " | "
        << std::right << std::setw(10) << formatAmount(amount) << " | "
        << description;
    return oss.str();
}

std::string Expense::yearMonth() const {
    // Date format is YYYY-MM-DD; first 7 characters give YYYY-MM.
    if (date.size() >= 7) {
        return date.substr(0, 7);
    }
    return {};
}

//Free functions 

bool isValidCategory(const std::string& category) {
    return std::find(VALID_CATEGORIES.begin(),
                     VALID_CATEGORIES.end(),
                     category) != VALID_CATEGORIES.end();
}

bool isValidDate(const std::string& date) {
    // Validate YYYY-MM-DD format with basic range checks.
    static const std::regex datePattern(R"(\d{4}-\d{2}-\d{2})");
    if (!std::regex_match(date, datePattern)) {
        return false;
    }

    // Parse and do a light bounds check.
    int year  = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));
    int day   = std::stoi(date.substr(8, 2));

    return year >= 2000 && year <= 2100
        && month >= 1   && month <= 12
        && day   >= 1   && day   <= 31;
}

std::string getCurrentDate() {
    // Use C++20 chrono when available; fall back to C time otherwise.
    auto now  = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

std::string formatAmount(double amount) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount;
    return oss.str();
}

} // namespace ExpenseTracker
