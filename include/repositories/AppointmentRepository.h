#ifndef APPOINTMENTREPOSITORY_H
#define APPOINTMENTREPOSITORY_H

#include "repositories/IAppointmentRepository.h"

// Реализация репозитория для работы с записями на приём
class AppointmentRepository : public IAppointmentRepository
{
public:
    AppointmentRepository() = default;
    ~AppointmentRepository() override = default;
    
    QList<Appointment> findAll() override;
    QList<AppointmentDto> findAllWithNames() override;
    Appointment findById(int id) override;
    QList<Appointment> findByPatientId(int patientId) override;
    QList<Appointment> findByDoctorId(int doctorId) override;
    bool save(const Appointment& appointment) override;
    bool create(const Appointment& appointment) override;
    bool update(const Appointment& appointment) override;
    bool remove(int id) override;
};

#endif // APPOINTMENTREPOSITORY_H

