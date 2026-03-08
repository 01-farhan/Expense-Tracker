#include "mainwindow.h"
#include "theme.h"
#include "dashboardpage.h"
#include "expensespage.h"
#include "addexpensepage.h"
#include "summarypage.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QLabel>
#include <QDateTime>
#include <QDir>
#include <QCoreApplication>
#include <filesystem>

namespace fs = std::filesystem;

// ── Helpers ───────────────────────────────────────────────────────────────────

static std::string resolveDataPath() {
    // Look for data/expenses.json relative to the executable.
    fs::path exeDir = fs::path(
        QCoreApplication::applicationDirPath().toStdString());

    // Walk up until we find the data/ directory (handles build subfolders).
    fs::path candidate = exeDir;
    for (int i = 0; i < 4; ++i) {
        fs::path dataPath = candidate / "data" / "expenses.json";
        if (fs::exists(dataPath.parent_path())) {
            return dataPath.string();
        }
        candidate = candidate.parent_path();
    }
    // Fallback: create beside exe.
    return (exeDir / "data" / "expenses.json").string();
}

// ── Construction ─────────────────────────────────────────────────────────────

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Expense Tracker");
    setMinimumSize(1100, 700);
    resize(1260, 780);

    // ── Load data ─────────────────────────────────────────────────────────────
    const std::string dataPath = resolveDataPath();
    storage_ = std::make_unique<ExpenseTracker::Storage>(dataPath);

    try {
        auto expenses = storage_->load();
        manager_ = std::make_unique<ExpenseTracker::ExpenseManager>(
            std::move(expenses));
    } catch (...) {
        manager_ = std::make_unique<ExpenseTracker::ExpenseManager>();
    }

    // ── Root widget ───────────────────────────────────────────────────────────
    auto* root   = new QWidget(this);
    auto* rootLay = new QHBoxLayout(root);
    rootLay->setContentsMargins(0, 0, 0, 0);
    rootLay->setSpacing(0);
    setCentralWidget(root);

    // ── Sidebar ───────────────────────────────────────────────────────────────
    auto* sidebar = new QFrame(root);
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(210);
    buildSidebar(sidebar);
    rootLay->addWidget(sidebar);

    // ── Pages stack ───────────────────────────────────────────────────────────
    stack_ = new QStackedWidget(root);
    rootLay->addWidget(stack_);
    buildPages();

    navigateTo(0);  // Start on Dashboard
}

// ── Sidebar ───────────────────────────────────────────────────────────────────

void MainWindow::buildSidebar(QWidget* sidebar) {
    auto* lay = new QVBoxLayout(sidebar);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    // ── Logo block ────────────────────────────────────────────────────────────
    auto* logoBlock = new QWidget(sidebar);
    logoBlock->setFixedHeight(88);
    auto* logoLay = new QVBoxLayout(logoBlock);
    logoLay->setContentsMargins(20, 22, 20, 16);

    auto* logoIcon = new QLabel("💰");
    logoIcon->setStyleSheet("font-size: 22px; background: transparent;");
    auto* logoTitle = new QLabel("Expense Tracker");
    logoTitle->setStyleSheet(
        "font-size: 14px; font-family: Georgia, serif; "
        "color: #2a2420; background: transparent;");
    auto* logoSub = new QLabel("PERSONAL FINANCE");
    logoSub->setStyleSheet(
        "font-size: 9px; color: #8a7f76; letter-spacing: 2px; "
        "background: transparent;");

    logoLay->addWidget(logoIcon);
    logoLay->addWidget(logoTitle);
    logoLay->addWidget(logoSub);
    lay->addWidget(logoBlock);

    // Divider
    auto* divider = new QFrame(sidebar);
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("color: #1c1c26;");
    lay->addWidget(divider);
    lay->addSpacing(12);

    // ── Nav items ─────────────────────────────────────────────────────────────
    struct NavItem { QString icon; QString label; };
    const QList<NavItem> items = {
        {"◈",  "Dashboard"},
        {"≡",  "Expenses"},
        {"＋", "Add Expense"},
        {"◉",  "Summary"},
    };

    auto* navContainer = new QWidget(sidebar);
    auto* navLay       = new QVBoxLayout(navContainer);
    navLay->setContentsMargins(10, 0, 10, 0);
    navLay->setSpacing(3);

    for (int i = 0; i < items.size(); ++i) {
        auto* btn = new QPushButton(
            items[i].icon + "  " + items[i].label, navContainer);
        btn->setObjectName("navBtn");
        btn->setFixedHeight(40);
        btn->setProperty("active", false);
        btn->setCursor(Qt::PointingHandCursor);

        const int idx = i;
        connect(btn, &QPushButton::clicked, this,
                [this, idx]() { navigateTo(idx); });

        navBtns_.append(btn);
        navLay->addWidget(btn);
    }

    navLay->addStretch();
    lay->addWidget(navContainer);
    lay->addStretch();

    // ── Footer ────────────────────────────────────────────────────────────────
    auto* footer = new QLabel("SYNCED WITH C++ CLI", sidebar);
    footer->setStyleSheet(
        "font-size: 9px; color: #b8b0a0; letter-spacing: 2px; "
        "padding: 16px 20px; background: transparent;");
    footer->setAlignment(Qt::AlignLeft | Qt::AlignBottom);
    lay->addWidget(footer);
}

// ── Pages ─────────────────────────────────────────────────────────────────────

void MainWindow::buildPages() {
    dashPage_ = new DashboardPage(manager_.get(), this);
    expPage_  = new ExpensesPage(manager_.get(), this);
    addPage_  = new AddExpensePage(manager_.get(), storage_.get(), this);
    sumPage_  = new SummaryPage(manager_.get(), this);

    stack_->addWidget(dashPage_);   // 0
    stack_->addWidget(expPage_);    // 1
    stack_->addWidget(addPage_);    // 2
    stack_->addWidget(sumPage_);    // 3
}

// ── Navigation ────────────────────────────────────────────────────────────────

void MainWindow::navigateTo(int idx) {
    currentPage_ = idx;
    stack_->setCurrentIndex(idx);

    // Update nav button active states
    for (int i = 0; i < navBtns_.size(); ++i) {
        navBtns_[i]->setProperty("active", i == idx);
        // Force QSS re-evaluation
        navBtns_[i]->style()->unpolish(navBtns_[i]);
        navBtns_[i]->style()->polish(navBtns_[i]);
    }

    // Refresh the newly visible page
    switch (idx) {
        case 0: dashPage_->refresh(); break;
        case 1: expPage_->refresh();  break;
        case 2: /* form, no refresh needed */ break;
        case 3: sumPage_->refresh();  break;
    }
}

// ── Global refresh (called by child pages after mutations) ────────────────────

void MainWindow::refreshAll() {
    // Re-load from disk so all pages see the latest data.
    try {
        auto expenses = storage_->load();
        *manager_ = ExpenseTracker::ExpenseManager(std::move(expenses));
    } catch (...) {}

    // Refresh whichever page is currently visible.
    navigateTo(currentPage_);
}
