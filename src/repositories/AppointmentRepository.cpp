// ============================================================================
// Включаемые файлы
// ============================================================================
#include "repositories/AppointmentRepository.h"
#include "repositories/DatabaseConnection.h"
#include "repositories/AppointmentDto.h"
#include "domain/Appointment.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// ============================================================================
// Получение всех записей
// ============================================================================
QList<Appointment> AppointmentRepository::findAll()
{
    QList<Appointment> appointments;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return appointments;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.exec("SELECT * FROM appointments ORDER BY appointment_date");
    
    while (query.next()) {
        Appointment appointment(
            query.value("id").toInt(),
            query.value("patient_id").toInt(),
            query.value("doctor_id").toInt(),
            query.value("appointment_date").toDateTime(),
            query.value("reason").toString()
        );
        appointments.append(appointment);
    }
    
    return appointments;
}

// ============================================================================
// Получение всех записей с именами (для отображения)
// ============================================================================
QList<AppointmentDto> AppointmentRepository::findAllWithNames()
{
    QList<AppointmentDto> appointments;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return appointments;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.exec("SELECT a.*, p.name as patient_name, d.name as doctor_name, "
               "d.specialization FROM appointments a "
               "LEFT JOIN patients p ON a.patient_id = p.id "
               "LEFT JOIN doctors d ON a.doctor_id = d.id "
               "ORDER BY a.appointment_date");
    
    while (query.next()) {
        Appointment appointment(
            query.value("id").toInt(),
            query.value("patient_id").toInt(),
            query.value("doctor_id").toInt(),
            query.value("appointment_date").toDateTime(),
            query.value("reason").toString()
        );
        
        AppointmentDto dto(
            appointment,
            query.value("patient_name").toString(),
            query.value("doctor_name").toString(),
            query.value("specialization").toString()
        );
        appointments.append(dto);
    }
    
    return appointments;
}

// ============================================================================
// Поиск записи по ID
// ============================================================================
Appointment AppointmentRepository::findById(int id)
{
    Appointment appointment;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return appointment;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("SELECT * FROM appointments WHERE id = :id");
    query.bindValue(":id", id);
    query.exec();
    
    if (query.next()) {
        appointment = Appointment(
            query.value("id").toInt(),
            query.value("patient_id").toInt(),
            query.value("doctor_id").toInt(),
            query.value("appointment_date").toDateTime(),
            query.value("reason").toString()
        );
    }
    
    return appointment;
}

// ============================================================================
// Получение записей по пациенту
// ============================================================================
QList<Appointment> AppointmentRepository::findByPatientId(int patientId)
{
    QList<Appointment> appointments;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return appointments;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("SELECT * FROM appointments WHERE patient_id = :patient_id "
                  "ORDER BY appointment_date");
    query.bindValue(":patient_id", patientId);
    query.exec();
    
    while (query.next()) {
        Appointment appointment(
            query.value("id").toInt(),
            query.value("patient_id").toInt(),
            query.value("doctor_id").toInt(),
            query.value("appointment_date").toDateTime(),
            query.value("reason").toString()
        );
        appointments.append(appointment);
    }
    
    return appointments;
}

// ============================================================================
// Получение записей по врачу
// ============================================================================
QList<Appointment> AppointmentRepository::findByDoctorId(int doctorId)
{
    QList<Appointment> appointments;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return appointments;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("SELECT * FROM appointments WHERE doctor_id = :doctor_id "
                  "ORDER BY appointment_date");
    query.bindValue(":doctor_id", doctorId);
    query.exec();
    
    while (query.next()) {
        Appointment appointment(
            query.value("id").toInt(),
            query.value("patient_id").toInt(),
            query.value("doctor_id").toInt(),
            query.value("appointment_date").toDateTime(),
            query.value("reason").toString()
        );
        appointments.append(appointment);
    }
    
    return appointments;
}

// ============================================================================
// Сохранение записи (создание или обновление)
// ============================================================================
bool AppointmentRepository::save(const Appointment& appointment)
{
    if (appointment.getId() > 0) {
        return update(appointment);
    } else {
        return create(appointment);
    }
}

// ============================================================================
// Создание новой записи
// ============================================================================
bool AppointmentRepository::create(const Appointment& appointment)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason) "
                  "VALUES (:patient_id, :doctor_id, :appointment_date, :reason)");
    query.bindValue(":patient_id", appointment.getPatientId());
    query.bindValue(":doctor_id", appointment.getDoctorId());
    query.bindValue(":appointment_date", appointment.getDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    query.bindValue(":reason", appointment.getReason());
    
    if (!query.exec()) {
        qDebug() << "Ошибка добавления записи:" << query.lastError().text();
        return false;
    }
    return true;
}

// ============================================================================
// Обновление существующей записи
// ============================================================================
bool AppointmentRepository::update(const Appointment& appointment)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("UPDATE appointments SET patient_id = :patient_id, "
                  "doctor_id = :doctor_id, appointment_date = :appointment_date, "
                  "reason = :reason WHERE id = :id");
    query.bindValue(":id", appointment.getId());
    query.bindValue(":patient_id", appointment.getPatientId());
    query.bindValue(":doctor_id", appointment.getDoctorId());
    query.bindValue(":appointment_date", appointment.getDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    query.bindValue(":reason", appointment.getReason());
    
    if (!query.exec()) {
        qDebug() << "Ошибка обновления записи:" << query.lastError().text();
        return false;
    }
    return true;
}

// ============================================================================
// Удаление записи
// ============================================================================
bool AppointmentRepository::remove(int id)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("DELETE FROM appointments WHERE id = :id");
    query.bindValue(":id", id);
    
    if (!query.exec()) {
        qDebug() << "Ошибка удаления записи:" << query.lastError().text();
        return false;
    }
    return true;
}

