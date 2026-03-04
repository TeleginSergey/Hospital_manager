// ============================================================================
// Включаемые файлы
// ============================================================================
#include "MainWindow.h"
#include "PatientDialog.h"
#include "AppointmentDialog.h"
#include "repositories/DatabaseConnection.h"
#include "repositories/AppointmentDto.h"
#include "repositories/VisitHistoryDto.h"
#include "domain/Patient.h"
#include "domain/Doctor.h"
#include "domain/Appointment.h"
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDialog>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QDateEdit>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QKeySequence>
#include <QTabWidget>
#include <QComboBox>
#include <QDate>
#include <QDateTime>

// ============================================================================
// Конструктор и деструктор
// ============================================================================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_patientRepository(new PatientRepository())
    , m_doctorRepository(new DoctorRepository())
    , m_appointmentRepository(new AppointmentRepository())
    , m_visitHistoryRepository(new VisitHistoryRepository())
{
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
}

MainWindow::~MainWindow()
{
    delete m_patientRepository;
    delete m_doctorRepository;
    delete m_appointmentRepository;
    delete m_visitHistoryRepository;
}

// ============================================================================
// Инициализация интерфейса
// ============================================================================
void MainWindow::setupUI()
{
    setWindowTitle("Система управления больницей");
    resize(1200, 800);
    
    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);
    
    createPatientsTab();
    createDoctorsTab();
    createAppointmentsTab();
    createVisitHistoryTab();
}

void MainWindow::setupMenuBar()
{
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    
    m_connectAction = fileMenu->addAction("Подключиться к БД...");
    m_connectAction->setShortcut(QKeySequence::Open);
    connect(m_connectAction, &QAction::triggered, this, &MainWindow::connectToDatabase);
    
    fileMenu->addSeparator();
    
    m_exitAction = fileMenu->addAction("Выход");
    m_exitAction->setShortcut(QKeySequence::Quit);
    connect(m_exitAction, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::setupToolBar()
{
    QToolBar *toolBar = addToolBar("Главная");
    toolBar->addAction(m_connectAction);
}

void MainWindow::setupStatusBar()
{
    statusBar()->showMessage("Готово");
}

// ============================================================================
// Создание вкладок интерфейса
// ============================================================================
void MainWindow::createPatientsTab()
{
    QWidget *patientsWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(patientsWidget);
    
    m_patientsTable = new QTableWidget(this);
    m_patientsTable->setColumnCount(5);
    m_patientsTable->setHorizontalHeaderLabels({"ID", "Имя", "Дата рождения", "Телефон", "Адрес"});
    m_patientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_patientsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_patientsTable->horizontalHeader()->setStretchLastSection(true);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_addPatientBtn = new QPushButton("Добавить", this);
    m_editPatientBtn = new QPushButton("Редактировать", this);
    m_deletePatientBtn = new QPushButton("Удалить", this);
    QPushButton *refreshBtn = new QPushButton("Обновить", this);
    
    buttonLayout->addWidget(m_addPatientBtn);
    buttonLayout->addWidget(m_editPatientBtn);
    buttonLayout->addWidget(m_deletePatientBtn);
    buttonLayout->addStretch();
    buttonLayout->addWidget(refreshBtn);
    
    layout->addWidget(m_patientsTable);
    layout->addLayout(buttonLayout);
    
    connect(m_addPatientBtn, &QPushButton::clicked, this, &MainWindow::addPatient);
    connect(m_editPatientBtn, &QPushButton::clicked, this, &MainWindow::editPatient);
    connect(m_deletePatientBtn, &QPushButton::clicked, this, &MainWindow::deletePatient);
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshPatients);
    
    m_tabWidget->addTab(patientsWidget, "Пациенты");
}

void MainWindow::createDoctorsTab()
{
    QWidget *doctorsWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(doctorsWidget);
    
    m_doctorsTable = new QTableWidget(this);
    m_doctorsTable->setColumnCount(3);
    m_doctorsTable->setHorizontalHeaderLabels({"ID", "Имя", "Специализация"});
    m_doctorsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_doctorsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_doctorsTable->horizontalHeader()->setStretchLastSection(true);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_addDoctorBtn = new QPushButton("Добавить", this);
    m_editDoctorBtn = new QPushButton("Редактировать", this);
    m_deleteDoctorBtn = new QPushButton("Удалить", this);
    QPushButton *refreshBtn = new QPushButton("Обновить", this);
    
    buttonLayout->addWidget(m_addDoctorBtn);
    buttonLayout->addWidget(m_editDoctorBtn);
    buttonLayout->addWidget(m_deleteDoctorBtn);
    buttonLayout->addStretch();
    buttonLayout->addWidget(refreshBtn);
    
    layout->addWidget(m_doctorsTable);
    layout->addLayout(buttonLayout);
    
    connect(m_addDoctorBtn, &QPushButton::clicked, this, &MainWindow::addDoctor);
    connect(m_editDoctorBtn, &QPushButton::clicked, this, &MainWindow::editDoctor);
    connect(m_deleteDoctorBtn, &QPushButton::clicked, this, &MainWindow::deleteDoctor);
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshDoctors);
    
    m_tabWidget->addTab(doctorsWidget, "Врачи");
}

