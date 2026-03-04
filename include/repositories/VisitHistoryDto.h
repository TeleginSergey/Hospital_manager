#ifndef VISITHISTORYDTO_H
#define VISITHISTORYDTO_H

#include "domain/VisitHistory.h"
#include <QString>

// DTO для отображения истории посещений с именами пациента и врача
struct VisitHistoryDto
{
    int id;
    int appointmentId;
    QString patientName;
    QString doctorName;
    QDateTime visitDate;
    QString diagnosis;
    QString treatment;
    QString notes;
    
    VisitHistoryDto() : id(0), appointmentId(0) {}
    
    VisitHistoryDto(const VisitHistory& visit, const QString& patientName,
                   const QString& doctorName)
        : id(visit.getId())
        , appointmentId(visit.getAppointmentId())
        , patientName(patientName)
        , doctorName(doctorName)
        , visitDate(visit.getVisitDate())
        , diagnosis(visit.getDiagnosis())
        , treatment(visit.getTreatment())
        , notes(visit.getNotes())
    {}
};

#endif // VISITHISTORYDTO_H

