#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QDateEdit>

#include "expense_manager.h"
#include "storage.h"

/**
 * @file expensespage.h
 * @brief Full expense table with live search, category filter,
 *        date-range filter, sort, and per-row delete.
 */
class ExpensesPage : public QWidget {
    Q_OBJECT
public:
    explicit ExpensesPage(ExpenseTracker::ExpenseManager* mgr,
                          QWidget* parent = nullptr);
    void refresh();

private slots:
    void applyFilters();
    void onDeleteClicked(int expenseId);

private:
    void buildUI();
    void populateTable(const std::vector<ExpenseTracker::Expense>& expenses);

    ExpenseTracker::ExpenseManager* mgr_;

    QLineEdit*    searchEdit_    {nullptr};
    QComboBox*    catFilter_     {nullptr};
    QComboBox*    sortCombo_     {nullptr};
    QDateEdit*    dateFrom_      {nullptr};
    QDateEdit*    dateTo_        {nullptr};
    QTableWidget* table_         {nullptr};
    QLabel*       footerLbl_     {nullptr};
};
