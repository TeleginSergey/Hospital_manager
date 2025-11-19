#include "PatientDialog.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDate>

PatientDialog::PatientDialog(QWidget *parent)
    : QDialog(parent), m_editMode(false), m_patientId(0)
{
    setupUI();
}

PatientDialog::PatientDialog(int id, const QString& name, const QDate& birthDate,
                            const QString& phone, const QString& address,
                            QWidget *parent)
    : QDialog(parent), m_editMode(true), m_patientId(id)
{
    setupUI();
    m_nameEdit->setText(name);
    m_birthDateEdit->setDate(birthDate);
    m_phoneEdit->setText(phone);
    m_addressEdit->setText(address);
}

void PatientDialog::setupUI()
{
    setWindowTitle(m_editMode ? "Редактировать пациента" : "Добавить пациента");
    setModal(true);
    resize(400, 200);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QFormLayout *formLayout = new QFormLayout();
    
    m_nameEdit = new QLineEdit(this);
    m_birthDateEdit = new QDateEdit(this);
    m_birthDateEdit->setCalendarPopup(true);
    m_birthDateEdit->setDate(QDate::currentDate().addYears(-30));
    m_phoneEdit = new QLineEdit(this);
    m_addressEdit = new QLineEdit(this);
    
    formLayout->addRow("Имя:", m_nameEdit);
    formLayout->addRow("Дата рождения:", m_birthDateEdit);
    formLayout->addRow("Телефон:", m_phoneEdit);
    formLayout->addRow("Адрес:", m_addressEdit);
    
    mainLayout->addLayout(formLayout);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_okButton = new QPushButton("OK", this);
    m_cancelButton = new QPushButton("Отмена", this);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_okButton);
    buttonLayout->addWidget(m_cancelButton);
    
    mainLayout->addLayout(buttonLayout);
    
    connect(m_okButton, &QPushButton::clicked, this, &PatientDialog::accept);
    connect(m_cancelButton, &QPushButton::clicked, this, &PatientDialog::reject);
}

void PatientDialog::accept()
{
    if (m_nameEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Имя пациента не может быть пустым!");
        return;
    }
    QDialog::accept();
}

QString PatientDialog::getName() const
{
    return m_nameEdit->text();
}

QDate PatientDialog::getBirthDate() const
{
    return m_birthDateEdit->date();
}

QString PatientDialog::getPhone() const
{
    return m_phoneEdit->text();
}

QString PatientDialog::getAddress() const
{
    return m_addressEdit->text();
}

