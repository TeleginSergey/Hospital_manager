#ifndef PATIENTREPOSITORY_H
#define PATIENTREPOSITORY_H

#include "repositories/IPatientRepository.h"

// Реализация репозитория для работы с пациентами
class PatientRepository : public IPatientRepository
{
public:
    PatientRepository() = default;
    ~PatientRepository() override = default;
    
    QList<Patient> findAll() override;
    Patient findById(int id) override;
    bool save(const Patient& patient) override;
    bool create(const Patient& patient) override;
    bool update(const Patient& patient) override;
    bool remove(int id) override;
};

#endif // PATIENTREPOSITORY_H

