#include "DatabaseManager.h"
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>

DatabaseManager& DatabaseManager::getInstance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::connectToDatabase(const QString& host, 
                                       const QString& database,
                                       const QString& user,
                                       const QString& password,
                                       int port)
{
    m_db = QSqlDatabase::addDatabase("QPSQL");
    m_db.setHostName(host);
    m_db.setDatabaseName(database);
    m_db.setUserName(user);
    m_db.setPassword(password);
    m_db.setPort(port);
    
    if (!m_db.open()) {
        qDebug() << "Ошибка подключения к БД:" << m_db.lastError().text();
        return false;
    }
    
    return initializeDatabase();
}

bool DatabaseManager::initializeDatabase()
{
    return createTables();
}

bool DatabaseManager::createTables()
{
    QSqlQuery query(m_db);

    query.exec("CREATE TABLE IF NOT EXISTS patients ("
               "id SERIAL PRIMARY KEY,"
               "name VARCHAR(255) NOT NULL,"
               "birth_date DATE NOT NULL,"
               "phone VARCHAR(50),"
               "address TEXT"
               ")");
    
    if (query.lastError().isValid()) {
        qDebug() << "Ошибка создания таблицы patients:" << query.lastError().text();
        return false;
    }
    
    // Таблица врачей
    query.exec("CREATE TABLE IF NOT EXISTS doctors ("
               "id SERIAL PRIMARY KEY,"
               "name VARCHAR(255) NOT NULL,"
               "specialization VARCHAR(255) NOT NULL"
               ")");
    
    if (query.lastError().isValid()) {
        qDebug() << "Ошибка создания таблицы doctors:" << query.lastError().text();
        return false;
    }
    
    // Таблица записей на приём
    query.exec("CREATE TABLE IF NOT EXISTS appointments ("
               "id SERIAL PRIMARY KEY,"
               "patient_id INTEGER REFERENCES patients(id) ON DELETE CASCADE,"
               "doctor_id INTEGER REFERENCES doctors(id) ON DELETE CASCADE,"
               "appointment_date TIMESTAMP NOT NULL,"
               "reason TEXT"
               ")");
    
    if (query.lastError().isValid()) {
        qDebug() << "Ошибка создания таблицы appointments:" << query.lastError().text();
        return false;
    }
    
    // Таблица истории посещений
    query.exec("CREATE TABLE IF NOT EXISTS visit_history ("
               "id SERIAL PRIMARY KEY,"
               "appointment_id INTEGER REFERENCES appointments(id) ON DELETE CASCADE,"
               "visit_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
               "diagnosis TEXT,"
               "treatment TEXT,"
               "notes TEXT"
               ")");
    
    if (query.lastError().isValid()) {
        qDebug() << "Ошибка создания таблицы visit_history:" << query.lastError().text();
        return false;
    }
    
    return true;
}

bool DatabaseManager::isConnected() const
{
    return m_db.isOpen();
}

void DatabaseManager::closeConnection()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

// Пациенты
bool DatabaseManager::addPatient(const QString& name, const QString& birthDate,
                                const QString& phone, const QString& address)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO patients (name, birth_date, phone, address) "
                  "VALUES (:name, :birth_date, :phone, :address)");
    query.bindValue(":name", name);
    query.bindValue(":birth_date", birthDate);
    query.bindValue(":phone", phone);
    query.bindValue(":address", address);
    
    if (!query.exec()) {
        qDebug() << "Ошибка добавления пациента:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updatePatient(int id, const QString& name, 
                                   const QString& birthDate,
                                   const QString& phone, const QString& address)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE patients SET name = :name, birth_date = :birth_date, "
                  "phone = :phone, address = :address WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":name", name);
    query.bindValue(":birth_date", birthDate);
    query.bindValue(":phone", phone);
    query.bindValue(":address", address);
    
    if (!query.exec()) {
        qDebug() << "Ошибка обновления пациента:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deletePatient(int id)
{
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM patients WHERE id = :id");
    query.bindValue(":id", id);
    
    if (!query.exec()) {
        qDebug() << "Ошибка удаления пациента:" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery DatabaseManager::getPatients()
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.exec("SELECT * FROM patients ORDER BY name");
    }
    return query;
}

QSqlQuery DatabaseManager::getPatientById(int id)
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.prepare("SELECT * FROM patients WHERE id = :id");
        query.bindValue(":id", id);
        query.exec();
    }
    return query;
}

// Врачи
bool DatabaseManager::addDoctor(const QString& name, const QString& specialization)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO doctors (name, specialization) "
                  "VALUES (:name, :specialization)");
    query.bindValue(":name", name);
    query.bindValue(":specialization", specialization);
    
    if (!query.exec()) {
        qDebug() << "Ошибка добавления врача:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateDoctor(int id, const QString& name, 
                                  const QString& specialization)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE doctors SET name = :name, specialization = :specialization "
                  "WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":name", name);
    query.bindValue(":specialization", specialization);
    
    if (!query.exec()) {
        qDebug() << "Ошибка обновления врача:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteDoctor(int id)
{
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM doctors WHERE id = :id");
    query.bindValue(":id", id);
    
    if (!query.exec()) {
        qDebug() << "Ошибка удаления врача:" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery DatabaseManager::getDoctors()
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.exec("SELECT * FROM doctors ORDER BY name");
    }
    return query;
}

QSqlQuery DatabaseManager::getDoctorById(int id)
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.prepare("SELECT * FROM doctors WHERE id = :id");
        query.bindValue(":id", id);
        query.exec();
    }
    return query;
}

