// ============================================================================
// Включаемые файлы
// ============================================================================
#include "repositories/DatabaseConnection.h"
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>

// ============================================================================
// Singleton паттерн
// ============================================================================
DatabaseConnection& DatabaseConnection::getInstance()
{
    static DatabaseConnection instance;
    return instance;
}

// ============================================================================
// Подключение к базе данных
// ============================================================================
bool DatabaseConnection::connect(const QString& host, const QString& database,
                                 const QString& user, const QString& password, int port)
{
    m_database = QSqlDatabase::addDatabase("QPSQL");
    m_database.setHostName(host);
    m_database.setDatabaseName(database);
    m_database.setUserName(user);
    m_database.setPassword(password);
    m_database.setPort(port);
    
    if (!m_database.open()) {
        qDebug() << "Ошибка подключения к БД:" << m_database.lastError().text();
        return false;
    }
    
    return initializeTables();
}

void DatabaseConnection::disconnect()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}

bool DatabaseConnection::isConnected() const
{
    return m_database.isOpen();
}

QSqlDatabase& DatabaseConnection::getDatabase()
{
    return m_database;
}

bool DatabaseConnection::initializeTables()
{
    return createTables();
}

// ============================================================================
// Создание таблиц базы данных
// ============================================================================
bool DatabaseConnection::createTables()
{
    QSqlQuery query(m_database);

    // Таблица пациентов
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

