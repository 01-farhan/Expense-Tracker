#include "expensespage.h"
#include "mainwindow.h"
#include "theme.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QLabel>
#include <QDate>
#include <algorithm>



ExpensesPage::ExpensesPage(ExpenseTracker::ExpenseManager* mgr, QWidget* parent)
    : QWidget(parent), mgr_(mgr)
{
    buildUI();
}



void ExpensesPage::buildUI() {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(26, 22, 26, 22);
    lay->setSpacing(14);

    
    auto* hdr = new QLabel("All Expenses");
    hdr->setStyleSheet(
        "font-family: Georgia, serif; font-size: 22px; "
        "color: #131313; background: transparent;");
    lay->addWidget(hdr);

    
    auto* toolbar = new QWidget();
    toolbar->setStyleSheet("background: transparent;");
    auto* tbLay = new QHBoxLayout(toolbar);
    tbLay->setContentsMargins(0, 0, 0, 0);
    tbLay->setSpacing(10);

    // Search
    searchEdit_ = new QLineEdit();
    searchEdit_->setPlaceholderText("🔍  Search description...");
    searchEdit_->setFixedHeight(36);
    searchEdit_->setMinimumWidth(200);
    connect(searchEdit_, &QLineEdit::textChanged,
            this, &ExpensesPage::applyFilters);
    tbLay->addWidget(searchEdit_, 2);

    // Category filter
    catFilter_ = new QComboBox();
    catFilter_->setFixedHeight(36);
    catFilter_->addItem("All Categories", "");
    for (const auto& c : ExpenseTracker::VALID_CATEGORIES)
        catFilter_->addItem(
            QString::fromStdString(c[0] >= 'a' && c[0] <= 'z'
                ? std::string(1, (char)(c[0]-32)) + c.substr(1) : c),
            QString::fromStdString(c));
    connect(catFilter_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ExpensesPage::applyFilters);
    tbLay->addWidget(catFilter_);

    // Date from / to
    dateFrom_ = new QDateEdit(QDate(2020, 1, 1));
    dateFrom_->setCalendarPopup(true);
    dateFrom_->setFixedHeight(36);
    dateFrom_->setDisplayFormat("dd MMM yyyy");
    connect(dateFrom_, &QDateEdit::dateChanged,
            this, &ExpensesPage::applyFilters);

    dateTo_ = new QDateEdit(QDate::currentDate());
    dateTo_->setCalendarPopup(true);
    dateTo_->setFixedHeight(36);
    dateTo_->setDisplayFormat("dd MMM yyyy");
    connect(dateTo_, &QDateEdit::dateChanged,
            this, &ExpensesPage::applyFilters);

    tbLay->addWidget(new QLabel("From:"));
    tbLay->addWidget(dateFrom_);
    tbLay->addWidget(new QLabel("To:"));
    tbLay->addWidget(dateTo_);

    // Sort
    sortCombo_ = new QComboBox();
    sortCombo_->setFixedHeight(36);
    sortCombo_->addItem("Default order",  0);
    sortCombo_->addItem("Date ↑",         1);
    sortCombo_->addItem("Date ↓",         2);
    sortCombo_->addItem("Amount ↑",       3);
    sortCombo_->addItem("Amount ↓",       4);
    connect(sortCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ExpensesPage::applyFilters);
    tbLay->addWidget(sortCombo_);

    lay->addWidget(toolbar);

    
    table_ = new QTableWidget(0, 6);
    table_->setHorizontalHeaderLabels(
        {"ID", "Date", "Category", "Description", "Amount", ""});
    table_->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    table_->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    table_->setColumnWidth(0, 55);
    table_->setColumnWidth(1, 105);
    table_->setColumnWidth(2, 130);
    table_->setColumnWidth(4, 110);
    table_->setColumnWidth(5, 90);
    table_->verticalHeader()->setVisible(false);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setShowGrid(false);
    table_->setAlternatingRowColors(false);
    table_->setFocusPolicy(Qt::NoFocus);
    table_->verticalHeader()->setDefaultSectionSize(42);
    lay->addWidget(table_);

    
    footerLbl_ = new QLabel("");
    footerLbl_->setStyleSheet(
        "font-size: 10px; color: #5a5a72; background: transparent;");
    lay->addWidget(footerLbl_);
}