void MainWindow::createAppointmentsTab()
{
    QWidget *appointmentsWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(appointmentsWidget);
    
    m_appointmentsTable = new QTableWidget(this);
    m_appointmentsTable->setColumnCount(6);
    m_appointmentsTable->setHorizontalHeaderLabels({"ID", "Пациент", "Врач", "Дата и время", "Причина", "Специализация"});
    m_appointmentsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_appointmentsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_appointmentsTable->horizontalHeader()->setStretchLastSection(true);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_addAppointmentBtn = new QPushButton("Добавить", this);
    m_editAppointmentBtn = new QPushButton("Редактировать", this);
    m_deleteAppointmentBtn = new QPushButton("Удалить", this);
    QPushButton *refreshBtn = new QPushButton("Обновить", this);
    
    buttonLayout->addWidget(m_addAppointmentBtn);
    buttonLayout->addWidget(m_editAppointmentBtn);
    buttonLayout->addWidget(m_deleteAppointmentBtn);
    buttonLayout->addStretch();
    buttonLayout->addWidget(refreshBtn);
    
    layout->addWidget(m_appointmentsTable);
    layout->addLayout(buttonLayout);
    
    connect(m_addAppointmentBtn, &QPushButton::clicked, this, &MainWindow::addAppointment);
    connect(m_editAppointmentBtn, &QPushButton::clicked, this, &MainWindow::editAppointment);
    connect(m_deleteAppointmentBtn, &QPushButton::clicked, this, &MainWindow::deleteAppointment);
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshAppointments);
    
    m_tabWidget->addTab(appointmentsWidget, "Записи на приём");
}

void MainWindow::createVisitHistoryTab()
{
    QWidget *historyWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(historyWidget);
    
    m_visitHistoryTable = new QTableWidget(this);
    m_visitHistoryTable->setColumnCount(6);
    m_visitHistoryTable->setHorizontalHeaderLabels({"ID", "Пациент", "Врач", "Дата посещения", "Диагноз", "Лечение"});
    m_visitHistoryTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_visitHistoryTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_visitHistoryTable->horizontalHeader()->setStretchLastSection(true);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_addVisitHistoryBtn = new QPushButton("Добавить историю", this);
    m_viewHistoryBtn = new QPushButton("Просмотр истории пациента", this);
    QPushButton *refreshBtn = new QPushButton("Обновить", this);
    
    buttonLayout->addWidget(m_addVisitHistoryBtn);
    buttonLayout->addWidget(m_viewHistoryBtn);
    buttonLayout->addStretch();
    buttonLayout->addWidget(refreshBtn);
    
    layout->addWidget(m_visitHistoryTable);
    layout->addLayout(buttonLayout);
    
    connect(m_addVisitHistoryBtn, &QPushButton::clicked, this, &MainWindow::addVisitHistory);
    connect(m_viewHistoryBtn, &QPushButton::clicked, this, &MainWindow::viewPatientHistory);
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshVisitHistory);
    
    m_tabWidget->addTab(historyWidget, "История посещений");
}

