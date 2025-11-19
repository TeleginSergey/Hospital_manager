#ifndef VISITHISTORY_H
#define VISITHISTORY_H

#include <QString>
#include <QDateTime>

class VisitHistory
{
public:
    VisitHistory();
    VisitHistory(int id, int appointmentId, const QDateTime& visitDate,
                const QString& diagnosis, const QString& treatment,
                const QString& notes);
    
    int getId() const { return m_id; }
    int getAppointmentId() const { return m_appointmentId; }
    QDateTime getVisitDate() const { return m_visitDate; }
    QString getDiagnosis() const { return m_diagnosis; }
    QString getTreatment() const { return m_treatment; }
    QString getNotes() const { return m_notes; }
    
    void setId(int id) { m_id = id; }
    void setAppointmentId(int appointmentId) { m_appointmentId = appointmentId; }
    void setVisitDate(const QDateTime& date) { m_visitDate = date; }
    void setDiagnosis(const QString& diagnosis) { m_diagnosis = diagnosis; }
    void setTreatment(const QString& treatment) { m_treatment = treatment; }
    void setNotes(const QString& notes) { m_notes = notes; }

private:
    int m_id;
    int m_appointmentId;
    QDateTime m_visitDate;
    QString m_diagnosis;
    QString m_treatment;
    QString m_notes;
};

#endif // VISITHISTORY_H


