#ifndef PATIENT_H
#define PATIENT_H

#include <QString>
#include <QDate>

class Patient
{
public:
    Patient();
    Patient(int id, const QString& name, const QDate& birthDate,
           const QString& phone, const QString& address);
    
    int getId() const { return m_id; }
    QString getName() const { return m_name; }
    QDate getBirthDate() const { return m_birthDate; }
    QString getPhone() const { return m_phone; }
    QString getAddress() const { return m_address; }
    
    void setId(int id) { m_id = id; }
    void setName(const QString& name) { m_name = name; }
    void setBirthDate(const QDate& date) { m_birthDate = date; }
    void setPhone(const QString& phone) { m_phone = phone; }
    void setAddress(const QString& address) { m_address = address; }
    
    int getAge() const;

private:
    int m_id;
    QString m_name;
    QDate m_birthDate;
    QString m_phone;
    QString m_address;
};

#endif // PATIENT_H


