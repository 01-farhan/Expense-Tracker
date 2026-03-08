#pragma once

#include "expense.h"
#include <string>
#include <vector>

/**
 * @file storage.h
 * @brief JSON-based persistence layer for expense data.
 *
 * Reads and writes a JSON file at a configurable path using the
 * nlohmann/json library.  All I/O errors surface as exceptions so
 * the caller can decide how to handle them.
 */

namespace ExpenseTracker {

/**
 * @brief Handles serialisation/deserialisation of Expense objects to/from JSON.
 *
 * The on-disk format is a JSON array of objects, e.g.:
 * @code
 * [
 *   { "id": 1, "amount": 12.50, "category": "food",
 *     "description": "Lunch", "date": "2026-03-08" }
 * ]
 * @endcode
 */
class Storage {
public:
    // ── Construction ──────────────────────────────────────────────────────────

    /**
     * @brief Constructs a Storage object bound to @p filePath.
     *
     * The file and any required parent directories are created lazily on the
     * first call to save().  The path must be writable by the current process.
     *
     * @param filePath  Absolute or relative path to the JSON data file.
     */
    explicit Storage(std::string filePath);

    // ── I/O operations ────────────────────────────────────────────────────────

    /**
     * @brief Loads expenses from the JSON file.
     *
     * Returns an empty vector when the file does not yet exist.
     *
     * @return Deserialised vector of Expense objects.
     * @throws std::runtime_error on malformed JSON or missing required fields.
     */
    [[nodiscard]] std::vector<Expense> load() const;

    /**
     * @brief Persists @p expenses to the JSON file, overwriting previous data.
     *
     * Writes with 4-space indentation for human readability.
     *
     * @param expenses  Collection to serialise.
     * @throws std::runtime_error if the file cannot be opened for writing.
     */
    void save(const std::vector<Expense>& expenses) const;

    // ── Accessors ─────────────────────────────────────────────────────────────

    [[nodiscard]] const std::string& filePath() const { return filePath_; }

    /// Returns true when the backing file already exists on disk.
    [[nodiscard]] bool fileExists() const;

private:
    std::string filePath_;

    /// Ensures the directory containing filePath_ exists (creates if absent).
    void ensureDirectoryExists() const;
};

} // namespace ExpenseTracker
