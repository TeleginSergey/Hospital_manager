#ifndef DOCTOR_H
#define DOCTOR_H

#include <QString>

class Doctor
{
public:
    Doctor();
    Doctor(int id, const QString& name, const QString& specialization);
    
    int getId() const { return m_id; }
    QString getName() const { return m_name; }
    QString getSpecialization() const { return m_specialization; }
    
    void setId(int id) { m_id = id; }
    void setName(const QString& name) { m_name = name; }
    void setSpecialization(const QString& specialization) { m_specialization = specialization; }

private:
    int m_id;
    QString m_name;
    QString m_specialization;
};

#endif // DOCTOR_H


