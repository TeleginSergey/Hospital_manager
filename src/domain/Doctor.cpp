#include "domain/Doctor.h"

Doctor::Doctor()
    : m_id(0)
{
}

Doctor::Doctor(int id, const QString& name, const QString& specialization)
    : m_id(id), m_name(name), m_specialization(specialization)
{
}



