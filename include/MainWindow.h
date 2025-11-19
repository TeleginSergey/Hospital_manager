#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QTabWidget>
#include <QLineEdit>
#include <QLabel>
#include <QMessageBox>
#include <QDateTimeEdit>
#include <QComboBox>
#include "DatabaseManager.h"
#include "StatisticsWidget.h"

QT_BEGIN_NAMESPACE
class QAction;
class QMenu;
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void connectToDatabase();
    void refreshPatients();
    void refreshDoctors();
    void refreshAppointments();
    void refreshVisitHistory();
    
    void addPatient();
    void editPatient();
    void deletePatient();
    
    void addDoctor();
    void editDoctor();
    void deleteDoctor();
    
    void addAppointment();
    void editAppointment();
    void deleteAppointment();
    
    void addVisitHistory();
    void viewPatientHistory();
    
    void showStatistics();

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void createPatientsTab();
    void createDoctorsTab();
    void createAppointmentsTab();
    void createVisitHistoryTab();
    void createStatisticsTab();
    
    void loadPatients();
    void loadDoctors();
    void loadAppointments();
    void loadVisitHistory();
    
    int getSelectedPatientId();
    int getSelectedDoctorId();
    int getSelectedAppointmentId();
    
    QTabWidget *m_tabWidget;
    
    // Пациенты
    QTableWidget *m_patientsTable;
    QPushButton *m_addPatientBtn;
    QPushButton *m_editPatientBtn;
    QPushButton *m_deletePatientBtn;
    
    // Врачи
    QTableWidget *m_doctorsTable;
    QPushButton *m_addDoctorBtn;
    QPushButton *m_editDoctorBtn;
    QPushButton *m_deleteDoctorBtn;
    
    // Записи
    QTableWidget *m_appointmentsTable;
    QPushButton *m_addAppointmentBtn;
    QPushButton *m_editAppointmentBtn;
    QPushButton *m_deleteAppointmentBtn;
    
    // История посещений
    QTableWidget *m_visitHistoryTable;
    QPushButton *m_addVisitHistoryBtn;
    QPushButton *m_viewHistoryBtn;
    
    // Статистика
    StatisticsWidget *m_statisticsWidget;
    
    DatabaseManager *m_dbManager;
    
    QAction *m_connectAction;
    QAction *m_exitAction;
};

#endif // MAINWINDOW_H


