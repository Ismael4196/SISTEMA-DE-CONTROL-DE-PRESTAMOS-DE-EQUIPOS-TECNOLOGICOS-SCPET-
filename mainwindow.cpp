#include "mainwindow.h"

#include <QAbstractItemView>
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

namespace {

QComboBox *createEquipmentCombo(QWidget *parent)
{
    auto *combo = new QComboBox(parent);
    combo->addItem(QStringLiteral("Tablet"), static_cast<int>(EquipmentType::Tablet));
    combo->addItem(QStringLiteral("Laptop"), static_cast<int>(EquipmentType::Laptop));
    combo->addItem(QStringLiteral("Accesorio"), static_cast<int>(EquipmentType::Accessory));
    return combo;
}

EquipmentType selectedEquipmentType(const QComboBox *combo)
{
    return static_cast<EquipmentType>(combo->currentData().toInt());
}

QTableWidget *createReadOnlyTable(const QStringList &headers, QWidget *parent)
{
    auto *table = new QTableWidget(parent);
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    return table;
}

void setCell(QTableWidget *table, int row, int column, const QString &text)
{
    table->setItem(row, column, new QTableWidgetItem(text));
}

bool confirmAction(QWidget *parent, const QString &title, const QString &text)
{
    return QMessageBox::question(parent, title, text,
                                 QMessageBox::Yes | QMessageBox::No,
                                 QMessageBox::No) == QMessageBox::Yes;
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("SCPET - Control de prestamos de equipos"));
    resize(960, 680);

    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(centralWidget);
    auto *title = new QLabel(QStringLiteral("Sistema SCPET - OTEIMA"), centralWidget);
    QFont titleFont = title->font();
    titleFont.setPointSize(titleFont.pointSize() + 5);
    titleFont.setBold(true);
    title->setFont(titleFont);

    summaryLabel_ = new QLabel(centralWidget);
    auto *tabs = new QTabWidget(centralWidget);
    tabs->addTab(createEquipmentTab(), QStringLiteral("Equipos"));
    tabs->addTab(createLoanTab(), QStringLiteral("Prestamos"));
    tabs->addTab(createReturnTab(), QStringLiteral("Devoluciones"));
    tabs->addTab(createConsultationTab(), QStringLiteral("Consultas"));
    tabs->addTab(createMaintenanceTab(), QStringLiteral("Mantenimiento"));

    mainLayout->addWidget(title);
    mainLayout->addWidget(summaryLabel_);
    mainLayout->addWidget(tabs, 1);
    setCentralWidget(centralWidget);

    refreshViews();
    updateLoanAvailability();
}

QWidget *MainWindow::createEquipmentTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    auto *group = new QGroupBox(QStringLiteral("Registrar equipos"), page);
    auto *form = new QFormLayout(group);

    equipmentTypeCombo_ = createEquipmentCombo(group);
    equipmentQuantitySpin_ = new QSpinBox(group);
    equipmentQuantitySpin_->setRange(1, 1000);
    form->addRow(QStringLiteral("Tipo de equipo:"), equipmentTypeCombo_);
    form->addRow(QStringLiteral("Cantidad:"), equipmentQuantitySpin_);

    auto *registerButton = new QPushButton(QStringLiteral("Registrar equipos"), group);
    form->addRow(registerButton);
    connect(registerButton, &QPushButton::clicked,
            this, &MainWindow::registerEquipment);

    equipmentInventoryTable_ = createReadOnlyTable(
        {QStringLiteral("Equipo"), QStringLiteral("Disponibles"),
         QStringLiteral("Prestados"), QStringLiteral("Danados"),
         QStringLiteral("Perdidos"), QStringLiteral("Total")},
        page);

    layout->addWidget(group);
    layout->addWidget(new QLabel(QStringLiteral("Inventario actual:"), page));
    layout->addWidget(equipmentInventoryTable_, 1);
    return page;
}