// ============================================================================
// Подключение к базе данных
// ============================================================================
void MainWindow::connectToDatabase()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Подключение к базе данных");
    dialog.setModal(true);
    
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QFormLayout *formLayout = new QFormLayout();
    
    QLineEdit *hostEdit = new QLineEdit("localhost", &dialog);
    QLineEdit *databaseEdit = new QLineEdit("hospital_db", &dialog);
    QLineEdit *userEdit = new QLineEdit("hospital_user", &dialog);
    QLineEdit *passwordEdit = new QLineEdit("hospital123", &dialog);
    passwordEdit->setEchoMode(QLineEdit::Password);
    QLineEdit *portEdit = new QLineEdit("5432", &dialog);
    
    formLayout->addRow("Хост:", hostEdit);
    formLayout->addRow("База данных:", databaseEdit);
    formLayout->addRow("Пользователь:", userEdit);
    formLayout->addRow("Пароль:", passwordEdit);
    formLayout->addRow("Порт:", portEdit);
    
    layout->addLayout(formLayout);
    
    QPushButton *okButton = new QPushButton("Подключиться", &dialog);
    QPushButton *cancelButton = new QPushButton("Отмена", &dialog);
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    layout->addLayout(buttonLayout);
    
    connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    
    if (dialog.exec() == QDialog::Accepted) {
        bool connected = DatabaseConnection::getInstance().connect(
            hostEdit->text(),
            databaseEdit->text(),
            userEdit->text(),
            passwordEdit->text(),
            portEdit->text().toInt()
        );
        
        if (connected) {
            QMessageBox::information(this, "Успех", "Подключение к базе данных установлено!");
            statusBar()->showMessage("Подключено к БД");
            refreshPatients();
            refreshDoctors();
            refreshAppointments();
            refreshVisitHistory();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к базе данных!");
        }
    }
}

// ============================================================================
// Загрузка данных из базы данных
// ============================================================================
void MainWindow::loadPatients()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    QList<Patient> patients = m_patientRepository->findAll();
    m_patientsTable->setRowCount(0);
    
    int row = 0;
    for (const Patient& patient : patients) {
        m_patientsTable->insertRow(row);
        m_patientsTable->setItem(row, 0, new QTableWidgetItem(QString::number(patient.getId())));
        m_patientsTable->setItem(row, 1, new QTableWidgetItem(patient.getName()));
        m_patientsTable->setItem(row, 2, new QTableWidgetItem(patient.getBirthDate().toString("yyyy-MM-dd")));
        m_patientsTable->setItem(row, 3, new QTableWidgetItem(patient.getPhone()));
        m_patientsTable->setItem(row, 4, new QTableWidgetItem(patient.getAddress()));
        row++;
    }
}

void MainWindow::loadDoctors()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return;
    }
    
    QList<Doctor> doctors = m_doctorRepository->findAll();
    m_doctorsTable->setRowCount(0);
    
    int row = 0;
    for (const Doctor& doctor : doctors) {
        m_doctorsTable->insertRow(row);
        m_doctorsTable->setItem(row, 0, new QTableWidgetItem(QString::number(doctor.getId())));
        m_doctorsTable->setItem(row, 1, new QTableWidgetItem(doctor.getName()));
        m_doctorsTable->setItem(row, 2, new QTableWidgetItem(doctor.getSpecialization()));
        row++;
    }
}

void MainWindow::loadAppointments()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return;
    }
    
    QList<AppointmentDto> appointments = m_appointmentRepository->findAllWithNames();
    m_appointmentsTable->setRowCount(0);
    
    int row = 0;
    for (const AppointmentDto& dto : appointments) {
        m_appointmentsTable->insertRow(row);
        m_appointmentsTable->setItem(row, 0, new QTableWidgetItem(QString::number(dto.id)));
        m_appointmentsTable->setItem(row, 1, new QTableWidgetItem(dto.patientName));
        m_appointmentsTable->setItem(row, 2, new QTableWidgetItem(dto.doctorName));
        m_appointmentsTable->setItem(row, 3, new QTableWidgetItem(dto.dateTime.toString("yyyy-MM-dd hh:mm")));
        m_appointmentsTable->setItem(row, 4, new QTableWidgetItem(dto.reason));
        m_appointmentsTable->setItem(row, 5, new QTableWidgetItem(dto.specialization));
        row++;
    }
}

