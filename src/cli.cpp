#include "cli.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace ExpenseTracker {

// ── Column widths for the expense table ──────────────────────────────────────
constexpr int COL_ID    =  5;
constexpr int COL_DATE  = 12;
constexpr int COL_CAT   = 15;
constexpr int COL_AMT   = 12;
constexpr int COL_DESC  = 35;
constexpr int TABLE_W   = COL_ID + COL_DATE + COL_CAT + COL_AMT + COL_DESC + 14;

// ── Construction / initialisation ────────────────────────────────────────────

CLI::CLI(const std::string& dataFilePath)
    : storage_(dataFilePath)
{
    loadData();
}

// ── Entry point ───────────────────────────────────────────────────────────────

int CLI::run(int argc, char* argv[]) {
    // argv[0] is the program name; argv[1] is the sub-command.
    if (argc < 2) {
        return handleHelp();
    }

    // Collect all arguments after the program name into a vector for comfort.
    std::vector<std::string> args;
    args.reserve(static_cast<size_t>(argc - 1));
    for (int i = 1; i < argc; ++i) {
        args.emplace_back(argv[i]);
    }

    const std::string& cmd = args[0];

    try {
        if      (cmd == "add")     return handleAdd(args);
        else if (cmd == "list")    return handleList(args);
        else if (cmd == "delete")  return handleDelete(args);
        else if (cmd == "filter")  return handleFilter(args);
        else if (cmd == "summary") return handleSummary(args);
        else if (cmd == "help")    return handleHelp();
        else {
            std::cerr << "Unknown command: '" << cmd
                      << "'. Run 'expense help' for usage.\n";
            return 1;
        }
    } catch (const std::invalid_argument& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "Unexpected error: " << ex.what() << '\n';
        return 1;
    }
}

// ── Sub-command handlers ──────────────────────────────────────────────────────

int CLI::handleAdd(const std::vector<std::string>& args) {
    // Usage: add <amount> <category> "<description>" [YYYY-MM-DD]
    if (args.size() < 4) {
        std::cerr << "Usage: expense add <amount> <category> \"<description>\" [YYYY-MM-DD]\n";
        return 1;
    }

    double amount{};
    try {
        amount = std::stod(args[1]);
    } catch (...) {
        std::cerr << "Error: '" << args[1] << "' is not a valid amount.\n";
        return 1;
    }

    const std::string& category    = args[2];
    const std::string& description = args[3];
    const std::string  date        = (args.size() >= 5) ? args[4] : "";

    const Expense e = manager_.addExpense(amount, category, description, date);
    saveData();

    std::cout << "✓ Expense added (ID " << e.id << ")\n";
    printTableHeader();
    printExpenseRow(e);
    printDivider();
    return 0;
}

int CLI::handleList(const std::vector<std::string>& args) {
    // Usage: list [--sort-date]
    const bool sortByDate = (args.size() >= 2 && args[1] == "--sort-date");

    const auto expenses = sortByDate
        ? manager_.getExpensesSortedByDate()
        : manager_.getAllExpenses();

    if (expenses.empty()) {
        std::cout << "No expenses recorded yet.\n";
        return 0;
    }

    std::cout << "\n  Expenses" << (sortByDate ? " (sorted by date)" : "") << "\n";
    printExpenseTable(expenses);
    std::cout << "  Total: $" << formatAmount(manager_.summarise().total) << '\n';
    return 0;
}

int CLI::handleDelete(const std::vector<std::string>& args) {
    // Usage: delete <id>
    if (args.size() < 2) {
        std::cerr << "Usage: expense delete <id>\n";
        return 1;
    }

    int id{};
    try {
        id = std::stoi(args[1]);
    } catch (...) {
        std::cerr << "Error: '" << args[1] << "' is not a valid ID.\n";
        return 1;
    }

    // Show the expense before deleting so the user knows what was removed.
    const auto found = manager_.findById(id);
    if (!found) {
        std::cerr << "Error: No expense with ID " << id << " exists.\n";
        return 1;
    }

    std::cout << "Deleting:\n";
    printTableHeader();
    printExpenseRow(*found);
    printDivider();

    manager_.deleteExpense(id);
    saveData();

    std::cout << "✓ Expense " << id << " deleted.\n";
    return 0;
}

