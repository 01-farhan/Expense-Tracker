#pragma once

#include "expense_manager.h"
#include "storage.h"
#include <string>
#include <vector>

/**
 * @file cli.h
 * @brief Command-line interface layer.
 *
 * CLI owns an ExpenseManager and a Storage instance.  It parses raw
 * argc/argv, dispatches to the correct handler, and prints results to stdout.
 * All error messages are written to stderr.
 *
 * Supported command surface:
 * @code
 *   expense add <amount> <category> "<description>" [YYYY-MM-DD]
 *   expense list [--sort-date]
 *   expense delete <id>
 *   expense filter category <category>
 *   expense filter date <start> <end>
 *   expense summary
 *   expense summary month <YYYY-MM>
 *   expense help
 * @endcode
 */

namespace ExpenseTracker {

/**
 * @brief Top-level CLI controller.
 *
 * Responsibilities:
 *   - Parse command-line arguments.
 *   - Delegate to ExpenseManager for business logic.
 *   - Delegate to Storage for persistence.
 *   - Format and print output.
 */
class CLI {
public:
    // ── Construction ──────────────────────────────────────────────────────────

    /**
     * @param dataFilePath  Path to the JSON data file passed to Storage.
     */
    explicit CLI(const std::string& dataFilePath);

    // ── Entry point ───────────────────────────────────────────────────────────

    /**
     * @brief Main dispatch method; call from main().
     *
     * @param argc  Argument count (same as main's argc).
     * @param argv  Argument vector (same as main's argv).
     * @return 0 on success, non-zero on error (suitable for process exit code).
     */
    int run(int argc, char* argv[]);

private:
    // ── Sub-command handlers ──────────────────────────────────────────────────

    /// Handles: expense add <amount> <category> "<desc>" [date]
    int handleAdd(const std::vector<std::string>& args);

    /// Handles: expense list [--sort-date]
    int handleList(const std::vector<std::string>& args);

    /// Handles: expense delete <id>
    int handleDelete(const std::vector<std::string>& args);

    /// Handles: expense filter category <cat> | expense filter date <s> <e>
    int handleFilter(const std::vector<std::string>& args);

    /// Handles: expense summary [month <YYYY-MM>]
    int handleSummary(const std::vector<std::string>& args);

    /// Prints the help text to stdout.
    int handleHelp();

    // ── Formatting helpers ────────────────────────────────────────────────────

    /// Prints the standard table header for expense lists.
    static void printTableHeader();

    /// Prints a divider line matching the table width.
    static void printDivider();

    /// Formats and prints a single Expense row in the table.
    static void printExpenseRow(const Expense& e);

    /// Prints the expenses collection as a formatted table.
    static void printExpenseTable(const std::vector<Expense>& expenses);

    /// Prints an ExpenseSummary block.
    static void printSummary(const ExpenseSummary& summary,
                             const std::string&    label = "All time");

    // ── Persistence helpers ───────────────────────────────────────────────────

    /// Loads data from storage into the manager (called in constructor).
    void loadData();

    /// Persists the current manager state to storage.
    void saveData();

    // ── Members ───────────────────────────────────────────────────────────────

    ExpenseManager manager_;
    Storage        storage_;
};

} // namespace ExpenseTracker