void MainWindow::loadVisitHistory()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return;
    }
    
    QList<VisitHistoryDto> history = m_visitHistoryRepository->findAllWithNames();
    m_visitHistoryTable->setRowCount(0);
    
    int row = 0;
    for (const VisitHistoryDto& dto : history) {
        m_visitHistoryTable->insertRow(row);
        m_visitHistoryTable->setItem(row, 0, new QTableWidgetItem(QString::number(dto.id)));
        m_visitHistoryTable->setItem(row, 1, new QTableWidgetItem(dto.patientName));
        m_visitHistoryTable->setItem(row, 2, new QTableWidgetItem(dto.doctorName));
        m_visitHistoryTable->setItem(row, 3, new QTableWidgetItem(dto.visitDate.toString("yyyy-MM-dd hh:mm")));
        m_visitHistoryTable->setItem(row, 4, new QTableWidgetItem(dto.diagnosis));
        m_visitHistoryTable->setItem(row, 5, new QTableWidgetItem(dto.treatment));
        row++;
    }
}

void MainWindow::refreshPatients()
{
    loadPatients();
}

void MainWindow::refreshDoctors()
{
    loadDoctors();
}

void MainWindow::refreshAppointments()
{
    loadAppointments();
}

void MainWindow::refreshVisitHistory()
{
    loadVisitHistory();
}

// ============================================================================
// Вспомогательные функции для получения выбранных элементов
// ============================================================================
int MainWindow::getSelectedPatientId()
{
    int row = m_patientsTable->currentRow();
    if (row >= 0) {
        return m_patientsTable->item(row, 0)->text().toInt();
    }
    return -1;
}

int MainWindow::getSelectedDoctorId()
{
    int row = m_doctorsTable->currentRow();
    if (row >= 0) {
        return m_doctorsTable->item(row, 0)->text().toInt();
    }
    return -1;
}

int MainWindow::getSelectedAppointmentId()
{
    int row = m_appointmentsTable->currentRow();
    if (row >= 0) {
        return m_appointmentsTable->item(row, 0)->text().toInt();
    }
    return -1;
}

// ============================================================================
// Операции с пациентами
// ============================================================================
void MainWindow::addPatient()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    PatientDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Patient patient(0, dialog.getName(), dialog.getBirthDate(),
                       dialog.getPhone(), dialog.getAddress());
        bool success = m_patientRepository->create(patient);
        
        if (success) {
            QMessageBox::information(this, "Успех", "Пациент добавлен!");
            loadPatients();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось добавить пациента!");
        }
    }
}

void MainWindow::editPatient()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedPatientId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите пациента для редактирования!");
        return;
    }
    
    Patient patient = m_patientRepository->findById(id);
    if (patient.getId() == 0) {
        QMessageBox::critical(this, "Ошибка", "Пациент не найден!");
        return;
    }
    
    PatientDialog dialog(
        patient.getId(),
        patient.getName(),
        patient.getBirthDate(),
        patient.getPhone(),
        patient.getAddress(),
        this
    );
    
    if (dialog.exec() == QDialog::Accepted) {
        patient.setName(dialog.getName());
        patient.setBirthDate(dialog.getBirthDate());
        patient.setPhone(dialog.getPhone());
        patient.setAddress(dialog.getAddress());
        
        bool success = m_patientRepository->update(patient);
        
        if (success) {
            QMessageBox::information(this, "Успех", "Пациент обновлён!");
            loadPatients();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось обновить пациента!");
        }
    }
}

void MainWindow::deletePatient()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedPatientId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите пациента для удаления!");
        return;
    }
    
    int ret = QMessageBox::question(this, "Подтверждение", 
                                   "Вы уверены, что хотите удалить этого пациента?",
                                   QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        bool success = m_patientRepository->remove(id);
        if (success) {
            QMessageBox::information(this, "Успех", "Пациент удалён!");
            loadPatients();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось удалить пациента!");
        }
    }
}

