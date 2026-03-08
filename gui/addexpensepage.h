#pragma once

#include <QWidget>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QDateEdit>
#include <QLabel>

#include "expense_manager.h"
#include "storage.h"

/**
 * @file addexpensepage.h
 * @brief Form for adding a new expense with inline validation feedback.
 */
class AddExpensePage : public QWidget {
    Q_OBJECT
public:
    explicit AddExpensePage(ExpenseTracker::ExpenseManager* mgr,
                            ExpenseTracker::Storage*        storage,
                            QWidget* parent = nullptr);

private slots:
    void onSubmit();
    void clearForm();

private:
    void buildUI();
    bool validate();
    void showSuccess(const QString& msg);
    void showError(QLabel* lbl, const QString& msg);
    void clearErrors();

    ExpenseTracker::ExpenseManager* mgr_;
    ExpenseTracker::Storage*        storage_;

    QDoubleSpinBox* amountSpin_   {nullptr};
    QComboBox*      categoryCombo_{nullptr};
    QLineEdit*      descEdit_     {nullptr};
    QDateEdit*      dateEdit_     {nullptr};

    QLabel* errAmount_   {nullptr};
    QLabel* errCategory_ {nullptr};
    QLabel* errDesc_     {nullptr};
    QLabel* statusLbl_   {nullptr};
};
