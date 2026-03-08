#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <QLabel>
#include <memory>

#include "expense_manager.h"
#include "storage.h"


class DashboardPage;
class ExpensesPage;
class AddExpensePage;
class SummaryPage;

/**
 * @file mainwindow.h
 * @brief Top-level application window.
 *
 * Hosts a fixed left sidebar for navigation and a QStackedWidget
 * that swaps between the four main pages.
 *
 * Owns the ExpenseManager and Storage instances.  All pages receive
 * a raw pointer to the manager and call refreshData() on the window
 * whenever they mutate state so the whole UI stays in sync.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

    
    void refreshAll();

    ExpenseTracker::ExpenseManager* manager() { return manager_.get(); }

private slots:
    void navigateTo(int pageIndex);

private:
    void buildSidebar(QWidget* sidebar);
    void buildPages();
    void applyGoldAccent(QPushButton* btn, bool active);

    
    std::unique_ptr<ExpenseTracker::ExpenseManager> manager_;
    std::unique_ptr<ExpenseTracker::Storage>        storage_;

    
    QStackedWidget* stack_{nullptr};

    
    QList<QPushButton*> navBtns_;

    
    DashboardPage*  dashPage_{nullptr};
    ExpensesPage*   expPage_{nullptr};
    AddExpensePage* addPage_{nullptr};
    SummaryPage*    sumPage_{nullptr};

    int currentPage_{0};
};
