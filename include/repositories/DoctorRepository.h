#ifndef DOCTORREPOSITORY_H
#define DOCTORREPOSITORY_H

#include "repositories/IDoctorRepository.h"

// Реализация репозитория для работы с врачами
class DoctorRepository : public IDoctorRepository
{
public:
    DoctorRepository() = default;
    ~DoctorRepository() override = default;
    
    QList<Doctor> findAll() override;
    Doctor findById(int id) override;
    bool save(const Doctor& doctor) override;
    bool create(const Doctor& doctor) override;
    bool update(const Doctor& doctor) override;
    bool remove(int id) override;
};

#endif // DOCTORREPOSITORY_H

