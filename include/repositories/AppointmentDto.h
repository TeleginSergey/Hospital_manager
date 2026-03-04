#ifndef APPOINTMENTDTO_H
#define APPOINTMENTDTO_H

#include "domain/Appointment.h"
#include <QString>

// DTO для отображения записи на приём с именами пациента и врача
struct AppointmentDto
{
    int id;
    int patientId;
    int doctorId;
    QString patientName;
    QString doctorName;
    QString specialization;
    QDateTime dateTime;
    QString reason;
    
    AppointmentDto() : id(0), patientId(0), doctorId(0) {}
    
    AppointmentDto(const Appointment& appointment, const QString& patientName,
                   const QString& doctorName, const QString& specialization)
        : id(appointment.getId())
        , patientId(appointment.getPatientId())
        , doctorId(appointment.getDoctorId())
        , patientName(patientName)
        , doctorName(doctorName)
        , specialization(specialization)
        , dateTime(appointment.getDateTime())
        , reason(appointment.getReason())
    {}
};

#endif // APPOINTMENTDTO_H

