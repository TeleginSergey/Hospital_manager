#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <memory>

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    static DatabaseManager& getInstance();
    
    bool connectToDatabase(const QString& host, 
                          const QString& database,
                          const QString& user,
                          const QString& password,
                          int port = 5432);
    
    bool initializeDatabase();
    bool isConnected() const;
    void closeConnection();
    
    // Пациенты
    bool addPatient(const QString& name, const QString& birthDate, 
                   const QString& phone, const QString& address);
    bool updatePatient(int id, const QString& name, const QString& birthDate,
                      const QString& phone, const QString& address);
    bool deletePatient(int id);
    QSqlQuery getPatients();
    QSqlQuery getPatientById(int id);
    
    // Врачи
    bool addDoctor(const QString& name, const QString& specialization);
    bool updateDoctor(int id, const QString& name, const QString& specialization);
    bool deleteDoctor(int id);
    QSqlQuery getDoctors();
    QSqlQuery getDoctorById(int id);
    
    // Записи на приём
    bool addAppointment(int patientId, int doctorId, const QString& dateTime, 
                       const QString& reason);
    bool updateAppointment(int id, int patientId, int doctorId, 
                          const QString& dateTime, const QString& reason);
    bool deleteAppointment(int id);
    QSqlQuery getAppointments();
    QSqlQuery getAppointmentsByPatient(int patientId);
    QSqlQuery getAppointmentsByDoctor(int doctorId);
    
    // История посещений
    bool addVisitHistory(int appointmentId, const QString& diagnosis, 
                        const QString& treatment, const QString& notes);
    QSqlQuery getVisitHistory(int patientId);
    QSqlQuery getAllVisitHistory();

private:
    DatabaseManager() = default;
    ~DatabaseManager() = default;
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
    
    QSqlDatabase m_db;
    bool createTables();
};

#endif // DATABASEMANAGER_H


