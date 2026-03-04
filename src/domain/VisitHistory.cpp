#include "domain/VisitHistory.h"

VisitHistory::VisitHistory()
    : m_id(0), m_appointmentId(0)
{
}

VisitHistory::VisitHistory(int id, int appointmentId, const QDateTime& visitDate,
                          const QString& diagnosis, const QString& treatment,
                          const QString& notes)
    : m_id(id), m_appointmentId(appointmentId), m_visitDate(visitDate),
      m_diagnosis(diagnosis), m_treatment(treatment), m_notes(notes)
{
}



