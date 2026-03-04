#include "AppointmentDialog.h"
#include "repositories/DatabaseConnection.h"
#include "repositories/IPatientRepository.h"
#include "repositories/IDoctorRepository.h"
#include "repositories/PatientRepository.h"
#include "repositories/DoctorRepository.h"
#include "domain/Patient.h"
#include "domain/Doctor.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDateTime>

AppointmentDialog::AppointmentDialog(QWidget *parent)
    : QDialog(parent), m_editMode(false), m_appointmentId(0)
    , m_patientRepository(new PatientRepository())
    , m_doctorRepository(new DoctorRepository())
{
    setupUI();
    loadPatients();
    loadDoctors();
}

AppointmentDialog::AppointmentDialog(int id, int patientId, int doctorId,
                                    const QDateTime& dateTime, const QString& reason,
                                    QWidget *parent)
    : QDialog(parent), m_editMode(true), m_appointmentId(id)
    , m_patientRepository(new PatientRepository())
    , m_doctorRepository(new DoctorRepository())
{
    setupUI();
    loadPatients();
    loadDoctors();
    
    // Установить выбранные значения
    for (int i = 0; i < m_patientCombo->count(); ++i) {
        if (m_patientCombo->itemData(i).toInt() == patientId) {
            m_patientCombo->setCurrentIndex(i);
            break;
        }
    }
    
    for (int i = 0; i < m_doctorCombo->count(); ++i) {
        if (m_doctorCombo->itemData(i).toInt() == doctorId) {
            m_doctorCombo->setCurrentIndex(i);
            break;
        }
    }
    
    m_dateTimeEdit->setDateTime(dateTime);
    m_reasonEdit->setPlainText(reason);
}

AppointmentDialog::~AppointmentDialog()
{
    delete m_patientRepository;
    delete m_doctorRepository;
}

void AppointmentDialog::setupUI()
{
    setWindowTitle(m_editMode ? "Редактировать запись" : "Добавить запись");
    setModal(true);
    resize(500, 300);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QFormLayout *formLayout = new QFormLayout();
    
    m_patientCombo = new QComboBox(this);
    m_doctorCombo = new QComboBox(this);
    m_dateTimeEdit = new QDateTimeEdit(this);
    m_dateTimeEdit->setCalendarPopup(true);
    m_dateTimeEdit->setDateTime(QDateTime::currentDateTime().addDays(1));
    m_dateTimeEdit->setMinimumDateTime(QDateTime::currentDateTime());
    m_reasonEdit = new QTextEdit(this);
    
    formLayout->addRow("Пациент:", m_patientCombo);
    formLayout->addRow("Врач:", m_doctorCombo);
    formLayout->addRow("Дата и время:", m_dateTimeEdit);
    formLayout->addRow("Причина:", m_reasonEdit);
    
    mainLayout->addLayout(formLayout);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_okButton = new QPushButton("OK", this);
    m_cancelButton = new QPushButton("Отмена", this);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_okButton);
    buttonLayout->addWidget(m_cancelButton);
    
    mainLayout->addLayout(buttonLayout);
    
    connect(m_okButton, &QPushButton::clicked, this, &AppointmentDialog::accept);
    connect(m_cancelButton, &QPushButton::clicked, this, &AppointmentDialog::reject);
}

void AppointmentDialog::loadPatients()
{
    m_patientCombo->clear();
    if (!DatabaseConnection::getInstance().isConnected()) {
        return;
    }
    
    QList<Patient> patients = m_patientRepository->findAll();
    for (const Patient& patient : patients) {
        m_patientCombo->addItem(patient.getName(), patient.getId());
    }
}

void AppointmentDialog::loadDoctors()
{
    m_doctorCombo->clear();
    if (!DatabaseConnection::getInstance().isConnected()) {
        return;
    }
    
    QList<Doctor> doctors = m_doctorRepository->findAll();
    for (const Doctor& doctor : doctors) {
        m_doctorCombo->addItem(QString("%1 (%2)").arg(doctor.getName(), doctor.getSpecialization()),
                               doctor.getId());
    }
}

void AppointmentDialog::accept()
{
    if (m_patientCombo->currentIndex() < 0 || m_doctorCombo->currentIndex() < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите пациента и врача!");
        return;
    }

    if (m_dateTimeEdit->dateTime() < QDateTime::currentDateTime()) {
        QMessageBox::warning(this, "Ошибка", "Нельзя записаться на прошедшую дату! Выберите дату в будущем.");
        return;
    }
    
    QDialog::accept();
}

int AppointmentDialog::getPatientId() const
{
    return m_patientCombo->currentData().toInt();
}

int AppointmentDialog::getDoctorId() const
{
    return m_doctorCombo->currentData().toInt();
}

QDateTime AppointmentDialog::getDateTime() const
{
    return m_dateTimeEdit->dateTime();
}

QString AppointmentDialog::getReason() const
{
    return m_reasonEdit->toPlainText();
}