int CLI::handleFilter(const std::vector<std::string>& args) {
    // Usage: filter category <cat>
    //        filter date <start> <end>
    if (args.size() < 2) {
        std::cerr << "Usage:\n"
                  << "  expense filter category <category>\n"
                  << "  expense filter date <YYYY-MM-DD> <YYYY-MM-DD>\n";
        return 1;
    }

    const std::string& sub = args[1];

    if (sub == "category") {
        if (args.size() < 3) {
            std::cerr << "Usage: expense filter category <category>\n";
            return 1;
        }
        const std::string& category = args[2];
        if (!isValidCategory(category)) {
            std::cerr << "Error: Unknown category '" << category << "'.\n";
            return 1;
        }
        const auto expenses = manager_.filterByCategory(category);
        std::cout << "\n  Expenses – category: " << category << "\n";
        printExpenseTable(expenses);
        return 0;
    }

    if (sub == "date") {
        if (args.size() < 4) {
            std::cerr << "Usage: expense filter date <YYYY-MM-DD> <YYYY-MM-DD>\n";
            return 1;
        }
        const std::string& start = args[2];
        const std::string& end   = args[3];

        if (!isValidDate(start) || !isValidDate(end)) {
            std::cerr << "Error: Dates must be in YYYY-MM-DD format.\n";
            return 1;
        }
        if (start > end) {
            std::cerr << "Error: Start date must not be after end date.\n";
            return 1;
        }

        const auto expenses = manager_.filterByDateRange(start, end);
        std::cout << "\n  Expenses from " << start << " to " << end << "\n";
        printExpenseTable(expenses);
        return 0;
    }

    std::cerr << "Unknown filter type: '" << sub
              << "'. Use 'category' or 'date'.\n";
    return 1;
}

int CLI::handleSummary(const std::vector<std::string>& args) {
    // Usage: summary
    //        summary month <YYYY-MM>
    if (args.size() >= 3 && args[1] == "month") {
        const std::string& ym = args[2];
        const auto summary = manager_.summariseByMonth(ym);
        printSummary(summary, "Month: " + ym);
        return 0;
    }

    const auto summary = manager_.summarise();
    printSummary(summary);
    return 0;
}

int CLI::handleHelp() {
    std::cout <<
        "\n"
        "  ╔══════════════════════════════════════════════╗\n"
        "  ║         Personal Expense Tracker             ║\n"
        "  ╚══════════════════════════════════════════════╝\n"
        "\n"
        "  COMMANDS\n"
        "\n"
        "  expense add <amount> <category> \"<desc>\" [date]\n"
        "      Add a new expense.\n"
        "      date format: YYYY-MM-DD (defaults to today)\n"
        "\n"
        "  expense list [--sort-date]\n"
        "      List all expenses (optionally sorted by date).\n"
        "\n"
        "  expense delete <id>\n"
        "      Delete an expense by its ID.\n"
        "\n"
        "  expense filter category <category>\n"
        "      Filter expenses by category.\n"
        "\n"
        "  expense filter date <start> <end>\n"
        "      Filter expenses within a date range (YYYY-MM-DD).\n"
        "\n"
        "  expense summary\n"
        "      Show total and per-category spending.\n"
        "\n"
        "  expense summary month <YYYY-MM>\n"
        "      Show summary for a specific month.\n"
        "\n"
        "  expense help\n"
        "      Show this help message.\n"
        "\n"
        "  CATEGORIES\n"
        "      food, travel, rent, entertainment,\n"
        "      health, utilities, education, shopping, other\n"
        "\n"
        "  EXAMPLES\n"
        "      expense add 12.50 food \"Lunch at cafe\"\n"
        "      expense add 80.00 travel \"Train ticket\" 2026-03-01\n"
        "      expense list --sort-date\n"
        "      expense filter category food\n"
        "      expense filter date 2026-03-01 2026-03-31\n"
        "      expense summary\n"
        "      expense summary month 2026-03\n"
        "      expense delete 3\n"
        "\n";
    return 0;
}

