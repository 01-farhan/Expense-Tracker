#include "cli.h"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

/**
 * @brief Program entry point.
 *
 * Resolves the data file path (respects the EXPENSE_DATA_FILE environment
 * variable so the path can be overridden in tests or CI) and delegates all
 * work to the CLI layer.
 */
int main(int argc, char* argv[]) {
    // Allow overriding the data file via environment variable.
    const char* envPath = std::getenv("EXPENSE_DATA_FILE");

    std::string dataPath;
    if (envPath && *envPath != '\0') {
        dataPath = envPath;
    } else {
        // Default: <executable directory>/../data/expenses.json
        // This works whether the binary is in build/ or build/bin/.
        namespace fs = std::filesystem;
        const fs::path exeDir = fs::path(argv[0]).parent_path();
        dataPath = (exeDir / ".." / "data" / "expenses.json")
                       .lexically_normal()
                       .string();
    }

    try {
        ExpenseTracker::CLI cli(dataPath);
        return cli.run(argc, argv);
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return EXIT_FAILURE;
    }
}
