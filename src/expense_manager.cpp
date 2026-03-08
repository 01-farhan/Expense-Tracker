#include "expense_manager.h"

#include <algorithm>
#include <stdexcept>

namespace ExpenseTracker {

//  Construction 

ExpenseManager::ExpenseManager(std::vector<Expense> expenses)
    : expenses_(std::move(expenses))
{
    // Derive the next ID so newly added expenses never collide with loaded ones.
    for (const auto& e : expenses_) {
        if (e.id >= nextId_) {
            nextId_ = e.id + 1;
        }
    }
}

// CRUD

Expense ExpenseManager::addExpense(double             amount,
                                   const std::string& category,
                                   const std::string& description,
                                   const std::string& date)
{
    //  Validation 
    if (amount <= 0.0) {
        throw std::invalid_argument("Amount must be greater than zero.");
    }
    if (!isValidCategory(category)) {
        throw std::invalid_argument(
            "Invalid category: '" + category + "'. "
            "Valid options: food, travel, rent, entertainment, "
            "health, utilities, education, shopping, other.");
    }
    if (description.empty()) {
        throw std::invalid_argument("Description cannot be empty.");
    }

    // Use today's date when the caller omits it.
    const std::string resolvedDate = date.empty() ? getCurrentDate() : date;

    if (!isValidDate(resolvedDate)) {
        throw std::invalid_argument(
            "Invalid date: '" + resolvedDate + "'. Expected format: YYYY-MM-DD.");
    }

    // Construction 
    Expense e;
    e.id          = nextId_++;
    e.amount      = amount;
    e.category    = category;
    e.description = description;
    e.date        = resolvedDate;

    expenses_.push_back(e);
    return e;
}

bool ExpenseManager::deleteExpense(int id) {
    auto it = std::find_if(expenses_.begin(), expenses_.end(),
                           [id](const Expense& e) { return e.id == id; });
    if (it == expenses_.end()) {
        return false;
    }
    expenses_.erase(it);
    return true;
}

std::optional<Expense> ExpenseManager::findById(int id) const {
    auto it = std::find_if(expenses_.begin(), expenses_.end(),
                           [id](const Expense& e) { return e.id == id; });
    if (it == expenses_.end()) {
        return std::nullopt;
    }
    return *it;
}

//  Queries 

std::vector<Expense> ExpenseManager::getAllExpenses() const {
    return expenses_;
}

std::vector<Expense> ExpenseManager::getExpensesSortedByDate() const {
    auto sorted = expenses_;
    std::sort(sorted.begin(), sorted.end(),
              [](const Expense& a, const Expense& b) {
                  return a.date < b.date;  // ISO strings sort lexicographically.
              });
    return sorted;
}

std::vector<Expense> ExpenseManager::filterByCategory(
    const std::string& category) const
{
    std::vector<Expense> result;
    for (const auto& e : expenses_) {
        if (e.category == category) {
            result.push_back(e);
        }
    }
    return result;
}

std::vector<Expense> ExpenseManager::filterByDateRange(
    const std::string& startDate,
    const std::string& endDate) const
{
    std::vector<Expense> result;
    for (const auto& e : expenses_) {
        if (e.date >= startDate && e.date <= endDate) {
            result.push_back(e);
        }
    }
    return result;
}

std::vector<Expense> ExpenseManager::filterByMonth(
    const std::string& yearMonth) const
{
    std::vector<Expense> result;
    for (const auto& e : expenses_) {
        if (e.yearMonth() == yearMonth) {
            result.push_back(e);
        }
    }
    return result;
}

// Aggregations 

ExpenseSummary ExpenseManager::summarise() const {
    return buildSummary(expenses_);
}

ExpenseSummary ExpenseManager::summariseByMonth(
    const std::string& yearMonth) const
{
    return buildSummary(filterByMonth(yearMonth));
}

// Private helpers 

ExpenseSummary ExpenseManager::buildSummary(
    const std::vector<Expense>& subset)
{
    ExpenseSummary summary;
    summary.count = static_cast<int>(subset.size());

    for (const auto& e : subset) {
        summary.total += e.amount;
        summary.byCategory[e.category] += e.amount;
    }
    return summary;
}

} // namespace ExpenseTracker
