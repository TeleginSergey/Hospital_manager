#ifndef IVISITHISTORYREPOSITORY_H
#define IVISITHISTORYREPOSITORY_H

#include "domain/VisitHistory.h"
#include "repositories/VisitHistoryDto.h"
#include <QList>

// Интерфейс репозитория для работы с историей посещений
class IVisitHistoryRepository
{
public:
    virtual ~IVisitHistoryRepository() = default;
    
    // Получить всю историю
    virtual QList<VisitHistory> findAll() = 0;
    
    // Получить всю историю с именами (для отображения)
    virtual QList<VisitHistoryDto> findAllWithNames() = 0;
    
    // Найти запись истории по ID
    virtual VisitHistory findById(int id) = 0;
    
    // Получить историю по пациенту
    virtual QList<VisitHistory> findByPatientId(int patientId) = 0;
    
    // Получить историю по пациенту с именами (для отображения)
    virtual QList<VisitHistoryDto> findByPatientIdWithNames(int patientId) = 0;
    
    // Создать новую запись истории
    virtual bool create(int patientId, int doctorId, const QString& diagnosis,
                       const QString& treatment, const QString& notes) = 0;
    
    // Удалить запись истории
    virtual bool remove(int id) = 0;
};

#endif // IVISITHISTORYREPOSITORY_H