// Записи на приём
bool DatabaseManager::addAppointment(int patientId, int doctorId, 
                                    const QString& dateTime, 
                                    const QString& reason)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason) "
                  "VALUES (:patient_id, :doctor_id, :appointment_date, :reason)");
    query.bindValue(":patient_id", patientId);
    query.bindValue(":doctor_id", doctorId);
    query.bindValue(":appointment_date", dateTime);
    query.bindValue(":reason", reason);
    
    if (!query.exec()) {
        qDebug() << "Ошибка добавления записи:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateAppointment(int id, int patientId, int doctorId,
                                       const QString& dateTime, const QString& reason)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE appointments SET patient_id = :patient_id, "
                  "doctor_id = :doctor_id, appointment_date = :appointment_date, "
                  "reason = :reason WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":patient_id", patientId);
    query.bindValue(":doctor_id", doctorId);
    query.bindValue(":appointment_date", dateTime);
    query.bindValue(":reason", reason);
    
    if (!query.exec()) {
        qDebug() << "Ошибка обновления записи:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteAppointment(int id)
{
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM appointments WHERE id = :id");
    query.bindValue(":id", id);
    
    if (!query.exec()) {
        qDebug() << "Ошибка удаления записи:" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery DatabaseManager::getAppointments()
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.exec("SELECT a.*, p.name as patient_name, d.name as doctor_name, "
                   "d.specialization FROM appointments a "
                   "LEFT JOIN patients p ON a.patient_id = p.id "
                   "LEFT JOIN doctors d ON a.doctor_id = d.id "
                   "ORDER BY a.appointment_date");
    }
    return query;
}

QSqlQuery DatabaseManager::getAppointmentsByPatient(int patientId)
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.prepare("SELECT a.*, p.name as patient_name, d.name as doctor_name, "
                      "d.specialization FROM appointments a "
                      "LEFT JOIN patients p ON a.patient_id = p.id "
                      "LEFT JOIN doctors d ON a.doctor_id = d.id "
                      "WHERE a.patient_id = :patient_id "
                      "ORDER BY a.appointment_date");
        query.bindValue(":patient_id", patientId);
        query.exec();
    }
    return query;
}

QSqlQuery DatabaseManager::getAppointmentsByDoctor(int doctorId)
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.prepare("SELECT a.*, p.name as patient_name, d.name as doctor_name, "
                      "d.specialization FROM appointments a "
                      "LEFT JOIN patients p ON a.patient_id = p.id "
                      "LEFT JOIN doctors d ON a.doctor_id = d.id "
                      "WHERE a.doctor_id = :doctor_id "
                      "ORDER BY a.appointment_date");
        query.bindValue(":doctor_id", doctorId);
        query.exec();
    }
    return query;
}

// История посещений
bool DatabaseManager::addVisitHistory(int appointmentId, const QString& diagnosis,
                                     const QString& treatment, const QString& notes)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO visit_history (appointment_id, diagnosis, treatment, notes) "
                  "VALUES (:appointment_id, :diagnosis, :treatment, :notes)");
    query.bindValue(":appointment_id", appointmentId);
    query.bindValue(":diagnosis", diagnosis);
    query.bindValue(":treatment", treatment);
    query.bindValue(":notes", notes);
    
    if (!query.exec()) {
        qDebug() << "Ошибка добавления истории посещения:" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery DatabaseManager::getVisitHistory(int patientId)
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.prepare("SELECT vh.*, a.patient_id, p.name as patient_name, "
                      "d.name as doctor_name FROM visit_history vh "
                      "JOIN appointments a ON vh.appointment_id = a.id "
                      "JOIN patients p ON a.patient_id = p.id "
                      "LEFT JOIN doctors d ON a.doctor_id = d.id "
                      "WHERE a.patient_id = :patient_id "
                      "ORDER BY vh.visit_date DESC");
        query.bindValue(":patient_id", patientId);
        query.exec();
    }
    return query;
}

QSqlQuery DatabaseManager::getAllVisitHistory()
{
    QSqlQuery query(m_db);
    if (m_db.isOpen()) {
        query.exec("SELECT vh.*, a.patient_id, p.name as patient_name, "
                   "d.name as doctor_name FROM visit_history vh "
                   "JOIN appointments a ON vh.appointment_id = a.id "
                   "JOIN patients p ON a.patient_id = p.id "
                   "LEFT JOIN doctors d ON a.doctor_id = d.id "
                   "ORDER BY vh.visit_date DESC");
    }
    return query;
}