QWidget *MainWindow::createLoanTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    auto *group = new QGroupBox(QStringLiteral("Registrar prestamo"), page);
    auto *form = new QFormLayout(group);

    loanTypeCombo_ = createEquipmentCombo(group);
    firstNameEdit_ = new QLineEdit(group);
    lastNameEdit_ = new QLineEdit(group);
    nationalIdEdit_ = new QLineEdit(group);
    nationalIdEdit_->setMaxLength(20);
    nationalIdEdit_->setPlaceholderText(QStringLiteral("Ejemplo: 8-123-456"));
    emailEdit_ = new QLineEdit(group);
    emailEdit_->setPlaceholderText(QStringLiteral("usuario@dominio.com"));
    loanAvailabilityLabel_ = new QLabel(group);

    form->addRow(QStringLiteral("Equipo:"), loanTypeCombo_);
    form->addRow(QStringLiteral("Disponibilidad:"), loanAvailabilityLabel_);
    form->addRow(QStringLiteral("Nombre:"), firstNameEdit_);
    form->addRow(QStringLiteral("Apellido:"), lastNameEdit_);
    form->addRow(QStringLiteral("Cedula:"), nationalIdEdit_);
    form->addRow(QStringLiteral("Correo institucional:"), emailEdit_);

    auto *registerButton = new QPushButton(QStringLiteral("Registrar prestamo"), group);
    form->addRow(registerButton);
    connect(registerButton, &QPushButton::clicked,
            this, &MainWindow::registerLoan);
    connect(loanTypeCombo_, &QComboBox::currentTextChanged,
            this, [this] { updateLoanAvailability(); });

    layout->addWidget(group);
    layout->addStretch();
    return page;
}

QWidget *MainWindow::createReturnTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    auto *group = new QGroupBox(QStringLiteral("Registrar devolucion"), page);
    auto *form = new QFormLayout(group);

    returnNumberSpin_ = new QSpinBox(group);
    returnNumberSpin_->setRange(1, 1);
    returnNationalIdEdit_ = new QLineEdit(group);
    returnConditionCombo_ = new QComboBox(group);
    returnConditionCombo_->addItem(QStringLiteral("Buen estado"),
                                   static_cast<int>(ReturnCondition::Good));
    returnConditionCombo_->addItem(QStringLiteral("Danado"),
                                   static_cast<int>(ReturnCondition::Damaged));
    returnConditionCombo_->addItem(QStringLiteral("Perdido"),
                                   static_cast<int>(ReturnCondition::Lost));

    form->addRow(QStringLiteral("Numero de prestamo:"), returnNumberSpin_);
    form->addRow(QStringLiteral("Cedula del estudiante:"), returnNationalIdEdit_);
    form->addRow(QStringLiteral("Condicion del equipo:"), returnConditionCombo_);

    auto *returnButton = new QPushButton(QStringLiteral("Registrar devolucion"), group);
    form->addRow(returnButton);
    connect(returnButton, &QPushButton::clicked,
            this, &MainWindow::registerReturn);

    layout->addWidget(group);
    layout->addStretch();
    return page;
}

QWidget *MainWindow::createConsultationTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    inventoryTable_ = createReadOnlyTable(
        {QStringLiteral("Equipo"), QStringLiteral("Disponibles"),
         QStringLiteral("Prestados"), QStringLiteral("Danados"),
         QStringLiteral("Perdidos"), QStringLiteral("Total")},
        page);
    loansTable_ = createReadOnlyTable(
        {QStringLiteral("N. prestamo"), QStringLiteral("Estudiante"),
         QStringLiteral("Cedula"), QStringLiteral("Correo"),
         QStringLiteral("Equipo"), QStringLiteral("Estado")},
        page);
    auto *refreshButton = new QPushButton(QStringLiteral("Actualizar consultas"), page);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshViews);

    layout->addWidget(new QLabel(QStringLiteral("Inventario general:"), page));
    layout->addWidget(inventoryTable_);
    layout->addWidget(new QLabel(QStringLiteral("Prestamos activos:"), page));
    layout->addWidget(loansTable_, 1);
    layout->addWidget(refreshButton);
    return page;
}

