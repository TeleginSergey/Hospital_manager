#include "domain/Appointment.h"

Appointment::Appointment()
    : m_id(0), m_patientId(0), m_doctorId(0)
{
}

Appointment::Appointment(int id, int patientId, int doctorId,
                         const QDateTime& dateTime, const QString& reason)
    : m_id(id), m_patientId(patientId), m_doctorId(doctorId),
      m_dateTime(dateTime), m_reason(reason)
{
}



