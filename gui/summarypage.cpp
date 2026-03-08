#include "summarypage.h"
#include "theme.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QProgressBar>
#include <QDate>
#include <set>
#include <algorithm>

#include <QtCharts/QChart>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>

// ── Construction ─────────────────────────────────────────────────────────────

SummaryPage::SummaryPage(ExpenseTracker::ExpenseManager* mgr, QWidget* parent)
    : QWidget(parent), mgr_(mgr)
{
    buildUI();
}

// ── Build UI ──────────────────────────────────────────────────────────────────

void SummaryPage::buildUI() {
    auto* outerLay = new QVBoxLayout(this);
    outerLay->setContentsMargins(26, 22, 26, 22);
    outerLay->setSpacing(14);

    // ── Header ────────────────────────────────────────────────────────────────
    auto* hdr = new QLabel("Summary");
    hdr->setStyleSheet(
        "font-family: Georgia, serif; font-size: 22px; "
        "color: #1a1a1f; background: transparent;");
    outerLay->addWidget(hdr);

    // ── Month picker ──────────────────────────────────────────────────────────
    auto* pickerRow = new QWidget();
    pickerRow->setStyleSheet("background: solid;");
    auto* pickerLay = new QHBoxLayout(pickerRow);
    pickerLay->setContentsMargins(0, 0, 0, 0);
    pickerLay->setSpacing(10);

    auto* pickerLabel = new QLabel("Period:");
    pickerLabel->setStyleSheet(
        "font-size: 11px; color: #22222c; background: transparent;");
    pickerLay->addWidget(pickerLabel);

    monthCombo_ = new QComboBox();
    monthCombo_->setFixedHeight(36);
    monthCombo_->setMinimumWidth(180);
    pickerLay->addWidget(monthCombo_);
    pickerLay->addStretch();

    connect(monthCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SummaryPage::onMonthChanged);

    outerLay->addWidget(pickerRow);

    // ── Stat cards ────────────────────────────────────────────────────────────
    auto* statsRow = new QWidget();
    statsRow->setStyleSheet("font-size: 11px; color: #22222c; background: transparent;");
    auto* statsLay = new QHBoxLayout(statsRow);
    statsLay->setContentsMargins(0, 0, 0, 0);
    statsLay->setSpacing(14);

    statsLay->addWidget(makeStatCard("Total Spent",      &lblTotal_));
    statsLay->addWidget(makeStatCard("Transactions",     &lblCount_));
    statsLay->addWidget(makeStatCard("Avg per Item",     &lblAvg_));
    outerLay->addWidget(statsRow);

    // ── Content row: breakdown + donut ────────────────────────────────────────
    auto* contentRow = new QWidget();
    contentRow->setStyleSheet("background: transparent;");
    auto* contentLay = new QHBoxLayout(contentRow);
    contentLay->setContentsMargins(0, 0, 0, 0);
    contentLay->setSpacing(14);

    // Category breakdown panel
    auto* breakPanel = new QFrame();
    breakPanel->setObjectName("card");
    auto* breakLay = new QVBoxLayout(breakPanel);
    breakLay->setContentsMargins(18, 14, 18, 18);
    breakLay->setSpacing(6);

    auto* breakTitle = new QLabel("CATEGORY BREAKDOWN");
    breakTitle->setStyleSheet(
        "font-size: 10px; color: #5a5a72; letter-spacing: 2px; "
        "background: transparent;");
    breakLay->addWidget(breakTitle);

    auto* divider = new QFrame();
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("color: #1c1c26;");
    breakLay->addWidget(divider);

    auto* scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setStyleSheet("background: transparent; border: none;");

    breakdownArea_ = new QWidget();
    breakdownArea_->setStyleSheet("background: transparent;");
    scrollArea->setWidget(breakdownArea_);
    breakLay->addWidget(scrollArea);

    contentLay->addWidget(breakPanel, 3);

    // Donut chart panel
    auto* donutPanel = new QFrame();
    donutPanel->setObjectName("card");
    donutPanel->setMinimumWidth(280);
    auto* donutLay = new QVBoxLayout(donutPanel);
    donutLay->setContentsMargins(16, 14, 16, 16);

    auto* donutTitle = new QLabel("DISTRIBUTION");
    donutTitle->setStyleSheet(
        "font-size: 10px; color: #5a5a72; letter-spacing: 2px; "
        "background: transparent;");
    donutLay->addWidget(donutTitle);

    auto* div2 = new QFrame();
    div2->setFrameShape(QFrame::HLine);
    div2->setStyleSheet("color: #1c1c26;");
    donutLay->addWidget(div2);

    donutChart_ = new QChart();
    donutChart_->setBackgroundBrush(QColor("#faf8f5"));
    donutChart_->setBackgroundRoundness(0);
    donutChart_->legend()->setVisible(false);
    donutChart_->setMargins(QMargins(0, 0, 0, 0));

    donutView_ = new QChartView(donutChart_);
    donutView_->setRenderHint(QPainter::Antialiasing);
    donutView_->setStyleSheet("background: transparent; border: none;");
    donutLay->addWidget(donutView_);

    contentLay->addWidget(donutPanel, 2);
    outerLay->addWidget(contentRow, 1);
}

