#pragma once

#include <QString>

enum class EquipmentType
{
    Tablet = 1,
    Laptop,
    Accessory
};

enum class ReturnCondition
{
    Good = 1,
    Damaged,
    Lost
};

struct InventoryCounts
{
    int available = 5;
    int onLoan = 0;
    int damaged = 0;
    int lost = 0;

    int total() const;
};

struct LoanRecord
{
    bool active = false;
    int number = 0;
    EquipmentType type = EquipmentType::Tablet;
    QString studentName;
    QString nationalId;
    QString email;
};

class ScpetModel
{
public:
    const InventoryCounts &inventory(EquipmentType type) const;
    QString equipmentName(EquipmentType type) const;

    int totalLoansCreated() const;
    int totalReturns() const;
    int activeLoansCount() const;

    bool addEquipment(EquipmentType type, int quantity, QString &error);
    bool validateLoan(EquipmentType type,
                      const QString &firstName,
                      const QString &lastName,
                      const QString &nationalId,
                      const QString &email,
                      QString &error) const;
    bool registerLoan(EquipmentType type,
                      const QString &firstName,
                      const QString &lastName,
                      const QString &nationalId,
                      const QString &email,
                      QString &error);
    bool validateReturn(int loanNumber,
                        const QString &nationalId,
                        QString &error) const;
    bool registerReturn(int loanNumber,
                        const QString &nationalId,
                        ReturnCondition condition,
                        QString &error);
    bool repairEquipment(EquipmentType type, QString &error);

    LoanRecord loanAtSlot(int slot) const;

private:
    InventoryCounts &mutableInventory(EquipmentType type);
    int findFreeSlot() const;
    int findLoanSlot(int loanNumber) const;
    void setLoanAtSlot(int slot, const LoanRecord &loan);
    static bool isValidNationalId(const QString &nationalId);
    static bool isValidEmail(const QString &email);

    InventoryCounts tablets_;
    InventoryCounts laptops_;
    InventoryCounts accessories_;

    LoanRecord loan1_;
    LoanRecord loan2_;
    LoanRecord loan3_;
    LoanRecord loan4_;
    LoanRecord loan5_;

    int totalLoansCreated_ = 0;
    int totalReturns_ = 0;
    int activeLoansCount_ = 0;
};
