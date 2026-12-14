#pragma once

#include <QString>
#include <cstdint>

class StudentInfo
{
public:
    StudentInfo(int64_t id, QString const& name)
        : m_id(id)
        , m_name(name)
    {
    }

    int64_t id() const {
        return m_id;
    }

    QString const& name() const {
        return m_name;
    }

private:
    int64_t m_id;
    QString m_name;
};
