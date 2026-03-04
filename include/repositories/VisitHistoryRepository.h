#ifndef VISITHISTORYREPOSITORY_H
#define VISITHISTORYREPOSITORY_H

#include "repositories/IVisitHistoryRepository.h"

// Реализация репозитория для работы с историей посещений
class VisitHistoryRepository : public IVisitHistoryRepository
{
public:
    VisitHistoryRepository() = default;
    ~VisitHistoryRepository() override = default;
    
    QList<VisitHistory> findAll() override;
    QList<VisitHistoryDto> findAllWithNames() override;
    VisitHistory findById(int id) override;
    QList<VisitHistory> findByPatientId(int patientId) override;
    QList<VisitHistoryDto> findByPatientIdWithNames(int patientId) override;
    bool create(int patientId, int doctorId, const QString& diagnosis,
                const QString& treatment, const QString& notes) override;
    bool remove(int id) override;
};

#endif // VISITHISTORYREPOSITORY_H