QWidget *MainWindow::createMaintenanceTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    auto *group = new QGroupBox(QStringLiteral("Reparar equipo danado"), page);
    auto *form = new QFormLayout(group);

    repairTypeCombo_ = createEquipmentCombo(group);
    form->addRow(QStringLiteral("Tipo de equipo:"), repairTypeCombo_);
    auto *repairButton = new QPushButton(QStringLiteral("Registrar reparacion"), group);
    form->addRow(repairButton);
    connect(repairButton, &QPushButton::clicked,
            this, &MainWindow::repairEquipment);

    layout->addWidget(group);
    layout->addStretch();
    return page;
}

void MainWindow::registerEquipment()
{
    const EquipmentType type = selectedEquipmentType(equipmentTypeCombo_);
    const int quantity = equipmentQuantitySpin_->value();
    const QString confirmation =
        QStringLiteral("Agregar %1 unidad(es) de %2?")
            .arg(quantity)
            .arg(model_.equipmentName(type));
    if (!confirmAction(this, QStringLiteral("Confirmar registro"), confirmation)) {
        return;
    }

    QString error;
    if (!model_.addEquipment(type, quantity, error)) {
        QMessageBox::warning(this, QStringLiteral("No se pudo registrar"), error);
        return;
    }

    QMessageBox::information(this, QStringLiteral("Registro completado"),
                             QStringLiteral("Los equipos se registraron correctamente."));
    refreshViews();
}

void MainWindow::registerLoan()
{
    const EquipmentType type = selectedEquipmentType(loanTypeCombo_);
    const QString firstName = firstNameEdit_->text().trimmed();
    const QString lastName = lastNameEdit_->text().trimmed();
    const QString nationalId = nationalIdEdit_->text().trimmed();
    const QString email = emailEdit_->text().trimmed();

    QString error;
    if (!model_.validateLoan(type, firstName, lastName, nationalId, email, error)) {
        QMessageBox::warning(this, QStringLiteral("Datos del prestamo"), error);
        return;
    }

    const QString confirmation =
        QStringLiteral("Estudiante: %1 %2\nCedula: %3\nCorreo: %4\nEquipo: %5")
            .arg(firstName, lastName, nationalId, email, model_.equipmentName(type));
    if (!confirmAction(this, QStringLiteral("Confirmar prestamo"), confirmation)) {
        return;
    }

    if (!model_.registerLoan(type, firstName, lastName, nationalId, email, error)) {
        QMessageBox::warning(this, QStringLiteral("No se pudo registrar"), error);
        return;
    }

    QMessageBox::information(
        this, QStringLiteral("Prestamo registrado"),
        QStringLiteral("Prestamo N. %1 registrado correctamente.")
            .arg(model_.totalLoansCreated()));
    firstNameEdit_->clear();
    lastNameEdit_->clear();
    nationalIdEdit_->clear();
    emailEdit_->clear();
    refreshViews();
    updateLoanAvailability();
}

void MainWindow::registerReturn()
{
    const int loanNumber = returnNumberSpin_->value();
    const QString nationalId = returnNationalIdEdit_->text().trimmed();
    QString error;
    if (!model_.validateReturn(loanNumber, nationalId, error)) {
        QMessageBox::warning(this, QStringLiteral("Devolucion"), error);
        return;
    }

    const auto condition =
        static_cast<ReturnCondition>(returnConditionCombo_->currentData().toInt());
    if (!confirmAction(this, QStringLiteral("Confirmar devolucion"),
                       QStringLiteral("Registrar la devolucion del prestamo N. %1?")
                           .arg(loanNumber))) {
        return;
    }

    if (!model_.registerReturn(loanNumber, nationalId, condition, error)) {
        QMessageBox::warning(this, QStringLiteral("No se pudo registrar"), error);
        return;
    }

    QMessageBox::information(this, QStringLiteral("Devolucion registrada"),
                             QStringLiteral("La devolucion se registro correctamente."));
    returnNationalIdEdit_->clear();
    refreshViews();
}

