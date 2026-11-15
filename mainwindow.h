#pragma once

#include "scpetmodel.h"

#include <QMainWindow>

class QComboBox;
class QLabel;
class QLineEdit;
class QSpinBox;
class QTableWidget;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QWidget *createEquipmentTab();
    QWidget *createLoanTab();
    QWidget *createReturnTab();
    QWidget *createConsultationTab();
    QWidget *createMaintenanceTab();

    void registerEquipment();
    void registerLoan();
    void registerReturn();
    void repairEquipment();
    void refreshViews();
    void updateLoanAvailability();

    ScpetModel model_;

    QComboBox *equipmentTypeCombo_ = nullptr;
    QSpinBox *equipmentQuantitySpin_ = nullptr;
    QComboBox *loanTypeCombo_ = nullptr;
    QLineEdit *firstNameEdit_ = nullptr;
    QLineEdit *lastNameEdit_ = nullptr;
    QLineEdit *nationalIdEdit_ = nullptr;
    QLineEdit *emailEdit_ = nullptr;
    QLabel *loanAvailabilityLabel_ = nullptr;
    QSpinBox *returnNumberSpin_ = nullptr;
    QLineEdit *returnNationalIdEdit_ = nullptr;
    QComboBox *returnConditionCombo_ = nullptr;
    QComboBox *repairTypeCombo_ = nullptr;
    QTableWidget *equipmentInventoryTable_ = nullptr;
    QTableWidget *inventoryTable_ = nullptr;
    QTableWidget *loansTable_ = nullptr;
    QLabel *summaryLabel_ = nullptr;
};
