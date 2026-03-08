#pragma once

#include <QWidget>
#include <QLabel>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>

#include "expense_manager.h"

/**
 * @file dashboardpage.h
 * @brief Dashboard page: stat cards, donut chart, bar trend chart, recent list.
 */
class DashboardPage : public QWidget {
    Q_OBJECT
public:
    explicit DashboardPage(ExpenseTracker::ExpenseManager* mgr,
                           QWidget* parent = nullptr);

    void refresh();

private:
    void buildUI();
    void updateStatCards();
    void updateDonutChart();
    void updateBarChart();
    void updateRecentList();

    QWidget* makeStatCard(const QString& label,
                          QLabel** valueOut,
                          QLabel** subOut = nullptr);

    ExpenseTracker::ExpenseManager* mgr_;

    // Stat card value labels
    QLabel* lblTotal_    {nullptr};
    QLabel* lblMonth_    {nullptr};
    QLabel* lblCount_    {nullptr};
    QLabel* lblTopCat_   {nullptr};
    QLabel* lblMonthSub_ {nullptr};
    QLabel* lblTopSub_   {nullptr};

    // Charts
    QChartView*  donutView_  {nullptr};
    QChartView*  barView_    {nullptr};
    QPieSeries*  pieSeries_  {nullptr};
    QChart*      donutChart_ {nullptr};
    QChart*      barChart_   {nullptr};

    // Recent list container
    QWidget* recentContainer_ {nullptr};
};