void MainWindow::repairEquipment()
{
    const EquipmentType type = selectedEquipmentType(repairTypeCombo_);
    if (model_.inventory(type).damaged == 0) {
        QMessageBox::information(this, QStringLiteral("Mantenimiento"),
                                 QStringLiteral("No hay equipos danados de este tipo."));
        return;
    }

    if (!confirmAction(this, QStringLiteral("Confirmar reparacion"),
                       QStringLiteral("Registrar la reparacion de una unidad de %1?")
                           .arg(model_.equipmentName(type)))) {
        return;
    }

    QString error;
    if (!model_.repairEquipment(type, error)) {
        QMessageBox::warning(this, QStringLiteral("No se pudo registrar"), error);
        return;
    }

    QMessageBox::information(this, QStringLiteral("Reparacion registrada"),
                             QStringLiteral("El equipo esta disponible nuevamente."));
    refreshViews();
}

void MainWindow::refreshViews()
{
    const auto refreshInventoryTable = [this](QTableWidget *table) {
        if (table) {
            table->setRowCount(0);
            const auto addRow = [this, table](EquipmentType type) {
            const InventoryCounts &counts = model_.inventory(type);
                const int row = table->rowCount();
                table->insertRow(row);
                setCell(table, row, 0, model_.equipmentName(type));
                setCell(table, row, 1, QString::number(counts.available));
                setCell(table, row, 2, QString::number(counts.onLoan));
                setCell(table, row, 3, QString::number(counts.damaged));
                setCell(table, row, 4, QString::number(counts.lost));
                setCell(table, row, 5, QString::number(counts.total()));
            };
            addRow(EquipmentType::Tablet);
            addRow(EquipmentType::Laptop);
            addRow(EquipmentType::Accessory);
        }
    };
    refreshInventoryTable(equipmentInventoryTable_);
    refreshInventoryTable(inventoryTable_);

    if (loansTable_) {
        loansTable_->setRowCount(0);
        for (int slot = 1; slot <= 5; ++slot) {
            const LoanRecord loan = model_.loanAtSlot(slot);
            if (!loan.active) {
                continue;
            }

            const int row = loansTable_->rowCount();
            loansTable_->insertRow(row);
            setCell(loansTable_, row, 0, QString::number(loan.number));
            setCell(loansTable_, row, 1, loan.studentName);
            setCell(loansTable_, row, 2, loan.nationalId);
            setCell(loansTable_, row, 3, loan.email);
            setCell(loansTable_, row, 4, model_.equipmentName(loan.type));
            setCell(loansTable_, row, 5, QStringLiteral("Activo"));
        }
    }

    const int totalEquipment =
        model_.inventory(EquipmentType::Tablet).total()
        + model_.inventory(EquipmentType::Laptop).total()
        + model_.inventory(EquipmentType::Accessory).total();
    const int equipmentOnLoan =
        model_.inventory(EquipmentType::Tablet).onLoan
        + model_.inventory(EquipmentType::Laptop).onLoan
        + model_.inventory(EquipmentType::Accessory).onLoan;
    summaryLabel_->setText(
        QStringLiteral("Equipos: %1   |   Prestamos activos: %2 / 5   |   "
                       "Prestamos realizados: %3   |   Devoluciones: %4")
            .arg(totalEquipment)
            .arg(model_.activeLoansCount())
            .arg(model_.totalLoansCreated())
            .arg(model_.totalReturns()));
    summaryLabel_->setToolTip(
        QStringLiteral("Equipos prestados actualmente: %1").arg(equipmentOnLoan));

    if (returnNumberSpin_) {
        returnNumberSpin_->setRange(1, qMax(1, model_.totalLoansCreated()));
        returnNumberSpin_->setEnabled(model_.activeLoansCount() > 0);
    }
}

void MainWindow::updateLoanAvailability()
{
    if (!loanAvailabilityLabel_ || !loanTypeCombo_) {
        return;
    }

    const EquipmentType type = selectedEquipmentType(loanTypeCombo_);
    loanAvailabilityLabel_->setText(
        QStringLiteral("%1 disponible(s)").arg(model_.inventory(type).available));
}
