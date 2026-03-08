#include "dashboardpage.h"
#include "theme.h"

#include <QScrollArea>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QDate>
#include <QGraphicsDropShadowEffect>
#include <algorithm>
#include <map>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>

// ── Helpers ───────────────────────────────────────────────────────────────────

static void addShadow(QWidget* w, int blur = 18, int dy = 4) {
    auto* shadow = new QGraphicsDropShadowEffect(w);
    shadow->setBlurRadius(blur);
    shadow->setOffset(0, dy);
    shadow->setColor(QColor(0, 0, 0, 35));
    w->setGraphicsEffect(shadow);
}

static QFrame* makeDivider() {
    auto* d = new QFrame();
    d->setFrameShape(QFrame::HLine);
    d->setStyleSheet("color: #1e1e2a;");
    d->setFixedHeight(1);
    return d;
}

static QLabel* makeLabel(const QString& text, const QString& style) {
    auto* l = new QLabel(text);
    l->setStyleSheet(style + " background: transparent;");
    return l;
}

// ── Construction ─────────────────────────────────────────────────────────────

DashboardPage::DashboardPage(ExpenseTracker::ExpenseManager* mgr, QWidget* parent)
    : QWidget(parent), mgr_(mgr)
{
    buildUI();
}

// ── Build UI ──────────────────────────────────────────────────────────────────

void DashboardPage::buildUI() {
    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");

    auto* container = new QWidget();
    container->setStyleSheet("background: transparent;");
    auto* lay = new QVBoxLayout(container);
    lay->setContentsMargins(26, 22, 26, 26);
    lay->setSpacing(16);

    // ── Page header ───────────────────────────────────────────────────────────
    auto* header = makeLabel("Dashboard",
        "font-family: Georgia, serif; font-size: 22px; color: #161616;");
    auto* subHdr = makeLabel(
        QDate::currentDate().toString("dddd, dd MMMM yyyy"),
        "font-size: 11px; color: #111111;");
    lay->addWidget(header);
    lay->addWidget(subHdr);
    lay->addSpacing(4);

    // ── Stat cards row ────────────────────────────────────────────────────────
    auto* statsRow = new QWidget();
    auto* statsLay = new QHBoxLayout(statsRow);
    statsLay->setContentsMargins(0, 0, 0, 0);
    statsLay->setSpacing(14);

    statsLay->addWidget(makeStatCard("Total Spent",  &lblTotal_));
    statsLay->addWidget(makeStatCard("This Month",   &lblMonth_,  &lblMonthSub_));
    statsLay->addWidget(makeStatCard("Transactions", &lblCount_));
    statsLay->addWidget(makeStatCard("Top Category", &lblTopCat_, &lblTopSub_));
    lay->addWidget(statsRow);

    // ── Charts row ────────────────────────────────────────────────────────────
    auto* chartsRow = new QWidget();
    auto* chartsLay = new QHBoxLayout(chartsRow);
    chartsLay->setContentsMargins(0, 0, 0, 0);
    chartsLay->setSpacing(14);

    // ── Donut chart panel ─────────────────────────────────────────────────────
    auto* donutPanel = new QFrame();
    donutPanel->setObjectName("card");
    donutPanel->setMinimumHeight(300);
    auto* donutLay = new QVBoxLayout(donutPanel);
    donutLay->setContentsMargins(16, 14, 16, 16);

    auto* donutTitle = makeLabel("SPENDING BY CATEGORY",
        "font-size: 10px; color: #5a5a72; letter-spacing: 2px;");
    donutLay->addWidget(donutTitle);
    donutLay->addWidget(makeDivider());

    donutChart_ = new QChart();
    donutChart_->setBackgroundBrush(QColor("#faf8f5"));
    donutChart_->setBackgroundRoundness(0);
    donutChart_->legend()->setVisible(false);
    donutChart_->setMargins(QMargins(0, 0, 0, 0));

    donutView_ = new QChartView(donutChart_);
    donutView_->setRenderHint(QPainter::Antialiasing);
    donutView_->setStyleSheet("background: transparent; border: none;");
    donutView_->setMinimumHeight(220);
    donutLay->addWidget(donutView_);

    chartsLay->addWidget(donutPanel, 4);
    addShadow(donutPanel);

    // ── Recent expenses panel ─────────────────────────────────────────────────
    auto* recentPanel = new QFrame();
    recentPanel->setObjectName("card");
    auto* recentLay = new QVBoxLayout(recentPanel);
    recentLay->setContentsMargins(16, 14, 16, 16);

    auto* recentTitle = makeLabel("RECENT EXPENSES",
        "font-size: 10px; color: #8a8070; letter-spacing: 2px;");
    recentLay->addWidget(recentTitle);
    recentLay->addWidget(makeDivider());

    recentContainer_ = new QWidget();
    recentContainer_->setStyleSheet("background: transparent;");
    recentLay->addWidget(recentContainer_);
    recentLay->addStretch();

    chartsLay->addWidget(recentPanel, 5);
    addShadow(recentPanel);
    lay->addWidget(chartsRow);

    // ── Monthly trend panel ───────────────────────────────────────────────────
    auto* barPanel = new QFrame();
    barPanel->setObjectName("card");
    auto* barLay = new QVBoxLayout(barPanel);
    barLay->setContentsMargins(16, 14, 16, 16);

    auto* barTitle = makeLabel("MONTHLY SPENDING TREND",
        "font-size: 10px; color: #8a8070; letter-spacing: 2px;");
    barLay->addWidget(barTitle);
    barLay->addWidget(makeDivider());

    barChart_ = new QChart();
    barChart_->setBackgroundBrush(QColor("#faf8f5"));
    barChart_->setBackgroundRoundness(0);
    barChart_->legend()->setVisible(false);
    barChart_->setMargins(QMargins(4, 4, 4, 4));

    barView_ = new QChartView(barChart_);
    barView_->setRenderHint(QPainter::Antialiasing);
    barView_->setStyleSheet("background: transparent; border: none;");
    barView_->setMinimumHeight(180);
    barLay->addWidget(barView_);

    lay->addWidget(barPanel);
    addShadow(barPanel);

    scroll->setWidget(container);

    auto* outerLay = new QVBoxLayout(this);
    outerLay->setContentsMargins(0, 0, 0, 0);
    outerLay->addWidget(scroll);
}

