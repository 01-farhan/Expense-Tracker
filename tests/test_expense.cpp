#include <gtest/gtest.h>
#include "expense.h"

using namespace ExpenseTracker;



TEST(ExpenseTest, ValidCategories) {
    EXPECT_TRUE(isValidCategory("food"));
    EXPECT_TRUE(isValidCategory("travel"));
    EXPECT_TRUE(isValidCategory("rent"));
    EXPECT_TRUE(isValidCategory("entertainment"));
    EXPECT_TRUE(isValidCategory("health"));
    EXPECT_TRUE(isValidCategory("utilities"));
    EXPECT_TRUE(isValidCategory("education"));
    EXPECT_TRUE(isValidCategory("shopping"));
    EXPECT_TRUE(isValidCategory("other"));
}

TEST(ExpenseTest, InvalidCategory) {
    EXPECT_FALSE(isValidCategory("xyz"));
    EXPECT_FALSE(isValidCategory(""));
    EXPECT_FALSE(isValidCategory("Food"));   // Case-sensitive
    EXPECT_FALSE(isValidCategory("TRAVEL"));
}



TEST(ExpenseTest, ValidDates) {
    EXPECT_TRUE(isValidDate("2026-03-08"));
    EXPECT_TRUE(isValidDate("2000-01-01"));
    EXPECT_TRUE(isValidDate("2100-12-31"));
}

TEST(ExpenseTest, InvalidDates) {
    EXPECT_FALSE(isValidDate(""));
    EXPECT_FALSE(isValidDate("08-03-2026"));   // Wrong order
    EXPECT_FALSE(isValidDate("2026/03/08"));   // Wrong separator
    EXPECT_FALSE(isValidDate("2026-13-01"));   // Month 13
    EXPECT_FALSE(isValidDate("2026-00-01"));   // Month 0
    EXPECT_FALSE(isValidDate("1999-01-01"));   // Year < 2000
    EXPECT_FALSE(isValidDate("not-a-date"));
}



TEST(ExpenseTest, FormatAmount) {
    EXPECT_EQ(formatAmount(12.5),   "12.50");
    EXPECT_EQ(formatAmount(0.0),    "0.00");
    EXPECT_EQ(formatAmount(100.0),  "100.00");
    EXPECT_EQ(formatAmount(1.999),  "2.00");  // Rounding
    EXPECT_EQ(formatAmount(9.1),    "9.10");
}



TEST(ExpenseTest, YearMonth) {
    Expense e;
    e.date = "2026-03-08";
    EXPECT_EQ(e.yearMonth(), "2026-03");

    e.date = "2025-12-31";
    EXPECT_EQ(e.yearMonth(), "2025-12");

    e.date = "";
    EXPECT_EQ(e.yearMonth(), "");
}



TEST(ExpenseTest, ValidExpense) {
    Expense e;
    e.id          = 1;
    e.amount      = 12.50;
    e.category    = "food";
    e.description = "Lunch";
    e.date        = "2026-03-08";
    EXPECT_TRUE(e.isValid());
}

TEST(ExpenseTest, InvalidExpense_ZeroAmount) {
    Expense e;
    e.id = 1; e.amount = 0.0; e.category = "food";
    e.description = "x"; e.date = "2026-03-08";
    EXPECT_FALSE(e.isValid());
}

TEST(ExpenseTest, InvalidExpense_BadCategory) {
    Expense e;
    e.id = 1; e.amount = 10.0; e.category = "bad";
    e.description = "x"; e.date = "2026-03-08";
    EXPECT_FALSE(e.isValid());
}

TEST(ExpenseTest, InvalidExpense_EmptyDescription) {
    Expense e;
    e.id = 1; e.amount = 10.0; e.category = "food";
    e.description = ""; e.date = "2026-03-08";
    EXPECT_FALSE(e.isValid());
}



TEST(ExpenseTest, ToStringContainsKeyFields) {
    Expense e;
    e.id = 5; e.amount = 42.75; e.category = "travel";
    e.description = "Flight"; e.date = "2026-01-15";
    const auto s = e.toString();
    EXPECT_NE(s.find("5"),       std::string::npos);
    EXPECT_NE(s.find("42.75"),   std::string::npos);
    EXPECT_NE(s.find("travel"),  std::string::npos);
    EXPECT_NE(s.find("Flight"),  std::string::npos);
    EXPECT_NE(s.find("2026-01-15"), std::string::npos);
}
