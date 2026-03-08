#include <gtest/gtest.h>
#include "expense_manager.h"

using namespace ExpenseTracker;


class ManagerTest : public ::testing::Test {
protected:
    ExpenseManager mgr;

    void SetUp() override {
        // Seed with a known set of expenses for deterministic tests.
        mgr.addExpense(12.50, "food",          "Lunch",       "2026-03-01");
        mgr.addExpense(80.00, "travel",        "Train",       "2026-03-05");
        mgr.addExpense(500.0, "rent",          "March rent",  "2026-03-01");
        mgr.addExpense(25.00, "entertainment", "Cinema",      "2026-02-14");
        mgr.addExpense(15.00, "food",          "Dinner",      "2026-02-20");
    }
};



TEST_F(ManagerTest, AddExpenseIncrementsSize) {
    const int before = mgr.size();
    mgr.addExpense(9.99, "other", "Misc", "2026-03-10");
    EXPECT_EQ(mgr.size(), before + 1);
}

TEST_F(ManagerTest, AddExpenseAssignsUniqueIds) {
    const auto& all = mgr.expenses();
    for (size_t i = 0; i < all.size(); ++i) {
        for (size_t j = i + 1; j < all.size(); ++j) {
            EXPECT_NE(all[i].id, all[j].id);
        }
    }
}

TEST_F(ManagerTest, AddExpenseReturnsCorrectData) {
    const Expense e = mgr.addExpense(7.50, "health", "Vitamins", "2026-04-01");
    EXPECT_DOUBLE_EQ(e.amount,      7.50);
    EXPECT_EQ(e.category,           "health");
    EXPECT_EQ(e.description,        "Vitamins");
    EXPECT_EQ(e.date,               "2026-04-01");
    EXPECT_GT(e.id, 0);
}

TEST_F(ManagerTest, AddExpenseThrowsOnZeroAmount) {
    EXPECT_THROW(mgr.addExpense(0.0, "food", "Test", "2026-03-01"),
                 std::invalid_argument);
}

TEST_F(ManagerTest, AddExpenseThrowsOnNegativeAmount) {
    EXPECT_THROW(mgr.addExpense(-5.0, "food", "Test", "2026-03-01"),
                 std::invalid_argument);
}

TEST_F(ManagerTest, AddExpenseThrowsOnInvalidCategory) {
    EXPECT_THROW(mgr.addExpense(10.0, "xyz", "Test", "2026-03-01"),
                 std::invalid_argument);
}

TEST_F(ManagerTest, AddExpenseThrowsOnEmptyDescription) {
    EXPECT_THROW(mgr.addExpense(10.0, "food", "", "2026-03-01"),
                 std::invalid_argument);
}

TEST_F(ManagerTest, AddExpenseThrowsOnBadDate) {
    EXPECT_THROW(mgr.addExpense(10.0, "food", "Test", "bad-date"),
                 std::invalid_argument);
}

TEST_F(ManagerTest, AddExpenseDefaultsToToday) {
    // When no date is given the expense should have a non-empty date.
    const Expense e = mgr.addExpense(5.0, "other", "Quick test");
    EXPECT_FALSE(e.date.empty());
    EXPECT_TRUE(isValidDate(e.date));
}



TEST_F(ManagerTest, DeleteExistingExpense) {
    const int id    = mgr.expenses().front().id;
    const int before = mgr.size();
    EXPECT_TRUE(mgr.deleteExpense(id));
    EXPECT_EQ(mgr.size(), before - 1);
}

TEST_F(ManagerTest, DeleteNonExistentExpenseReturnsFalse) {
    EXPECT_FALSE(mgr.deleteExpense(9999));
    EXPECT_EQ(mgr.size(), 5);  // Nothing removed
}

TEST_F(ManagerTest, DeletedExpenseIsGone) {
    const int id = mgr.expenses().front().id;
    mgr.deleteExpense(id);
    EXPECT_FALSE(mgr.findById(id).has_value());
}



TEST_F(ManagerTest, FindExistingById) {
    const int id = mgr.expenses()[1].id;
    const auto result = mgr.findById(id);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->id, id);
}

TEST_F(ManagerTest, FindMissingById) {
    EXPECT_FALSE(mgr.findById(9999).has_value());
}



TEST_F(ManagerTest, SortedByDateIsAscending) {
    const auto sorted = mgr.getExpensesSortedByDate();
    for (size_t i = 1; i < sorted.size(); ++i) {
        EXPECT_LE(sorted[i - 1].date, sorted[i].date);
    }
}



TEST_F(ManagerTest, FilterByCategoryReturnsSameCategory) {
    const auto food = mgr.filterByCategory("food");
    ASSERT_EQ(food.size(), 2u);
    for (const auto& e : food) {
        EXPECT_EQ(e.category, "food");
    }
}

TEST_F(ManagerTest, FilterByUnknownCategoryReturnsEmpty) {
    const auto result = mgr.filterByCategory("health");
    EXPECT_TRUE(result.empty());
}



TEST_F(ManagerTest, FilterByDateRangeIncludesBounds) {
    // Range covers all March expenses.
    const auto result = mgr.filterByDateRange("2026-03-01", "2026-03-31");
    EXPECT_EQ(result.size(), 3u);
    for (const auto& e : result) {
        EXPECT_GE(e.date, "2026-03-01");
        EXPECT_LE(e.date, "2026-03-31");
    }
}

TEST_F(ManagerTest, FilterByDateRangeExcludesOutside) {
    const auto result = mgr.filterByDateRange("2026-04-01", "2026-04-30");
    EXPECT_TRUE(result.empty());
}



TEST_F(ManagerTest, FilterByMonth) {
    const auto feb = mgr.filterByMonth("2026-02");
    ASSERT_EQ(feb.size(), 2u);
    for (const auto& e : feb) {
        EXPECT_EQ(e.yearMonth(), "2026-02");
    }
}



TEST_F(ManagerTest, SummariseTotal) {
    const auto s = mgr.summarise();
    // 12.50 + 80.00 + 500.00 + 25.00 + 15.00 = 632.50
    EXPECT_DOUBLE_EQ(s.total, 632.50);
    EXPECT_EQ(s.count, 5);
}

TEST_F(ManagerTest, SummariseByCategoryHasFoodEntry) {
    const auto s = mgr.summarise();
    ASSERT_TRUE(s.byCategory.count("food") > 0);
    // 12.50 + 15.00 = 27.50
    EXPECT_DOUBLE_EQ(s.byCategory.at("food"), 27.50);
}

TEST_F(ManagerTest, SummariseByMonth) {
    const auto s = mgr.summariseByMonth("2026-02");
    // 25.00 + 15.00 = 40.00
    EXPECT_DOUBLE_EQ(s.total, 40.00);
    EXPECT_EQ(s.count, 2);
}



TEST(ManagerEmptyTest, EmptyManagerIsEmpty) {
    ExpenseManager empty;
    EXPECT_TRUE(empty.empty());
    EXPECT_EQ(empty.size(), 0);
}

TEST(ManagerEmptyTest, SummariseEmptyReturnsZero) {
    ExpenseManager empty;
    const auto s = empty.summarise();
    EXPECT_DOUBLE_EQ(s.total, 0.0);
    EXPECT_EQ(s.count, 0);
    EXPECT_TRUE(s.byCategory.empty());
}