// ============================================================================
// Операции с врачами
// ============================================================================
void MainWindow::addDoctor()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    QDialog dialog(this);
    dialog.setWindowTitle("Добавить врача");
    dialog.setModal(true);
    
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QFormLayout *formLayout = new QFormLayout();
    
    QLineEdit *nameEdit = new QLineEdit(&dialog);
    QLineEdit *specializationEdit = new QLineEdit(&dialog);
    
    formLayout->addRow("Имя:", nameEdit);
    formLayout->addRow("Специализация:", specializationEdit);
    
    layout->addLayout(formLayout);
    
    QPushButton *okButton = new QPushButton("OK", &dialog);
    QPushButton *cancelButton = new QPushButton("Отмена", &dialog);
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    layout->addLayout(buttonLayout);
    
    connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    
    if (dialog.exec() == QDialog::Accepted) {
        if (nameEdit->text().isEmpty() || specializationEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
            return;
        }
        
        Doctor doctor(0, nameEdit->text(), specializationEdit->text());
        bool success = m_doctorRepository->create(doctor);
        if (success) {
            QMessageBox::information(this, "Успех", "Врач добавлен!");
            loadDoctors();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось добавить врача!");
        }
    }
}

void MainWindow::editDoctor()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedDoctorId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите врача для редактирования!");
        return;
    }
    
    Doctor doctor = m_doctorRepository->findById(id);
    if (doctor.getId() == 0) {
        QMessageBox::critical(this, "Ошибка", "Врач не найден!");
        return;
    }
    
    QDialog dialog(this);
    dialog.setWindowTitle("Редактировать врача");
    dialog.setModal(true);
    
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QFormLayout *formLayout = new QFormLayout();
    
    QLineEdit *nameEdit = new QLineEdit(doctor.getName(), &dialog);
    QLineEdit *specializationEdit = new QLineEdit(doctor.getSpecialization(), &dialog);
    
    formLayout->addRow("Имя:", nameEdit);
    formLayout->addRow("Специализация:", specializationEdit);
    
    layout->addLayout(formLayout);
    
    QPushButton *okButton = new QPushButton("OK", &dialog);
    QPushButton *cancelButton = new QPushButton("Отмена", &dialog);
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    layout->addLayout(buttonLayout);
    
    connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    
    if (dialog.exec() == QDialog::Accepted) {
        if (nameEdit->text().isEmpty() || specializationEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
            return;
        }
        
        doctor.setName(nameEdit->text());
        doctor.setSpecialization(specializationEdit->text());
        bool success = m_doctorRepository->update(doctor);
        if (success) {
            QMessageBox::information(this, "Успех", "Врач обновлён!");
            loadDoctors();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось обновить врача!");
        }
    }
}

void MainWindow::deleteDoctor()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedDoctorId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите врача для удаления!");
        return;
    }
    
    int ret = QMessageBox::question(this, "Подтверждение", 
                                   "Вы уверены, что хотите удалить этого врача?",
                                   QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        bool success = m_doctorRepository->remove(id);
        if (success) {
            QMessageBox::information(this, "Успех", "Врач удалён!");
            loadDoctors();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось удалить врача!");
        }
    }
}

// ============================================================================
// Операции с записями на приём
// ============================================================================
void MainWindow::addAppointment()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    AppointmentDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Appointment appointment(0, dialog.getPatientId(), dialog.getDoctorId(),
                               dialog.getDateTime(), dialog.getReason());
        bool success = m_appointmentRepository->create(appointment);
        
        if (success) {
            QMessageBox::information(this, "Успех", "Запись добавлена!");
            loadAppointments();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось добавить запись!");
        }
    }
}

void MainWindow::editAppointment()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedAppointmentId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите запись для редактирования!");
        return;
    }
    
    Appointment appointment = m_appointmentRepository->findById(id);
    if (appointment.getId() == 0) {
        QMessageBox::critical(this, "Ошибка", "Запись не найдена!");
        return;
    }
    
    AppointmentDialog dialog(appointment.getId(), appointment.getPatientId(),
                            appointment.getDoctorId(), appointment.getDateTime(),
                            appointment.getReason(), this);
    if (dialog.exec() == QDialog::Accepted) {
        appointment.setPatientId(dialog.getPatientId());
        appointment.setDoctorId(dialog.getDoctorId());
        appointment.setDateTime(dialog.getDateTime());
        appointment.setReason(dialog.getReason());
        
        bool success = m_appointmentRepository->update(appointment);
        
        if (success) {
            QMessageBox::information(this, "Успех", "Запись обновлена!");
            loadAppointments();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось обновить запись!");
        }
    }
}

