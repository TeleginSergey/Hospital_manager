#ifndef DATABASECONNECTION_H
#define DATABASECONNECTION_H

#include <QSqlDatabase>
#include <QString>

// Класс для управления подключением к базе данных
class DatabaseConnection
{
public:
    static DatabaseConnection& getInstance();
    
    // Подключиться к базе данных
    bool connect(const QString& host, const QString& database,
                 const QString& user, const QString& password, int port = 5432);
    
    // Отключиться от базы данных
    void disconnect();
    
    // Проверить подключение
    bool isConnected() const;
    
    // Получить объект базы данных
    QSqlDatabase& getDatabase();
    
    // Инициализировать таблицы
    bool initializeTables();
    
private:
    DatabaseConnection() = default;
    ~DatabaseConnection() = default;
    DatabaseConnection(const DatabaseConnection&) = delete;
    DatabaseConnection& operator=(const DatabaseConnection&) = delete;
    
    QSqlDatabase m_database;
    bool createTables();
};

#endif // DATABASECONNECTION_H

