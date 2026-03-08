#include "addexpensepage.h"
#include "mainwindow.h"
#include "theme.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QPushButton>
#include <QTimer>
#include <stdexcept>



AddExpensePage::AddExpensePage(ExpenseTracker::ExpenseManager* mgr,
                               ExpenseTracker::Storage*        storage,
                               QWidget* parent)
    : QWidget(parent), mgr_(mgr), storage_(storage)
{
    buildUI();
}



void AddExpensePage::buildUI() {
    auto* outerLay = new QVBoxLayout(this);
    outerLay->setContentsMargins(26, 22, 26, 22);
    outerLay->setSpacing(0);

    
    auto* hdr = new QLabel("Add Expense");
    hdr->setStyleSheet(
        "font-family: Georgia, serif; font-size: 22px; "
        "color: #101010; background: transparent;");
    outerLay->addWidget(hdr);

    auto* subHdr = new QLabel("Record a new spending entry");
    subHdr->setStyleSheet("font-size: 11px; color: #171718; background: transparent;");
    outerLay->addWidget(subHdr);
    outerLay->addSpacing(22);

    
    statusLbl_ = new QLabel("");
    statusLbl_->setStyleSheet(
        "font-size: 12px; padding: 10px 14px; border-radius: 8px; "
        "background: transparent;");
    statusLbl_->setVisible(false);
    outerLay->addWidget(statusLbl_);

    
    auto* card = new QFrame();
    card->setObjectName("card");
    card->setMaximumWidth(560);

    auto* cardLay = new QVBoxLayout(card);
    cardLay->setContentsMargins(28, 24, 28, 28);
    cardLay->setSpacing(18);

    auto* grid = new QGridLayout();
    grid->setHorizontalSpacing(20);
    grid->setVerticalSpacing(14);
    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);

    
    auto makeFieldLabel = [](const QString& text) {
        auto* l = new QLabel(text.toUpper());
        l->setStyleSheet(
            "font-size: 9px; color: #5a5a72; "
            "letter-spacing: 2px; background: transparent;");
        return l;
    };

    auto makeErrLabel = [](QLabel** out) {
        auto* l = new QLabel("");
        l->setStyleSheet("font-size: 10px; color: #e05555; background: transparent;");
        l->setVisible(false);
        *out = l;
        return l;
    };

    
    auto* amountBlock = new QWidget();
    amountBlock->setStyleSheet("background: transparent;");
    auto* abLay = new QVBoxLayout(amountBlock);
    abLay->setContentsMargins(0,0,0,0); abLay->setSpacing(4);
    abLay->addWidget(makeFieldLabel("Amount (₹)"));
    amountSpin_ = new QDoubleSpinBox();
    amountSpin_->setRange(0.01, 9999999.99);
    amountSpin_->setDecimals(2);
    amountSpin_->setPrefix("₹ ");
    amountSpin_->setFixedHeight(38);
    amountSpin_->setValue(0.0);
    abLay->addWidget(amountSpin_);
    abLay->addWidget(makeErrLabel(&errAmount_));
    grid->addWidget(amountBlock, 0, 0);

    
    auto* catBlock = new QWidget();
    catBlock->setStyleSheet("background: transparent;");
    auto* cbLay = new QVBoxLayout(catBlock);
    cbLay->setContentsMargins(0,0,0,0); cbLay->setSpacing(4);
    cbLay->addWidget(makeFieldLabel("Category"));
    categoryCombo_ = new QComboBox();
    categoryCombo_->setFixedHeight(38);
    categoryCombo_->addItem("Select a category…", "");
    const QStringList icons = Theme::CAT_ICONS;
    int idx = 0;
    for (const auto& c : ExpenseTracker::VALID_CATEGORIES) {
        QString lbl = (idx < icons.size() ? icons[idx] + "  " : "") +
            QString::fromStdString(
                std::string(1, (char)(c[0]-32)) + c.substr(1));
        categoryCombo_->addItem(lbl, QString::fromStdString(c));
        ++idx;
    }
    cbLay->addWidget(categoryCombo_);
    cbLay->addWidget(makeErrLabel(&errCategory_));
    grid->addWidget(catBlock, 0, 1);

    
    auto* descBlock = new QWidget();
    descBlock->setStyleSheet("background: transparent;");
    auto* dbLay = new QVBoxLayout(descBlock);
    dbLay->setContentsMargins(0,0,0,0); dbLay->setSpacing(4);
    dbLay->addWidget(makeFieldLabel("Description"));
    descEdit_ = new QLineEdit();
    descEdit_->setPlaceholderText("What did you spend on?");
    descEdit_->setFixedHeight(38);
    dbLay->addWidget(descEdit_);
    dbLay->addWidget(makeErrLabel(&errDesc_));
    grid->addWidget(descBlock, 1, 0, 1, 2);

    
    auto* dateBlock = new QWidget();
    dateBlock->setStyleSheet("background: transparent;");
    auto* dtLay = new QVBoxLayout(dateBlock);
    dtLay->setContentsMargins(0,0,0,0); dtLay->setSpacing(4);
    dtLay->addWidget(makeFieldLabel("Date"));
    dateEdit_ = new QDateEdit(QDate::currentDate());
    dateEdit_->setCalendarPopup(true);
    dateEdit_->setDisplayFormat("dd MMMM yyyy");
    dateEdit_->setFixedHeight(38);
    dtLay->addWidget(dateEdit_);
    grid->addWidget(dateBlock, 2, 0);

    cardLay->addLayout(grid);

    
    auto* accent = new QFrame();
    accent->setFixedHeight(1);
    accent->setStyleSheet(
        "background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 #d4952a, stop:0.5 #9a6a18, stop:1 transparent); "
        "border: none;");
    cardLay->addWidget(accent);

    
    auto* btnRow = new QWidget();
    btnRow->setStyleSheet("background: transparent;");
    auto* btnLay = new QHBoxLayout(btnRow);
    btnLay->setContentsMargins(0, 0, 0, 0);
    btnLay->setSpacing(10);

    auto* btnAdd = new QPushButton("＋  Add Expense");
    btnAdd->setObjectName("btnBlack");
    btnAdd->setFixedHeight(40);
    btnAdd->setCursor(Qt::PointingHandCursor);
    connect(btnAdd, &QPushButton::clicked, this, &AddExpensePage::onSubmit);

    auto* btnClear = new QPushButton("Clear");
    btnClear->setFixedHeight(40);
    btnClear->setCursor(Qt::PointingHandCursor);
    connect(btnClear, &QPushButton::clicked, this, &AddExpensePage::clearForm);

    btnLay->addWidget(btnAdd);
    btnLay->addWidget(btnClear);
    btnLay->addStretch();
    cardLay->addWidget(btnRow);

    outerLay->addWidget(card);
    outerLay->addStretch();
}



