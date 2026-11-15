#include "scpetmodel.h"

int InventoryCounts::total() const
{
    return available + onLoan + damaged + lost;
}

const InventoryCounts &ScpetModel::inventory(EquipmentType type) const
{
    switch (type) {
    case EquipmentType::Tablet:
        return tablets_;
    case EquipmentType::Laptop:
        return laptops_;
    case EquipmentType::Accessory:
        return accessories_;
    }

    return accessories_;
}

InventoryCounts &ScpetModel::mutableInventory(EquipmentType type)
{
    switch (type) {
    case EquipmentType::Tablet:
        return tablets_;
    case EquipmentType::Laptop:
        return laptops_;
    case EquipmentType::Accessory:
        return accessories_;
    }

    return accessories_;
}

QString ScpetModel::equipmentName(EquipmentType type) const
{
    switch (type) {
    case EquipmentType::Tablet:
        return QStringLiteral("Tablet");
    case EquipmentType::Laptop:
        return QStringLiteral("Laptop");
    case EquipmentType::Accessory:
        return QStringLiteral("Accesorio");
    }

    return QStringLiteral("Desconocido");
}

int ScpetModel::totalLoansCreated() const
{
    return totalLoansCreated_;
}

int ScpetModel::totalReturns() const
{
    return totalReturns_;
}

int ScpetModel::activeLoansCount() const
{
    return activeLoansCount_;
}

bool ScpetModel::addEquipment(EquipmentType type, int quantity, QString &error)
{
    if (quantity < 1 || quantity > 1000) {
        error = QStringLiteral("La cantidad debe estar entre 1 y 1000.");
        return false;
    }

    mutableInventory(type).available += quantity;
    error.clear();
    return true;
}

bool ScpetModel::validateLoan(EquipmentType type,
                              const QString &firstName,
                              const QString &lastName,
                              const QString &nationalId,
                              const QString &email,
                              QString &error) const
{
    if (firstName.trimmed().isEmpty() || lastName.trimmed().isEmpty()) {
        error = QStringLiteral("El nombre y el apellido son obligatorios.");
        return false;
    }

    if (!isValidNationalId(nationalId)) {
        error = QStringLiteral("La cedula no es valida. Use numeros y guiones (minimo 4 numeros).");
        return false;
    }

    if (!isValidEmail(email)) {
        error = QStringLiteral("El correo no es valido. Ejemplo: usuario@dominio.com");
        return false;
    }

    if (activeLoansCount_ >= 5 || findFreeSlot() == 0) {
        error = QStringLiteral("Se alcanzo el limite de 5 prestamos activos.");
        return false;
    }

    if (inventory(type).available <= 0) {
        error = QStringLiteral("No hay equipos disponibles de este tipo.");
        return false;
    }

    error.clear();
    return true;
}

bool ScpetModel::registerLoan(EquipmentType type,
                              const QString &firstName,
                              const QString &lastName,
                              const QString &nationalId,
                              const QString &email,
                              QString &error)
{
    if (!validateLoan(type, firstName, lastName, nationalId, email, error)) {
        return false;
    }

    const int slot = findFreeSlot();
    LoanRecord loan;
    loan.active = true;
    loan.number = ++totalLoansCreated_;
    loan.type = type;
    loan.studentName = firstName.trimmed() + QStringLiteral(" ") + lastName.trimmed();
    loan.nationalId = nationalId.trimmed();
    loan.email = email.trimmed();
    setLoanAtSlot(slot, loan);

    InventoryCounts &counts = mutableInventory(type);
    --counts.available;
    ++counts.onLoan;
    ++activeLoansCount_;
    error.clear();
    return true;
}

