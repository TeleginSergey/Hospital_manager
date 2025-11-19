#include "MainWindow.h"
#include "PatientDialog.h"
#include "AppointmentDialog.h"
#include "DatabaseManager.h"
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
#include <QSqlQuery>
#include <QTextEdit>
#include <QDateEdit>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QKeySequence>
#include <QTabWidget>
#include <QDate>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_dbManager(&DatabaseManager::getInstance())
{
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
}

MainWindow::~MainWindow()
{
}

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
    createStatisticsTab();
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

void MainWindow::createStatisticsTab()
{
    m_statisticsWidget = new StatisticsWidget(this);
    m_tabWidget->addTab(m_statisticsWidget, "Статистика");
}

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
        bool connected = m_dbManager->connectToDatabase(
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
            if (m_statisticsWidget) {
                m_statisticsWidget->refreshStatistics();
            }
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к базе данных!");
        }
    }
}

void MainWindow::loadPatients()
{
    if (!m_dbManager->isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    QSqlQuery query = m_dbManager->getPatients();
    m_patientsTable->setRowCount(0);
    
    int row = 0;
    while (query.next()) {
        m_patientsTable->insertRow(row);
        m_patientsTable->setItem(row, 0, new QTableWidgetItem(query.value("id").toString()));
        m_patientsTable->setItem(row, 1, new QTableWidgetItem(query.value("name").toString()));
        m_patientsTable->setItem(row, 2, new QTableWidgetItem(query.value("birth_date").toString()));
        m_patientsTable->setItem(row, 3, new QTableWidgetItem(query.value("phone").toString()));
        m_patientsTable->setItem(row, 4, new QTableWidgetItem(query.value("address").toString()));
        row++;
    }
}

void MainWindow::loadDoctors()
{
    if (!m_dbManager->isConnected()) {
        return;
    }
    
    QSqlQuery query = m_dbManager->getDoctors();
    m_doctorsTable->setRowCount(0);
    
    int row = 0;
    while (query.next()) {
        m_doctorsTable->insertRow(row);
        m_doctorsTable->setItem(row, 0, new QTableWidgetItem(query.value("id").toString()));
        m_doctorsTable->setItem(row, 1, new QTableWidgetItem(query.value("name").toString()));
        m_doctorsTable->setItem(row, 2, new QTableWidgetItem(query.value("specialization").toString()));
        row++;
    }
}

void MainWindow::loadAppointments()
{
    if (!m_dbManager->isConnected()) {
        return;
    }
    
    QSqlQuery query = m_dbManager->getAppointments();
    m_appointmentsTable->setRowCount(0);
    
    int row = 0;
    while (query.next()) {
        m_appointmentsTable->insertRow(row);
        m_appointmentsTable->setItem(row, 0, new QTableWidgetItem(query.value("id").toString()));
        m_appointmentsTable->setItem(row, 1, new QTableWidgetItem(query.value("patient_name").toString()));
        m_appointmentsTable->setItem(row, 2, new QTableWidgetItem(query.value("doctor_name").toString()));
        m_appointmentsTable->setItem(row, 3, new QTableWidgetItem(query.value("appointment_date").toDateTime().toString("yyyy-MM-dd hh:mm")));
        m_appointmentsTable->setItem(row, 4, new QTableWidgetItem(query.value("reason").toString()));
        m_appointmentsTable->setItem(row, 5, new QTableWidgetItem(query.value("specialization").toString()));
        row++;
    }
}

void MainWindow::loadVisitHistory()
{
    if (!m_dbManager->isConnected()) {
        return;
    }
    
    QSqlQuery query = m_dbManager->getAllVisitHistory();
    m_visitHistoryTable->setRowCount(0);
    
    int row = 0;
    while (query.next()) {
        m_visitHistoryTable->insertRow(row);
        m_visitHistoryTable->setItem(row, 0, new QTableWidgetItem(query.value("id").toString()));
        m_visitHistoryTable->setItem(row, 1, new QTableWidgetItem(query.value("patient_name").toString()));
        m_visitHistoryTable->setItem(row, 2, new QTableWidgetItem(query.value("doctor_name").toString()));
        m_visitHistoryTable->setItem(row, 3, new QTableWidgetItem(query.value("visit_date").toDateTime().toString("yyyy-MM-dd hh:mm")));
        m_visitHistoryTable->setItem(row, 4, new QTableWidgetItem(query.value("diagnosis").toString()));
        m_visitHistoryTable->setItem(row, 5, new QTableWidgetItem(query.value("treatment").toString()));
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

void MainWindow::addPatient()
{
    if (!m_dbManager->isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    PatientDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        bool success = m_dbManager->addPatient(
            dialog.getName(),
            dialog.getBirthDate().toString("yyyy-MM-dd"),
            dialog.getPhone(),
            dialog.getAddress()
        );
        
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
    if (!m_dbManager->isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedPatientId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите пациента для редактирования!");
        return;
    }
    
    QSqlQuery query = m_dbManager->getPatientById(id);
    if (!query.next()) {
        QMessageBox::critical(this, "Ошибка", "Пациент не найден!");
        return;
    }
    
    PatientDialog dialog(
        id,
        query.value("name").toString(),
        query.value("birth_date").toDate(),
        query.value("phone").toString(),
        query.value("address").toString(),
        this
    );
    
    if (dialog.exec() == QDialog::Accepted) {
        bool success = m_dbManager->updatePatient(
            id,
            dialog.getName(),
            dialog.getBirthDate().toString("yyyy-MM-dd"),
            dialog.getPhone(),
            dialog.getAddress()
        );
        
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
    if (!m_dbManager->isConnected()) {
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
        bool success = m_dbManager->deletePatient(id);
        if (success) {
            QMessageBox::information(this, "Успех", "Пациент удалён!");
            loadPatients();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось удалить пациента!");
        }
    }
}

void MainWindow::addDoctor()
{
    if (!m_dbManager->isConnected()) {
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
        
        bool success = m_dbManager->addDoctor(nameEdit->text(), specializationEdit->text());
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
    if (!m_dbManager->isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedDoctorId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите врача для редактирования!");
        return;
    }
    
    QSqlQuery query = m_dbManager->getDoctorById(id);
    if (!query.next()) {
        QMessageBox::critical(this, "Ошибка", "Врач не найден!");
        return;
    }
    
    QDialog dialog(this);
    dialog.setWindowTitle("Редактировать врача");
    dialog.setModal(true);
    
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QFormLayout *formLayout = new QFormLayout();
    
    QLineEdit *nameEdit = new QLineEdit(query.value("name").toString(), &dialog);
    QLineEdit *specializationEdit = new QLineEdit(query.value("specialization").toString(), &dialog);
    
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
        
        bool success = m_dbManager->updateDoctor(id, nameEdit->text(), specializationEdit->text());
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
    if (!m_dbManager->isConnected()) {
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
        bool success = m_dbManager->deleteDoctor(id);
        if (success) {
            QMessageBox::information(this, "Успех", "Врач удалён!");
            loadDoctors();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось удалить врача!");
        }
    }
}

void MainWindow::addAppointment()
{
    if (!m_dbManager->isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    AppointmentDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        bool success = m_dbManager->addAppointment(
            dialog.getPatientId(),
            dialog.getDoctorId(),
            dialog.getDateTime().toString("yyyy-MM-dd hh:mm:ss"),
            dialog.getReason()
        );
        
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
    if (!m_dbManager->isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int id = getSelectedAppointmentId();
    if (id < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите запись для редактирования!");
        return;
    }
    
    QSqlQuery query = m_dbManager->getAppointments();
    int patientId = -1, doctorId = -1;
    QDateTime dateTime;
    QString reason;
    
    while (query.next()) {
        if (query.value("id").toInt() == id) {
            patientId = query.value("patient_id").toInt();
            doctorId = query.value("doctor_id").toInt();
            dateTime = query.value("appointment_date").toDateTime();
            reason = query.value("reason").toString();
            break;
        }
    }
    
    if (patientId < 0) {
        QMessageBox::critical(this, "Ошибка", "Запись не найдена!");
        return;
    }
    
    AppointmentDialog dialog(id, patientId, doctorId, dateTime, reason, this);
    if (dialog.exec() == QDialog::Accepted) {
        bool success = m_dbManager->updateAppointment(
            id,
            dialog.getPatientId(),
            dialog.getDoctorId(),
            dialog.getDateTime().toString("yyyy-MM-dd hh:mm:ss"),
            dialog.getReason()
        );
        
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
    if (!m_dbManager->isConnected()) {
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
        bool success = m_dbManager->deleteAppointment(id);
        if (success) {
            QMessageBox::information(this, "Успех", "Запись удалена!");
            loadAppointments();
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось удалить запись!");
        }
    }
}

void MainWindow::addVisitHistory()
{
    if (!m_dbManager->isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int appointmentId = getSelectedAppointmentId();
    if (appointmentId < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите запись для добавления истории!");
        return;
    }
    
    QDialog dialog(this);
    dialog.setWindowTitle("Добавить историю посещения");
    dialog.setModal(true);
    dialog.resize(500, 400);
    
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QFormLayout *formLayout = new QFormLayout();
    
    QTextEdit *diagnosisEdit = new QTextEdit(&dialog);
    QTextEdit *treatmentEdit = new QTextEdit(&dialog);
    QTextEdit *notesEdit = new QTextEdit(&dialog);
    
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
        bool success = m_dbManager->addVisitHistory(
            appointmentId,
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
    if (!m_dbManager->isConnected()) {
        QMessageBox::warning(this, "Предупреждение", "Не подключено к базе данных!");
        return;
    }
    
    int patientId = getSelectedPatientId();
    if (patientId < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите пациента!");
        return;
    }
    
    QSqlQuery query = m_dbManager->getVisitHistory(patientId);
    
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
    while (query.next()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(query.value("visit_date").toDateTime().toString("yyyy-MM-dd hh:mm")));
        table->setItem(row, 1, new QTableWidgetItem(query.value("doctor_name").toString()));
        table->setItem(row, 2, new QTableWidgetItem(query.value("diagnosis").toString()));
        table->setItem(row, 3, new QTableWidgetItem(query.value("treatment").toString()));
        table->setItem(row, 4, new QTableWidgetItem(query.value("notes").toString()));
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

void MainWindow::showStatistics()
{
    if (m_statisticsWidget) {
        m_statisticsWidget->refreshStatistics();
        m_tabWidget->setCurrentIndex(4);
    }
}