// ── Stat card factory ─────────────────────────────────────────────────────────

QWidget* DashboardPage::makeStatCard(const QString& label,
                                      QLabel** valueOut,
                                      QLabel** subOut)
{
    auto* card = new QFrame();
    card->setObjectName("card");
    card->setMinimumHeight(100);

    auto* lay = new QVBoxLayout(card);
    lay->setContentsMargins(18, 14, 18, 14);
    lay->setSpacing(4);

    // Gold top accent line (painted manually via stylesheet border-top isn't
    // directly supported, so we use a thin frame).
    auto* accent = new QFrame(card);
    accent->setFixedHeight(2);
    accent->setStyleSheet(
        "background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 #c4956a, stop:1 transparent);"
        "border: none;");

    auto* lblLabel = makeLabel(label.toUpper(),
        "font-size: 9px; color: #8a7f76; letter-spacing: 2px;");

    auto* lblValue = new QLabel("—");
    lblValue->setStyleSheet(
        "font-family: Georgia, serif; font-size: 26px; "
        "color: #2a2420; background: transparent;");

    lay->addWidget(accent);
    lay->addSpacing(4);
    lay->addWidget(lblLabel);
    lay->addWidget(lblValue);

    if (subOut) {
        auto* sub = makeLabel("", "font-size: 10px; color: #8a7f76;");
        lay->addWidget(sub);
        *subOut = sub;
    }

    lay->addStretch();
    *valueOut = lblValue;
    addShadow(card, 14, 3);
    return card;
}

// ── Refresh ───────────────────────────────────────────────────────────────────

void DashboardPage::refresh() {
    updateStatCards();
    updateDonutChart();
    updateBarChart();
    updateRecentList();
}

void DashboardPage::updateStatCards() {
    const auto summary = mgr_->summarise();

    lblTotal_->setText(QString("₹%1").arg(summary.total, 0, 'f', 2));
    lblCount_->setText(QString::number(summary.count));

    // This month
    const QString ym = QDate::currentDate().toString("yyyy-MM");
    const auto monthSummary = mgr_->summariseByMonth(ym.toStdString());
    lblMonth_->setText(QString("₹%1").arg(monthSummary.total, 0, 'f', 2));
    if (lblMonthSub_)
        lblMonthSub_->setText(QDate::currentDate().toString("MMMM yyyy"));

    // Top category
    if (!summary.byCategory.empty()) {
        auto it = std::max_element(summary.byCategory.begin(),
                                   summary.byCategory.end(),
                                   [](const auto& a, const auto& b) {
                                       return a.second < b.second;
                                   });
        lblTopCat_->setText(QString::fromStdString(it->first));
        if (lblTopSub_)
            lblTopSub_->setText(QString("₹%1").arg(it->second, 0, 'f', 2));
    } else {
        lblTopCat_->setText("—");
    }
}

void DashboardPage::updateDonutChart() {
    donutChart_->removeAllSeries();

    const auto summary = mgr_->summarise();
    if (summary.byCategory.empty()) return;

    auto* series = new QPieSeries();
    series->setHoleSize(0.55);
    series->setPieSize(0.85);

    const QStringList allCats = {
        "food","travel","rent","entertainment",
        "health","utilities","education","shopping","other"
    };

    int colorIdx = 0;
    for (const auto& [cat, amt] : summary.byCategory) {
        auto* slice = series->append(QString::fromStdString(cat), amt);
        int cidx = allCats.indexOf(QString::fromStdString(cat));
        QColor col(cidx >= 0 ? Theme::CAT_COLORS[cidx] : Theme::CAT_COLORS.back());
        slice->setColor(col);
        slice->setBorderWidth(2);
        slice->setBorderColor(QColor("#faf8f5"));
        slice->setLabelVisible(false);
        colorIdx++;
    }

    donutChart_->addSeries(series);
}

