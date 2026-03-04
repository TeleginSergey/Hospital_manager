#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <QString>
#include <QDateTime>

class Appointment
{
public:
    Appointment();
    Appointment(int id, int patientId, int doctorId, 
               const QDateTime& dateTime, const QString& reason);
    
    int getId() const { return m_id; }
    int getPatientId() const { return m_patientId; }
    int getDoctorId() const { return m_doctorId; }
    QDateTime getDateTime() const { return m_dateTime; }
    QString getReason() const { return m_reason; }
    
    void setId(int id) { m_id = id; }
    void setPatientId(int patientId) { m_patientId = patientId; }
    void setDoctorId(int doctorId) { m_doctorId = doctorId; }
    void setDateTime(const QDateTime& dateTime) { m_dateTime = dateTime; }
    void setReason(const QString& reason) { m_reason = reason; }

private:
    int m_id;
    int m_patientId;
    int m_doctorId;
    QDateTime m_dateTime;
    QString m_reason;
};

#endif // APPOINTMENT_H


