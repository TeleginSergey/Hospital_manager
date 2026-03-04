#ifndef IDOCTORREPOSITORY_H
#define IDOCTORREPOSITORY_H

#include "domain/Doctor.h"
#include <QList>
#include <QString>

// Интерфейс репозитория для работы с врачами
class IDoctorRepository
{
public:
    virtual ~IDoctorRepository() = default;
    
    // Получить всех врачей
    virtual QList<Doctor> findAll() = 0;
    
    // Найти врача по ID
    virtual Doctor findById(int id) = 0;
    
    // Сохранить врача (создать или обновить)
    virtual bool save(const Doctor& doctor) = 0;
    
    // Создать нового врача
    virtual bool create(const Doctor& doctor) = 0;
    
    // Обновить существующего врача
    virtual bool update(const Doctor& doctor) = 0;
    
    // Удалить врача
    virtual bool remove(int id) = 0;
};

#endif // IDOCTORREPOSITORY_H

