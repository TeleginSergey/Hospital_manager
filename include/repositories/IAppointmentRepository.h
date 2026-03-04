#ifndef IAPPOINTMENTREPOSITORY_H
#define IAPPOINTMENTREPOSITORY_H

#include "domain/Appointment.h"
#include "repositories/AppointmentDto.h"
#include <QList>

// Интерфейс репозитория для работы с записями на приём
class IAppointmentRepository
{
public:
    virtual ~IAppointmentRepository() = default;
    
    // Получить все записи
    virtual QList<Appointment> findAll() = 0;
    
    // Получить все записи с именами (для отображения)
    virtual QList<AppointmentDto> findAllWithNames() = 0;
    
    // Найти запись по ID
    virtual Appointment findById(int id) = 0;
    
    // Получить записи по пациенту
    virtual QList<Appointment> findByPatientId(int patientId) = 0;
    
    // Получить записи по врачу
    virtual QList<Appointment> findByDoctorId(int doctorId) = 0;
    
    // Сохранить запись (создать или обновить)
    virtual bool save(const Appointment& appointment) = 0;
    
    // Создать новую запись
    virtual bool create(const Appointment& appointment) = 0;
    
    // Обновить существующую запись
    virtual bool update(const Appointment& appointment) = 0;
    
    // Удалить запись
    virtual bool remove(int id) = 0;
};

#endif // IAPPOINTMENTREPOSITORY_H

