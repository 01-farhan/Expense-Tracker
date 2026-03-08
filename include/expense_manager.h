#pragma once

#include "expense.h"
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

/**
 * @file expense_manager.h
 * @brief Business-logic layer: manages the in-memory collection of expenses.
 *
 * ExpenseManager is the single source of truth for all CRUD operations and
 * aggregations.  It is deliberately decoupled from storage and CLI concerns.
 */

namespace ExpenseTracker {

// ── Summary DTOs ──────────────────────────────────────────────────────────────

/// Aggregated statistics returned by summarise().
struct ExpenseSummary {
    double                          total{0.0};
    std::map<std::string, double>   byCategory;   ///< category → total
    int                             count{0};
};

// ── Manager ───────────────────────────────────────────────────────────────────

/**
 * @brief Owns and manages a collection of Expense objects.
 *
 * All mutating operations keep the internal list sorted by ID and maintain
 * the next-ID counter so that IDs are never reused within a session.
 */
class ExpenseManager {
public:
    // ── Construction ──────────────────────────────────────────────────────────

    ExpenseManager() = default;

    /// Constructs the manager and pre-loads @p expenses (e.g. from storage).
    explicit ExpenseManager(std::vector<Expense> expenses);

    // ── CRUD ──────────────────────────────────────────────────────────────────

    /**
     * @brief Creates and stores a new expense.
     *
     * @param amount       Positive monetary value.
     * @param category     Must be one of VALID_CATEGORIES.
     * @param description  Arbitrary description text.
     * @param date         YYYY-MM-DD; defaults to today when empty.
     * @return The newly created Expense (with its assigned ID).
     * @throws std::invalid_argument on validation failure.
     */
    Expense addExpense(double             amount,
                       const std::string& category,
                       const std::string& description,
                       const std::string& date = "");

    /**
     * @brief Removes the expense identified by @p id.
     * @return true if an expense with that ID existed and was removed.
     */
    bool deleteExpense(int id);

    /**
     * @brief Looks up a single expense.
     * @return The matching Expense, or std::nullopt if not found.
     */
    [[nodiscard]] std::optional<Expense> findById(int id) const;

    // ── Queries ───────────────────────────────────────────────────────────────

    /// Returns a copy of all expenses, unsorted.
    [[nodiscard]] std::vector<Expense> getAllExpenses() const;

    /// Returns expenses sorted ascending by date string (ISO order).
    [[nodiscard]] std::vector<Expense> getExpensesSortedByDate() const;

    /// Returns expenses whose category equals @p category (case-sensitive).
    [[nodiscard]] std::vector<Expense> filterByCategory(
        const std::string& category) const;

    /**
     * @brief Returns expenses whose date falls within [startDate, endDate].
     *
     * Both bounds are inclusive.  Dates must be YYYY-MM-DD.
     */
    [[nodiscard]] std::vector<Expense> filterByDateRange(
        const std::string& startDate,
        const std::string& endDate) const;

    /**
     * @brief Returns expenses for a given "YYYY-MM" month string.
     */
    [[nodiscard]] std::vector<Expense> filterByMonth(
        const std::string& yearMonth) const;

    // ── Aggregations ──────────────────────────────────────────────────────────

    /// Computes totals across the whole collection.
    [[nodiscard]] ExpenseSummary summarise() const;

    /// Computes totals restricted to a specific month (YYYY-MM).
    [[nodiscard]] ExpenseSummary summariseByMonth(
        const std::string& yearMonth) const;

    // ── Accessors ─────────────────────────────────────────────────────────────

    /// Raw read-only access (used by Storage to serialise).
    [[nodiscard]] const std::vector<Expense>& expenses() const {
        return expenses_;
    }

    [[nodiscard]] int size() const {
        return static_cast<int>(expenses_.size());
    }

    [[nodiscard]] bool empty() const { return expenses_.empty(); }

private:
    // ── Internal helpers ──────────────────────────────────────────────────────

    /// Builds a summary over the supplied subset.
    [[nodiscard]] static ExpenseSummary buildSummary(
        const std::vector<Expense>& subset);

    std::vector<Expense> expenses_;
    int                  nextId_{1};  ///< Always > max existing ID
};

} // namespace ExpenseTracker