// ── Formatting helpers ────────────────────────────────────────────────────────

void CLI::printTableHeader() {
    printDivider();
    std::cout
        << "  "
        << std::left  << std::setw(COL_ID)   << "ID"
        << std::left  << std::setw(COL_DATE)  << "Date"
        << std::left  << std::setw(COL_CAT)   << "Category"
        << std::right << std::setw(COL_AMT)   << "Amount"
        << "  "
        << std::left  << std::setw(COL_DESC)  << "Description"
        << '\n';
    printDivider();
}

void CLI::printDivider() {
    std::cout << "  " << std::string(TABLE_W, '-') << '\n';
}

void CLI::printExpenseRow(const Expense& e) {
    // Truncate long descriptions to keep the table readable.
    std::string desc = e.description;
    if (desc.size() > static_cast<size_t>(COL_DESC)) {
        desc = desc.substr(0, COL_DESC - 3) + "...";
    }

    std::cout
        << "  "
        << std::left  << std::setw(COL_ID)   << e.id
        << std::left  << std::setw(COL_DATE)  << e.date
        << std::left  << std::setw(COL_CAT)   << e.category
        << std::right << std::setw(COL_AMT)   << ("$" + formatAmount(e.amount))
        << "  "
        << std::left  << std::setw(COL_DESC)  << desc
        << '\n';
}

void CLI::printExpenseTable(const std::vector<Expense>& expenses) {
    if (expenses.empty()) {
        std::cout << "  (no matching expenses)\n";
        return;
    }
    printTableHeader();
    for (const auto& e : expenses) {
        printExpenseRow(e);
    }
    printDivider();
    std::cout << "  " << expenses.size() << " expense(s) shown.\n\n";
}

void CLI::printSummary(const ExpenseSummary& summary,
                       const std::string&    label)
{
    const int W = 42;
    std::cout << "\n  " << std::string(W, '=') << '\n';
    std::cout << "  Expense Summary – " << label << '\n';
    std::cout << "  " << std::string(W, '=') << '\n';

    std::cout << "  " << std::left << std::setw(20) << "Total expenses:"
              << std::right << std::setw(10) << ("$" + formatAmount(summary.total))
              << '\n';
    std::cout << "  " << std::left << std::setw(20) << "Number of items:"
              << std::right << std::setw(10) << summary.count
              << '\n';

    if (!summary.byCategory.empty()) {
        std::cout << '\n';
        std::cout << "  By category:\n";
        std::cout << "  " << std::string(W, '-') << '\n';

        // Iterate in alphabetical order (std::map already sorted by key).
        for (const auto& [cat, total] : summary.byCategory) {
            std::cout << "  " << std::left  << std::setw(20) << cat
                      << std::right << std::setw(10) << ("$" + formatAmount(total))
                      << '\n';
        }
    }

    std::cout << "  " << std::string(W, '=') << "\n\n";
}

// ── Persistence helpers ───────────────────────────────────────────────────────

void CLI::loadData() {
    try {
        auto expenses = storage_.load();
        manager_ = ExpenseManager(std::move(expenses));
    } catch (const std::exception& ex) {
        std::cerr << "Warning: Could not load data – " << ex.what() << '\n';
    }
}

void CLI::saveData() {
    try {
        storage_.save(manager_.expenses());
    } catch (const std::exception& ex) {
        std::cerr << "Warning: Could not save data – " << ex.what() << '\n';
    }
}

} // namespace ExpenseTracker
