#pragma once

#include <string>
#include <vector>

/**
 * @file expense.h
 * @brief Core Expense data model and related utilities.
 *
 * Defines the Expense struct and helper functions for
 * validation, formatting, and category management.
 */

namespace ExpenseTracker {

// ── Valid categories ──────────────────────────────────────────────────────────

/// All recognised spending categories.
inline const std::vector<std::string> VALID_CATEGORIES = {
    "food", "travel", "rent", "entertainment",
    "health", "utilities", "education", "shopping", "other"
};

// ── Expense record ────────────────────────────────────────────────────────────

/**
 * @brief Immutable-style record representing a single expense.
 *
 * Uses value semantics; the manager layer owns collections of these.
 */
struct Expense {
    int         id{0};            ///< Unique auto-incremented identifier
    double      amount{0.0};      ///< Monetary amount (always > 0)
    std::string category;         ///< One of VALID_CATEGORIES
    std::string description;      ///< Free-text description
    std::string date;             ///< ISO-8601 date string: YYYY-MM-DD

    // ── Convenience helpers ───────────────────────────────────────────────────

    /// Returns true when every field holds a semantically valid value.
    [[nodiscard]] bool isValid() const;

    /// Human-readable single-line summary (used by the CLI list view).
    [[nodiscard]] std::string toString() const;

    /// Extracts the "YYYY-MM" portion from the date field.
    [[nodiscard]] std::string yearMonth() const;
};

// ── Free functions ────────────────────────────────────────────────────────────

/**
 * @brief Checks whether @p category is in VALID_CATEGORIES.
 * @param category  Category string to validate (case-sensitive).
 * @return true if valid.
 */
bool isValidCategory(const std::string& category);

/**
 * @brief Validates that @p date conforms to YYYY-MM-DD format.
 * @param date  Date string to validate.
 * @return true if the format is correct.
 */
bool isValidDate(const std::string& date);

/**
 * @brief Returns today's date as a YYYY-MM-DD string.
 */
std::string getCurrentDate();

/**
 * @brief Formats @p amount as a two-decimal-place currency string.
 * @example formatAmount(12.5) → "12.50"
 */
std::string formatAmount(double amount);

} // namespace ExpenseTracker