bool ScpetModel::validateReturn(int loanNumber,
                               const QString &nationalId,
                               QString &error) const
{
    if (activeLoansCount_ == 0) {
        error = QStringLiteral("No hay prestamos activos.");
        return false;
    }

    const int slot = findLoanSlot(loanNumber);
    if (slot == 0) {
        error = QStringLiteral("Prestamo no encontrado o ya finalizado.");
        return false;
    }

    if (loanAtSlot(slot).nationalId != nationalId.trimmed()) {
        error = QStringLiteral("La cedula no coincide. La devolucion fue cancelada.");
        return false;
    }

    error.clear();
    return true;
}

bool ScpetModel::registerReturn(int loanNumber,
                                const QString &nationalId,
                                ReturnCondition condition,
                                QString &error)
{
    if (!validateReturn(loanNumber, nationalId, error)) {
        return false;
    }

    const int slot = findLoanSlot(loanNumber);
    const LoanRecord loan = loanAtSlot(slot);
    InventoryCounts &counts = mutableInventory(loan.type);
    --counts.onLoan;

    switch (condition) {
    case ReturnCondition::Good:
        ++counts.available;
        break;
    case ReturnCondition::Damaged:
        ++counts.damaged;
        break;
    case ReturnCondition::Lost:
        ++counts.lost;
        break;
    }

    setLoanAtSlot(slot, LoanRecord{});
    --activeLoansCount_;
    ++totalReturns_;
    error.clear();
    return true;
}

bool ScpetModel::repairEquipment(EquipmentType type, QString &error)
{
    InventoryCounts &counts = mutableInventory(type);
    if (counts.damaged == 0) {
        error = QStringLiteral("No hay equipos danados de este tipo.");
        return false;
    }

    --counts.damaged;
    ++counts.available;
    error.clear();
    return true;
}

LoanRecord ScpetModel::loanAtSlot(int slot) const
{
    switch (slot) {
    case 1:
        return loan1_;
    case 2:
        return loan2_;
    case 3:
        return loan3_;
    case 4:
        return loan4_;
    case 5:
        return loan5_;
    default:
        return {};
    }
}

int ScpetModel::findFreeSlot() const
{
    for (int slot = 1; slot <= 5; ++slot) {
        if (!loanAtSlot(slot).active) {
            return slot;
        }
    }

    return 0;
}

int ScpetModel::findLoanSlot(int loanNumber) const
{
    for (int slot = 1; slot <= 5; ++slot) {
        const LoanRecord loan = loanAtSlot(slot);
        if (loan.active && loan.number == loanNumber) {
            return slot;
        }
    }

    return 0;
}

void ScpetModel::setLoanAtSlot(int slot, const LoanRecord &loan)
{
    switch (slot) {
    case 1:
        loan1_ = loan;
        break;
    case 2:
        loan2_ = loan;
        break;
    case 3:
        loan3_ = loan;
        break;
    case 4:
        loan4_ = loan;
        break;
    case 5:
        loan5_ = loan;
        break;
    }
}

bool ScpetModel::isValidNationalId(const QString &nationalId)
{
    if (nationalId.isEmpty() || nationalId.length() > 20) {
        return false;
    }

    int digitCount = 0;
    bool previousWasHyphen = false;
    for (const QChar character : nationalId) {
        if (character >= QLatin1Char('0') && character <= QLatin1Char('9')) {
            ++digitCount;
            previousWasHyphen = false;
        } else if (character == QLatin1Char('-')) {
            if (digitCount == 0 || previousWasHyphen) {
                return false;
            }
            previousWasHyphen = true;
        } else {
            return false;
        }
    }

    return digitCount >= 4 && !previousWasHyphen;
}

bool ScpetModel::isValidEmail(const QString &email)
{
    if (email.isEmpty()) {
        return false;
    }

    for (const QChar character : email) {
        if (character.isSpace()) {
            return false;
        }
    }

    const int atPosition = email.indexOf(QLatin1Char('@'));
    if (atPosition <= 0 || atPosition != email.lastIndexOf(QLatin1Char('@'))) {
        return false;
    }

    const int dotPosition = email.lastIndexOf(QLatin1Char('.'));
    return dotPosition > atPosition + 1 && dotPosition < email.length() - 1;
}
