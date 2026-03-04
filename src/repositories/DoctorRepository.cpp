// ============================================================================
// Включаемые файлы
// ============================================================================
#include "repositories/DoctorRepository.h"
#include "repositories/DatabaseConnection.h"
#include "domain/Doctor.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// ============================================================================
// Получение всех врачей
// ============================================================================
QList<Doctor> DoctorRepository::findAll()
{
    QList<Doctor> doctors;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return doctors;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.exec("SELECT * FROM doctors ORDER BY name");
    
    while (query.next()) {
        Doctor doctor(
            query.value("id").toInt(),
            query.value("name").toString(),
            query.value("specialization").toString()
        );
        doctors.append(doctor);
    }
    
    return doctors;
}

// ============================================================================
// Поиск врача по ID
// ============================================================================
Doctor DoctorRepository::findById(int id)
{
    Doctor doctor;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return doctor;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("SELECT * FROM doctors WHERE id = :id");
    query.bindValue(":id", id);
    query.exec();
    
    if (query.next()) {
        doctor = Doctor(
            query.value("id").toInt(),
            query.value("name").toString(),
            query.value("specialization").toString()
        );
    }
    
    return doctor;
}

// ============================================================================
// Сохранение врача (создание или обновление)
// ============================================================================
bool DoctorRepository::save(const Doctor& doctor)
{
    if (doctor.getId() > 0) {
        return update(doctor);
    } else {
        return create(doctor);
    }
}

// ============================================================================
// Создание нового врача
// ============================================================================
bool DoctorRepository::create(const Doctor& doctor)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("INSERT INTO doctors (name, specialization) "
                  "VALUES (:name, :specialization)");
    query.bindValue(":name", doctor.getName());
    query.bindValue(":specialization", doctor.getSpecialization());
    
    if (!query.exec()) {
        qDebug() << "Ошибка добавления врача:" << query.lastError().text();
        return false;
    }
    return true;
}

// ============================================================================
// Обновление существующего врача
// ============================================================================
bool DoctorRepository::update(const Doctor& doctor)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("UPDATE doctors SET name = :name, specialization = :specialization "
                  "WHERE id = :id");
    query.bindValue(":id", doctor.getId());
    query.bindValue(":name", doctor.getName());
    query.bindValue(":specialization", doctor.getSpecialization());
    
    if (!query.exec()) {
        qDebug() << "Ошибка обновления врача:" << query.lastError().text();
        return false;
    }
    return true;
}

// ============================================================================
// Удаление врача
// ============================================================================
bool DoctorRepository::remove(int id)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("DELETE FROM doctors WHERE id = :id");
    query.bindValue(":id", id);
    
    if (!query.exec()) {
        qDebug() << "Ошибка удаления врача:" << query.lastError().text();
        return false;
    }
    return true;
}