void DashboardPage::updateBarChart() {
    barChart_->removeAllSeries();
    // Remove all existing axes properly
    const auto axes = barChart_->axes();
    for (auto* ax : axes) barChart_->removeAxis(ax);

    const auto all = mgr_->getAllExpenses();
    std::map<std::string, double> byMonth;
    for (const auto& e : all) {
        byMonth[e.yearMonth()] += e.amount;
    }

    if (byMonth.empty()) return;

    // Take last 8 months
    QStringList cats;
    QList<double> vals;
    int skip = std::max(0, (int)byMonth.size() - 8);
    int i = 0;
    for (const auto& [ym, total] : byMonth) {
        if (i++ < skip) continue;
        // Format YYYY-MM → "Mar '26"
        QDate d = QDate::fromString(
            QString::fromStdString(ym) + "-01", "yyyy-MM-dd");
        cats << d.toString("MMM ''yy");
        vals << total;
    }

    auto* set = new QBarSet("Spending");
    set->setColor(QColor("#c4956a"));
    set->setBorderColor(Qt::transparent);
    for (double v : vals) *set << v;

    auto* series = new QBarSeries();
    series->append(set);
    series->setBarWidth(0.55);
    barChart_->addSeries(series);

    auto* axisX = new QBarCategoryAxis();
    axisX->append(cats);
    axisX->setLabelsColor(QColor("#8a8070"));
    axisX->setGridLineVisible(false);
    axisX->setLinePen(QPen(QColor("#ddd8d0")));

    auto* axisY = new QValueAxis();
    axisY->setLabelsColor(QColor("#8a8070"));
    axisY->setGridLinePen(QPen(QColor("#ddd8d0"), 1, Qt::DotLine));
    axisY->setLinePen(QPen(Qt::transparent));
    axisY->setLabelFormat("Rs.%.0f");
    axisY->setTitleVisible(false);

    barChart_->addAxis(axisX, Qt::AlignBottom);
    barChart_->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisX);
    series->attachAxis(axisY);
}

void DashboardPage::updateRecentList() {
    // Clear old widgets
    auto* oldLay = recentContainer_->layout();
    if (oldLay) {
        QLayoutItem* item;
        while ((item = oldLay->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete oldLay;
    }

    auto* lay = new QVBoxLayout(recentContainer_);
    lay->setContentsMargins(0, 8, 0, 0);
    lay->setSpacing(0);

    const QStringList allCats = {
        "food","travel","rent","entertainment",
        "health","utilities","education","shopping","other"
    };

    auto recent = mgr_->getAllExpenses();
    // Sort by id desc (most recently added first)
    std::sort(recent.begin(), recent.end(),
              [](const auto& a, const auto& b){ return a.id > b.id; });
    if (recent.size() > 7) recent.resize(7);

    if (recent.empty()) {
        auto* empty = new QLabel("No expenses yet.");
        empty->setStyleSheet("color: #5a5a72; font-size: 12px; "
                             "padding: 20px; background: transparent;");
        lay->addWidget(empty);
        return;
    }

    for (const auto& e : recent) {
        auto* row = new QWidget();
        row->setStyleSheet(
            "QWidget { background: transparent; }"
            "QWidget:hover { background: rgba(0,0,0,0.02); border-radius:6px; }");
        auto* rowLay = new QHBoxLayout(row);
        rowLay->setContentsMargins(4, 6, 4, 6);
        rowLay->setSpacing(10);

        // Icon
        int cidx = allCats.indexOf(QString::fromStdString(e.category));
        QString icon = (cidx >= 0 && cidx < Theme::CAT_ICONS.size())
            ? Theme::CAT_ICONS[cidx] : "📦";

        auto* iconLbl = new QLabel(icon);
        iconLbl->setFixedSize(32, 32);
        iconLbl->setAlignment(Qt::AlignCenter);
        iconLbl->setStyleSheet(
            "background: #ede9e4; border-radius: 8px; font-size: 14px;");
        rowLay->addWidget(iconLbl);

        // Text block
        auto* textBlock = new QWidget();
        textBlock->setStyleSheet("background: transparent;");
        auto* textLay = new QVBoxLayout(textBlock);
        textLay->setContentsMargins(0, 0, 0, 0);
        textLay->setSpacing(1);

        auto* desc = new QLabel(
            QString::fromStdString(e.description).left(30));
        desc->setStyleSheet(
            "font-size: 12px; color: #2a2420; background: transparent;");

        auto* meta = new QLabel(
            QString::fromStdString(e.date) + "  ·  " +
            QString::fromStdString(e.category));
        meta->setStyleSheet(
            "font-size: 10px; color: #8a7f76; background: transparent;");

        textLay->addWidget(desc);
        textLay->addWidget(meta);
        rowLay->addWidget(textBlock);
        rowLay->addStretch();

        // Amount
        auto* amt = new QLabel(
            QString("₹%1").arg(e.amount, 0, 'f', 2));
        amt->setStyleSheet(
            "font-family: Georgia, serif; font-size: 14px; "
            "color: #9a6a3e; background: transparent;");
        rowLay->addWidget(amt);

        lay->addWidget(row);
        lay->addWidget(makeDivider());
    }

    lay->addStretch();
}
