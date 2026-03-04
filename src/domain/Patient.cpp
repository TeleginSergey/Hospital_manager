#include "domain/Patient.h"
#include <QDate>

Patient::Patient()
    : m_id(0)
{
}

Patient::Patient(int id, const QString& name, const QDate& birthDate,
                const QString& phone, const QString& address)
    : m_id(id), m_name(name), m_birthDate(birthDate),
      m_phone(phone), m_address(address)
{
}

int Patient::getAge() const
{
    QDate today = QDate::currentDate();
    int age = today.year() - m_birthDate.year();
    if (today.month() < m_birthDate.month() ||
        (today.month() == m_birthDate.month() && today.day() < m_birthDate.day())) {
        age--;
    }
    return age;
}


