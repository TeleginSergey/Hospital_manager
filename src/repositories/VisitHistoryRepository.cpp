// ============================================================================
// Включаемые файлы
// ============================================================================
#include "repositories/VisitHistoryRepository.h"
#include "repositories/DatabaseConnection.h"
#include "repositories/VisitHistoryDto.h"
#include "domain/VisitHistory.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDateTime>

// ============================================================================
// Получение всей истории
// ============================================================================
QList<VisitHistory> VisitHistoryRepository::findAll()
{
    QList<VisitHistory> history;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return history;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.exec("SELECT vh.*, a.patient_id, p.name as patient_name, "
               "d.name as doctor_name FROM visit_history vh "
               "JOIN appointments a ON vh.appointment_id = a.id "
               "JOIN patients p ON a.patient_id = p.id "
               "LEFT JOIN doctors d ON a.doctor_id = d.id "
               "ORDER BY vh.visit_date DESC");
    
    while (query.next()) {
        VisitHistory visit(
            query.value("id").toInt(),
            query.value("appointment_id").toInt(),
            query.value("visit_date").toDateTime(),
            query.value("diagnosis").toString(),
            query.value("treatment").toString(),
            query.value("notes").toString()
        );
        history.append(visit);
    }
    
    return history;
}

// ============================================================================
// Получение всей истории с именами (для отображения)
// ============================================================================
QList<VisitHistoryDto> VisitHistoryRepository::findAllWithNames()
{
    QList<VisitHistoryDto> history;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return history;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.exec("SELECT vh.*, a.patient_id, p.name as patient_name, "
               "d.name as doctor_name FROM visit_history vh "
               "JOIN appointments a ON vh.appointment_id = a.id "
               "JOIN patients p ON a.patient_id = p.id "
               "LEFT JOIN doctors d ON a.doctor_id = d.id "
               "ORDER BY vh.visit_date DESC");
    
    while (query.next()) {
        VisitHistory visit(
            query.value("id").toInt(),
            query.value("appointment_id").toInt(),
            query.value("visit_date").toDateTime(),
            query.value("diagnosis").toString(),
            query.value("treatment").toString(),
            query.value("notes").toString()
        );
        
        VisitHistoryDto dto(
            visit,
            query.value("patient_name").toString(),
            query.value("doctor_name").toString()
        );
        history.append(dto);
    }
    
    return history;
}

// ============================================================================
// Поиск записи истории по ID
// ============================================================================
VisitHistory VisitHistoryRepository::findById(int id)
{
    VisitHistory visit;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return visit;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("SELECT * FROM visit_history WHERE id = :id");
    query.bindValue(":id", id);
    query.exec();
    
    if (query.next()) {
        visit = VisitHistory(
            query.value("id").toInt(),
            query.value("appointment_id").toInt(),
            query.value("visit_date").toDateTime(),
            query.value("diagnosis").toString(),
            query.value("treatment").toString(),
            query.value("notes").toString()
        );
    }
    
    return visit;
}

// ============================================================================
// Получение истории по пациенту
// ============================================================================
QList<VisitHistory> VisitHistoryRepository::findByPatientId(int patientId)
{
    QList<VisitHistory> history;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return history;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("SELECT vh.*, a.patient_id, p.name as patient_name, "
                  "d.name as doctor_name FROM visit_history vh "
                  "JOIN appointments a ON vh.appointment_id = a.id "
                  "JOIN patients p ON a.patient_id = p.id "
                  "LEFT JOIN doctors d ON a.doctor_id = d.id "
                  "WHERE a.patient_id = :patient_id "
                  "ORDER BY vh.visit_date DESC");
    query.bindValue(":patient_id", patientId);
    query.exec();
    
    while (query.next()) {
        VisitHistory visit(
            query.value("id").toInt(),
            query.value("appointment_id").toInt(),
            query.value("visit_date").toDateTime(),
            query.value("diagnosis").toString(),
            query.value("treatment").toString(),
            query.value("notes").toString()
        );
        history.append(visit);
    }
    
    return history;
}

// ============================================================================
// Получение истории по пациенту с именами (для отображения)
// ============================================================================
QList<VisitHistoryDto> VisitHistoryRepository::findByPatientIdWithNames(int patientId)
{
    QList<VisitHistoryDto> history;
    
    if (!DatabaseConnection::getInstance().isConnected()) {
        return history;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("SELECT vh.*, a.patient_id, p.name as patient_name, "
                  "d.name as doctor_name FROM visit_history vh "
                  "JOIN appointments a ON vh.appointment_id = a.id "
                  "JOIN patients p ON a.patient_id = p.id "
                  "LEFT JOIN doctors d ON a.doctor_id = d.id "
                  "WHERE a.patient_id = :patient_id "
                  "ORDER BY vh.visit_date DESC");
    query.bindValue(":patient_id", patientId);
    query.exec();
    
    while (query.next()) {
        VisitHistory visit(
            query.value("id").toInt(),
            query.value("appointment_id").toInt(),
            query.value("visit_date").toDateTime(),
            query.value("diagnosis").toString(),
            query.value("treatment").toString(),
            query.value("notes").toString()
        );
        
        VisitHistoryDto dto(
            visit,
            query.value("patient_name").toString(),
            query.value("doctor_name").toString()
        );
        history.append(dto);
    }
    
    return history;
}

// ============================================================================
// Создание новой записи истории
// ============================================================================
bool VisitHistoryRepository::create(int patientId, int doctorId, const QString& diagnosis,
                                   const QString& treatment, const QString& notes)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    
    // Проверяем, есть ли уже запись на приём для этого пациента и врача
    query.prepare("SELECT id FROM appointments WHERE patient_id = :patient_id AND doctor_id = :doctor_id "
                  "ORDER BY appointment_date DESC LIMIT 1");
    query.bindValue(":patient_id", patientId);
    query.bindValue(":doctor_id", doctorId);
    
    int appointmentId = -1;
    if (query.exec() && query.next()) {
        appointmentId = query.value("id").toInt();
    } else {
        // Создаем новую запись на приём
        query.prepare("INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason) "
                      "VALUES (:patient_id, :doctor_id, CURRENT_TIMESTAMP, :reason) RETURNING id");
        query.bindValue(":patient_id", patientId);
        query.bindValue(":doctor_id", doctorId);
        query.bindValue(":reason", "История посещения");
        
        if (!query.exec() || !query.next()) {
            qDebug() << "Ошибка создания записи на приём:" << query.lastError().text();
            return false;
        }
        appointmentId = query.value("id").toInt();
    }
    
    // Добавляем историю посещения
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

// ============================================================================
// Удаление записи истории
// ============================================================================
bool VisitHistoryRepository::remove(int id)
{
    if (!DatabaseConnection::getInstance().isConnected()) {
        return false;
    }
    
    QSqlQuery query(DatabaseConnection::getInstance().getDatabase());
    query.prepare("DELETE FROM visit_history WHERE id = :id");
    query.bindValue(":id", id);
    
    if (!query.exec()) {
        qDebug() << "Ошибка удаления истории посещения:" << query.lastError().text();
        return false;
    }
    return true;
}

