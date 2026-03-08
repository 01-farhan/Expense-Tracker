#pragma once

#include <QWidget>
#include <QLabel>
#include <QComboBox>
#include <QFrame>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>

#include "expense_manager.h"

/**
 * @file summarypage.h
 * @brief Monthly summary page: totals, category breakdown, donut chart.
 */
class SummaryPage : public QWidget {
    Q_OBJECT
public:
    explicit SummaryPage(ExpenseTracker::ExpenseManager* mgr,
                         QWidget* parent = nullptr);
    void refresh();

private slots:
    void onMonthChanged();

private:
    void buildUI();
    void updateCards(const ExpenseTracker::ExpenseSummary& summary);
    void updateBreakdown(const ExpenseTracker::ExpenseSummary& summary);
    void updateDonut(const ExpenseTracker::ExpenseSummary& summary);
    void populateMonthCombo();

    QWidget* makeStatCard(const QString& label, QLabel** out);

    ExpenseTracker::ExpenseManager* mgr_;

    QComboBox*  monthCombo_   {nullptr};
    QLabel*     lblTotal_     {nullptr};
    QLabel*     lblCount_     {nullptr};
    QLabel*     lblAvg_       {nullptr};
    QWidget*    breakdownArea_{nullptr};
    QChartView* donutView_    {nullptr};
    QChart*     donutChart_   {nullptr};
};