void AddExpensePage::onSubmit() {
    clearErrors();
    if (!validate()) return;

    const double      amount   = amountSpin_->value();
    const std::string category = categoryCombo_->currentData()
                                     .toString().toStdString();
    const std::string desc     = descEdit_->text().trimmed().toStdString();
    const std::string date     = dateEdit_->date()
                                     .toString("yyyy-MM-dd").toStdString();

    try {
        mgr_->addExpense(amount, category, desc, date);
        storage_->save(mgr_->expenses());
        showSuccess(QString("✓  Expense added: %1  ₹%2")
            .arg(QString::fromStdString(desc))
            .arg(amount, 0, 'f', 2));
        clearForm();

        if (auto* mw = qobject_cast<MainWindow*>(window()))
            mw->refreshAll();

    } catch (const std::invalid_argument& ex) {
        statusLbl_->setText(QString("Error: ") + ex.what());
        statusLbl_->setStyleSheet(
            "font-size: 12px; padding: 10px 14px; border-radius: 8px; "
            "background: rgba(224,85,85,0.1); color: #e05555; "
            "border: 1px solid rgba(224,85,85,0.3);");
        statusLbl_->setVisible(true);
    }
}

bool AddExpensePage::validate() {
    bool ok = true;
    if (amountSpin_->value() <= 0.0) {
        showError(errAmount_, "Amount must be greater than zero.");
        ok = false;
    }
    if (categoryCombo_->currentData().toString().isEmpty()) {
        showError(errCategory_, "Please select a category.");
        ok = false;
    }
    if (descEdit_->text().trimmed().isEmpty()) {
        showError(errDesc_, "Description cannot be empty.");
        ok = false;
    }
    return ok;
}

void AddExpensePage::clearForm() {
    amountSpin_->setValue(0.0);
    categoryCombo_->setCurrentIndex(0);
    descEdit_->clear();
    dateEdit_->setDate(QDate::currentDate());
    clearErrors();
}

void AddExpensePage::showSuccess(const QString& msg) {
    statusLbl_->setText(msg);
    statusLbl_->setStyleSheet(
        "font-size: 12px; padding: 10px 14px; border-radius: 8px; "
        "background: rgba(46,200,122,0.1); color: #2ec87a; "
        "border: 1px solid rgba(46,200,122,0.3);");
    statusLbl_->setVisible(true);
    QTimer::singleShot(4000, statusLbl_, &QLabel::hide);
}

void AddExpensePage::showError(QLabel* lbl, const QString& msg) {
    lbl->setText(msg);
    lbl->setVisible(true);
}

void AddExpensePage::clearErrors() {
    for (auto* l : {errAmount_, errCategory_, errDesc_}) {
        l->clear(); l->setVisible(false);
    }
    statusLbl_->setVisible(false);
}
