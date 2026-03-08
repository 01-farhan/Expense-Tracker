#include "storage.h"

#include <fstream>
#include <filesystem>
#include <stdexcept>

// nlohmann/json – header-only, fetched by CMake FetchContent.
#include <nlohmann/json.hpp>

namespace fs = std::filesystem;
using json   = nlohmann::json;

namespace ExpenseTracker {



Storage::Storage(std::string filePath)
    : filePath_(std::move(filePath))
{}

// ── I/O operations ────────────────────────────────────────────────────────────

std::vector<Expense> Storage::load() const {
    // A missing file simply means no data yet – return empty collection.
    if (!fileExists()) {
        return {};
    }

    std::ifstream file(filePath_);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open data file for reading: " + filePath_);
    }

    json j;
    try {
        file >> j;
    } catch (const json::parse_error& ex) {
        throw std::runtime_error(
            std::string("JSON parse error in data file: ") + ex.what());
    }

    std::vector<Expense> expenses;
    expenses.reserve(j.size());

    for (const auto& item : j) {
        Expense e;
        e.id          = item.at("id").get<int>();
        e.amount      = item.at("amount").get<double>();
        e.category    = item.at("category").get<std::string>();
        e.description = item.at("description").get<std::string>();
        e.date        = item.at("date").get<std::string>();
        expenses.push_back(std::move(e));
    }

    return expenses;
}

void Storage::save(const std::vector<Expense>& expenses) const {
    ensureDirectoryExists();

    json j = json::array();
    for (const auto& e : expenses) {
        j.push_back({
            {"id",          e.id},
            {"amount",      e.amount},
            {"category",    e.category},
            {"description", e.description},
            {"date",        e.date}
        });
    }

    std::ofstream file(filePath_);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open data file for writing: " + filePath_);
    }

    // 4-space indentation for human readability.
    file << j.dump(4) << '\n';
}

// Accessors

bool Storage::fileExists() const {
    return fs::exists(filePath_);
}

//  Private helpers 

void Storage::ensureDirectoryExists() const {
    const auto parent = fs::path(filePath_).parent_path();
    if (!parent.empty() && !fs::exists(parent)) {
        fs::create_directories(parent);
    }
}

} // namespace ExpenseTracker
