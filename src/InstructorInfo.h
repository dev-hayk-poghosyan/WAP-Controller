#pragma once

#include <QString>
#include <cstdint>

class InstructorInfo
{
public:
    InstructorInfo(int64_t id, QString const& name, bool isAdmin)
        : m_id(id)
        , m_name(name)
        , m_isAdmin(isAdmin)
    {
    }

    int64_t id() const
    {
        return m_id;
    }

    QString const& name() const
    {
        return m_name;
    }

    bool isAdmin() const
    {
        return m_isAdmin;
    }

private:
    int64_t m_id;
    QString m_name;
    bool m_isAdmin;
};