void ExpensesPage::populateTable(
    const std::vector<ExpenseTracker::Expense>& expenses)
{
    table_->setRowCount(0);

    const QStringList allCats = {
        "food","travel","rent","entertainment",
        "health","utilities","education","shopping","other"
    };

    double total = 0.0;
    for (const auto& e : expenses) {
        int row = table_->rowCount();
        table_->insertRow(row);

        // ID
        auto* idItem = new QTableWidgetItem(QString("#%1").arg(e.id));
        idItem->setForeground(QColor(Theme::MUTED));
        idItem->setTextAlignment(Qt::AlignCenter);
        table_->setItem(row, 0, idItem);

        // Date
        auto* dateItem = new QTableWidgetItem(
            QString::fromStdString(e.date));
        dateItem->setForeground(QColor(Theme::MUTED));
        table_->setItem(row, 1, dateItem);

        // Category pill (using colored label in a widget)
        int cidx = allCats.indexOf(QString::fromStdString(e.category));
        QColor col(cidx >= 0 ? Theme::CAT_COLORS[cidx] : Theme::CAT_COLORS.back());
        QString icon = (cidx >= 0 && cidx < Theme::CAT_ICONS.size())
            ? Theme::CAT_ICONS[cidx] : "📦";

        auto* catLbl = new QLabel(icon + "  " +
            QString::fromStdString(e.category));
        catLbl->setAlignment(Qt::AlignCenter);
        catLbl->setStyleSheet(QString(
            "background: %1; color: %2; "
            "border-radius: 5px; padding: 3px 8px; font-size: 11px;")
            .arg(col.name() + "22")   
            .arg(col.name()));
        auto* cellWidget = new QWidget();
        auto* cellLay = new QHBoxLayout(cellWidget);
        cellLay->setContentsMargins(6, 0, 6, 0);
        cellLay->addWidget(catLbl);
        table_->setCellWidget(row, 2, cellWidget);

        // Description
        auto* descItem = new QTableWidgetItem(
            QString::fromStdString(e.description));
        table_->setItem(row, 3, descItem);

        // Amount
        auto* amtItem = new QTableWidgetItem(
            QString("₹%1").arg(e.amount, 0, 'f', 2));
        amtItem->setForeground(QColor(Theme::GOLD));
        amtItem->setFont(QFont("Georgia", 13));
        amtItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        table_->setItem(row, 4, amtItem);

        // Delete button
        auto* delBtn = new QPushButton("✕  Delete");
        delBtn->setObjectName("btnDanger");
        delBtn->setCursor(Qt::PointingHandCursor);
        const int eid = e.id;
        connect(delBtn, &QPushButton::clicked, this,
                [this, eid]() { onDeleteClicked(eid); });

        auto* btnWidget = new QWidget();
        auto* btnLay    = new QHBoxLayout(btnWidget);
        btnLay->setContentsMargins(4, 0, 4, 0);
        btnLay->addWidget(delBtn);
        table_->setCellWidget(row, 5, btnWidget);

        total += e.amount;
    }

    footerLbl_->setText(
        QString("%1 expense(s)  ·  Total: ₹%2")
            .arg(expenses.size())
            .arg(total, 0, 'f', 2));
}



void ExpensesPage::applyFilters() {
    const QString search  = searchEdit_->text().trimmed().toLower();
    const QString cat     = catFilter_->currentData().toString();
    const QDate   dFrom   = dateFrom_->date();
    const QDate   dTo     = dateTo_->date();
    const int     sortKey = sortCombo_->currentData().toInt();

    auto expenses = mgr_->getAllExpenses();

    // Apply filters
    expenses.erase(
        std::remove_if(expenses.begin(), expenses.end(),
            [&](const ExpenseTracker::Expense& e) {
                if (!cat.isEmpty() &&
                    e.category != cat.toStdString())   return true;

                if (!search.isEmpty() &&
                    !QString::fromStdString(e.description)
                         .toLower().contains(search))  return true;

                QDate d = QDate::fromString(
                    QString::fromStdString(e.date), "yyyy-MM-dd");
                if (d < dFrom || d > dTo)               return true;

                return false;
            }),
        expenses.end());

    // Sort
    switch (sortKey) {
        case 1: std::sort(expenses.begin(), expenses.end(),
                    [](const auto& a, const auto& b){ return a.date < b.date; }); break;
        case 2: std::sort(expenses.begin(), expenses.end(),
                    [](const auto& a, const auto& b){ return a.date > b.date; }); break;
        case 3: std::sort(expenses.begin(), expenses.end(),
                    [](const auto& a, const auto& b){ return a.amount < b.amount; }); break;
        case 4: std::sort(expenses.begin(), expenses.end(),
                    [](const auto& a, const auto& b){ return a.amount > b.amount; }); break;
        default: break;
    }

    populateTable(expenses);
}



void ExpensesPage::onDeleteClicked(int expenseId) {
    auto found = mgr_->findById(expenseId);
    if (!found) return;

    const auto reply = QMessageBox::question(
        this, "Confirm Delete",
        QString("Delete expense #%1?\n\n\"%2\"  ₹%3")
            .arg(expenseId)
            .arg(QString::fromStdString(found->description))
            .arg(found->amount, 0, 'f', 2),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (reply != QMessageBox::Yes) return;

    mgr_->deleteExpense(expenseId);

    // Persist via MainWindow's storage
    if (auto* mw = qobject_cast<MainWindow*>(window())) {
        mw->refreshAll();
    } else {
        applyFilters(); // fallback
    }
}



void ExpensesPage::refresh() {
    applyFilters();
}