QWidget* SummaryPage::makeStatCard(const QString& label, QLabel** out) {
    auto* card = new QFrame();
    card->setObjectName("card");

    auto* lay = new QVBoxLayout(card);
    lay->setContentsMargins(18, 14, 18, 14);
    lay->setSpacing(4);

    auto* accent = new QFrame(card);
    accent->setFixedHeight(2);
    accent->setStyleSheet(
        "background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 #d4952a, stop:1 transparent); border: none;");

    auto* lbl = new QLabel(label.toUpper());
    lbl->setStyleSheet(
        "font-size: 9px; color: #5a5a72; "
        "letter-spacing: 2px; background: transparent;");

    auto* val = new QLabel("—");
    val->setStyleSheet(
    "font-family: Georgia, serif; font-size: 26px; "
    "color: #2a2420; background: transparent;");  
    

    lay->addWidget(accent);
    lay->addSpacing(4);
    lay->addWidget(lbl);
    lay->addWidget(val);
    lay->addStretch();
    *out = val;
    return card;
}

// ── Refresh ───────────────────────────────────────────────────────────────────

void SummaryPage::refresh() {
    populateMonthCombo();
    onMonthChanged();
}

void SummaryPage::populateMonthCombo() {
    const int prevIdx = monthCombo_->currentIndex();

    monthCombo_->blockSignals(true);
    monthCombo_->clear();
    monthCombo_->addItem("All Time", "");

    // Collect unique months from expenses
    std::set<std::string> months;
    for (const auto& e : mgr_->getAllExpenses())
        months.insert(e.yearMonth());

    for (auto it = months.rbegin(); it != months.rend(); ++it) {
        QDate d = QDate::fromString(
            QString::fromStdString(*it) + "-01", "yyyy-MM-dd");
        monthCombo_->addItem(
            d.toString("MMMM yyyy"),
            QString::fromStdString(*it));
    }

    // Restore selection if possible
    if (prevIdx > 0 && prevIdx < monthCombo_->count())
        monthCombo_->setCurrentIndex(prevIdx);

    monthCombo_->blockSignals(false);
}

void SummaryPage::onMonthChanged() {
    const QString month = monthCombo_->currentData().toString();

    ExpenseTracker::ExpenseSummary summary;
    if (month.isEmpty())
        summary = mgr_->summarise();
    else
        summary = mgr_->summariseByMonth(month.toStdString());

    updateCards(summary);
    updateBreakdown(summary);
    updateDonut(summary);
}

void SummaryPage::updateCards(const ExpenseTracker::ExpenseSummary& summary) {
    lblTotal_->setText(QString("₹%1").arg(summary.total, 0, 'f', 2));
    lblCount_->setText(QString::number(summary.count));
    const double avg = summary.count > 0 ? summary.total / summary.count : 0.0;
    lblAvg_->setText(QString("₹%1").arg(avg, 0, 'f', 2));
}

