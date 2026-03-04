#ifndef IPATIENTREPOSITORY_H
#define IPATIENTREPOSITORY_H

#include "domain/Patient.h"
#include <QList>
#include <QString>

// Интерфейс репозитория для работы с пациентами
class IPatientRepository
{
public:
    virtual ~IPatientRepository() = default;
    
    // Получить всех пациентов
    virtual QList<Patient> findAll() = 0;
    
    // Найти пациента по ID
    virtual Patient findById(int id) = 0;
    
    // Сохранить пациента (создать или обновить)
    virtual bool save(const Patient& patient) = 0;
    
    // Создать нового пациента
    virtual bool create(const Patient& patient) = 0;
    
    // Обновить существующего пациента
    virtual bool update(const Patient& patient) = 0;
    
    // Удалить пациента
    virtual bool remove(int id) = 0;
};

#endif // IPATIENTREPOSITORY_H