void MainWindow::deleteAppointment()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedAppointmentId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите запись для удаления!");
        return;
    }
    
    int ret = QMessageBox::question(this, "Подтверждение", 
                                   "Вы уверены, что хотите удалить эту запись?",
                                   QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        bool success = m_appointmentRepository->remove(id);
        if (success) {
            QMessageBox::information(this, "Успех", "Запись удалена!");
            loadAppointments();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось удалить запись!");
        }
    }
}

// ============================================================================
// Операции с историей посещений
// ============================================================================
void MainWindow::addVisitHistory()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    QDialog dialog(this);
    dialog.setWindowTitle("Добавить историю посещения");
    dialog.setModal(true);
    dialog.resize(500, 500);
    
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QFormLayout *formLayout = new QFormLayout();
    
    // Выбор пациента
    QComboBox *patientCombo = new QComboBox(&dialog);
    QList<Patient> patients = m_patientRepository->findAll();
    for (const Patient& patient : patients) {
        patientCombo->addItem(patient.getName(), patient.getId());
    }
    formLayout->addRow("Пациент:", patientCombo);
    
    // Выбор врача
    QComboBox *doctorCombo = new QComboBox(&dialog);
    QList<Doctor> doctors = m_doctorRepository->findAll();
    for (const Doctor& doctor : doctors) {
        doctorCombo->addItem(QString("%1 (%2)").arg(doctor.getName(), doctor.getSpecialization()),
                            doctor.getId());
    }
    formLayout->addRow("Врач:", doctorCombo);
    
    // Диагноз, лечение, примечания
    QTextEdit *diagnosisEdit = new QTextEdit(&dialog);
    diagnosisEdit->setMaximumHeight(80);
    QTextEdit *treatmentEdit = new QTextEdit(&dialog);
    treatmentEdit->setMaximumHeight(80);
    QTextEdit *notesEdit = new QTextEdit(&dialog);
    notesEdit->setMaximumHeight(80);
    
    formLayout->addRow("Диагноз:", diagnosisEdit);
    formLayout->addRow("Лечение:", treatmentEdit);
    formLayout->addRow("Примечания:", notesEdit);
    
    layout->addLayout(formLayout);
    
    QPushButton *okButton = new QPushButton("OK", &dialog);
    QPushButton *cancelButton = new QPushButton("Отмена", &dialog);
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    layout->addLayout(buttonLayout);
    
    connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    
    if (dialog.exec() == QDialog::Accepted) {
        int patientId = patientCombo->currentData().toInt();
        int doctorId = doctorCombo->currentData().toInt();
        
        if (patientId <= 0 || doctorId <= 0) {
            QMessageBox::warning(this, "Ошибка", "Выберите пациента и врача!");
            return;
        }
        
        bool success = m_visitHistoryRepository->create(
            patientId,
            doctorId,
            diagnosisEdit->toPlainText(),
            treatmentEdit->toPlainText(),
            notesEdit->toPlainText()
        );
        
        if (success) {
            QMessageBox::information(this, "Успех", "История посещения добавлена!");
            loadVisitHistory();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось добавить историю посещения!");
        }
    }
}

void MainWindow::viewPatientHistory()
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int patientId = getSelectedPatientId();
    if (patientId < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите пациента!");
        return;
    }
    
    QList<VisitHistoryDto> history = m_visitHistoryRepository->findByPatientIdWithNames(patientId);
    
    QDialog dialog(this);
    dialog.setWindowTitle("История посещений пациента");
    dialog.setModal(true);
    dialog.resize(800, 600);
    
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    
    QTableWidget *table = new QTableWidget(&dialog);
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"Дата", "Врач", "Диагноз", "Лечение", "Примечания"});
    table->horizontalHeader()->setStretchLastSection(true);
    
    int row = 0;
    for (const VisitHistoryDto& dto : history) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(dto.visitDate.toString("yyyy-MM-dd hh:mm")));
        table->setItem(row, 1, new QTableWidgetItem(dto.doctorName));
        table->setItem(row, 2, new QTableWidgetItem(dto.diagnosis));
        table->setItem(row, 3, new QTableWidgetItem(dto.treatment));
        table->setItem(row, 4, new QTableWidgetItem(dto.notes));
        row++;
    }
    
    layout->addWidget(table);
    
    QPushButton *closeButton = new QPushButton("Закрыть", &dialog);
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);
    layout->addLayout(buttonLayout);
    
    connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    
    dialog.exec();
}


