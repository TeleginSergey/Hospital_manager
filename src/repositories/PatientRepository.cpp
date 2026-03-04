// ============================================================================
// Включаемые файлы
// ============================================================================
#include "repositories/PatientRepository.h"
#include "repositories/DatabaseConnection.h"
#include "domain/Patient.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// ============================================================================
// Получение всех пациентов
// ============================================================================
QList<Patient> PatientRepository::findAll()
{
    QList<Patient> patients;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return patients;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.exec("SELECT * FROM patients ORDER BY name");
    
    while (query.next()) {
        Patient patient(
            query.value("id").toInt(),
            query.value("name").toString(),
            query.value("birth_date").toDate(),
            query.value("phone").toString(),
            query.value("address").toString()
        );
        patients.append(patient);
    }
    
    return patients;
}

// ============================================================================
// Поиск пациента по ID
// ============================================================================
Patient PatientRepository::findById(int id)
{
    Patient patient;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return patient;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("SELECT * FROM patients WHERE id = :id");
    query.bindValue(":id", id);
    query.exec();
    
    if (query.next()) {
        patient = Patient(
            query.value("id").toInt(),
            query.value("name").toString(),
            query.value("birth_date").toDate(),
            query.value("phone").toString(),
            query.value("address").toString()
        );
    }
    
    return patient;
}

// ============================================================================
// Сохранение пациента (создание или обновление)
// ============================================================================
bool PatientRepository::save(const Patient& patient)
{
    if (patient.getId() > 0) {
        return update(patient);
    } else {
        return create(patient);
    }
}

// ============================================================================
// Создание нового пациента
// ============================================================================
bool PatientRepository::create(const Patient& patient)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("INSERT INTO patients (name, birth_date, phone, address) "
                  "VALUES (:name, :birth_date, :phone, :address)");
    query.bindValue(":name", patient.getName());
    query.bindValue(":birth_date", patient.getBirthDate().toString("yyyy-MM-dd"));
    query.bindValue(":phone", patient.getPhone());
    query.bindValue(":address", patient.getAddress());
    
    if (!query.exec()) {
        qDebug() << "Ошибка добавления пациента:" << query.lastError().text();
        return false;
    }
    return true;
}

// ============================================================================
// Обновление существующего пациента
// ============================================================================
bool PatientRepository::update(const Patient& patient)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("UPDATE patients SET name = :name, birth_date = :birth_date, "
                  "phone = :phone, address = :address WHERE id = :id");
    query.bindValue(":id", patient.getId());
    query.bindValue(":name", patient.getName());
    query.bindValue(":birth_date", patient.getBirthDate().toString("yyyy-MM-dd"));
    query.bindValue(":phone", patient.getPhone());
    query.bindValue(":address", patient.getAddress());
    
    if (!query.exec()) {
        qDebug() << "Ошибка обновления пациента:" << query.lastError().text();
        return false;
    }
    return true;
}

// ============================================================================
// Удаление пациента
// ============================================================================
bool PatientRepository::remove(int id)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("DELETE FROM patients WHERE id = :id");
    query.bindValue(":id", id);
    
    if (!query.exec()) {
        qDebug() << "Ошибка удаления пациента:" << query.lastError().text();
        return false;
    }
    return true;
}