void SummaryPage::updateBreakdown(const ExpenseTracker::ExpenseSummary& summary) {
    // Clear old layout
    if (auto* old = breakdownArea_->layout()) {
        QLayoutItem* item;
        while ((item = old->takeAt(0)) != nullptr) {
            delete item->widget(); delete item;
        }
        delete old;
    }

    auto* lay = new QVBoxLayout(breakdownArea_);
    lay->setContentsMargins(0, 8, 0, 0);
    lay->setSpacing(10);

    if (summary.byCategory.empty()) {
        auto* empty = new QLabel("No data for this period.");
        empty->setStyleSheet(
            "color: #5a5a72; font-size: 12px; background: transparent;");
        lay->addWidget(empty);
        return;
    }

    const QStringList allCats = {
        "food","travel","rent","entertainment",
        "health","utilities","education","shopping","other"
    };

    // Sort categories by amount desc
    std::vector<std::pair<std::string,double>> sorted(
        summary.byCategory.begin(), summary.byCategory.end());
    std::sort(sorted.begin(), sorted.end(),
              [](const auto& a, const auto& b){ return a.second > b.second; });

    for (const auto& [cat, amt] : sorted) {
        const int cidx   = allCats.indexOf(QString::fromStdString(cat));
        const QColor col(cidx >= 0 ? Theme::CAT_COLORS[cidx] : Theme::CAT_COLORS.back());
        const QString icon = (cidx >= 0 && cidx < Theme::CAT_ICONS.size())
            ? Theme::CAT_ICONS[cidx] : "📦";
        const double pct = summary.total > 0 ? (amt / summary.total) * 100.0 : 0.0;

        auto* row = new QWidget();
        row->setStyleSheet("font-size: 11px; color: #22222c; background: solid;");
        auto* rowLay = new QVBoxLayout(row);
        rowLay->setContentsMargins(0, 0, 0, 0);
        rowLay->setSpacing(4);

        // Top line: icon + name + amount
        auto* topLine = new QWidget();
        topLine->setStyleSheet("background: transparent;");
        auto* topLay = new QHBoxLayout(topLine);
        topLay->setContentsMargins(0, 0, 0, 0);

        auto* catName = new QLabel(
            icon + "  " + QString::fromStdString(cat));
        catName->setStyleSheet("font-size: 12px; color: #2a2420; background: transparent;");
        topLay->addWidget(catName);
        topLay->addStretch();

        auto* amtLbl = new QLabel(
            QString("₹%1").arg(amt, 0, 'f', 2) +
            QString("  <span style='color:#5a5a72; font-size:10px;'>"
                    "(%1%)</span>").arg(pct, 0, 'f', 1));
        amtLbl->setStyleSheet(
            "font-family: Georgia, serif; font-size: 13px; "
            "color: #d4952a; background: transparent;");
        amtLbl->setTextFormat(Qt::RichText);
        topLay->addWidget(amtLbl);

        rowLay->addWidget(topLine);

        // Progress bar
        auto* bar = new QProgressBar();
        bar->setRange(0, 1000);
        bar->setValue(static_cast<int>(pct * 10));
        bar->setTextVisible(false);
        bar->setFixedHeight(4);
        bar->setStyleSheet(QString(
            "QProgressBar { background: #1c1c26; border-radius: 2px; border: none; }"
            "QProgressBar::chunk { background: %1; border-radius: 2px; }")
            .arg(col.name()));
        rowLay->addWidget(bar);
        lay->addWidget(row);
    }

    lay->addStretch();
}

void SummaryPage::updateDonut(const ExpenseTracker::ExpenseSummary& summary) {
    donutChart_->removeAllSeries();
    if (summary.byCategory.empty()) return;

    const QStringList allCats = {
        "food","travel","rent","entertainment",
        "health","utilities","education","shopping","other"
    };

    auto* series = new QPieSeries();
    series->setHoleSize(0.58);
    series->setPieSize(0.88);

    for (const auto& [cat, amt] : summary.byCategory) {
        auto* slice = series->append(QString::fromStdString(cat), amt);
        const int cidx = allCats.indexOf(QString::fromStdString(cat));
        slice->setColor(QColor(cidx >= 0 ? Theme::CAT_COLORS[cidx]
                                         : Theme::CAT_COLORS.back()));
        slice->setBorderWidth(2);
        slice->setBorderColor(QColor("#cdb49b"));
        slice->setLabelVisible(false);
    }

    donutChart_->addSeries(series);
}
