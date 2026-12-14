#include <Logger.h>

#include <QDebug.h>
#include <QString.h>

void RailroadControlLogger::writeMessage(LogLevel level, const std::string& formattedMessage) const
{
    const QString message = QString::fromStdString(formattedMessage);
    if (pHandler)
    {
        pHandler(level, message);
    }
    else // Fallback to qDebug
    {
        switch (level)
        {
        case(LogLevel::Fatal): qFatal(qUtf8Printable(message)); break;
        case(LogLevel::Critical): qCritical(qUtf8Printable(message)); break;
        case(LogLevel::Warning): qWarning(qUtf8Printable(message)); break;
        case(LogLevel::Info): qInfo(qUtf8Printable(message)); break;
        case(LogLevel::Debug): qDebug(qUtf8Printable(message)); break;
        default:
            QString unimplementedWarningString =
                QString("Unimplemented (file %1, line %2) Log Level %3 for next message:")
                    .arg(__FILE__).arg(__LINE__).arg((int)level);
            qWarning(qUtf8Printable(unimplementedWarningString));
            qWarning(qUtf8Printable(message));
        }
    }
}

std::string RailroadControlLogger::convertArg(const QString& arg) const
{
    return arg.toStdString();
}

std::string RailroadControlLogger::convertArg(const QByteArray& arg) const
{
    return arg.toStdString();
}

int RailroadControlLogger::convertArg(uint8_t arg) const
{
    return static_cast<int>(arg);
}

void SMC_LOG_HANDLER_REGISTRATION(CustomLoggerHandler handler)
{
    RailroadControlLogger::getInstance().setHandler(handler);
}

void RailroadControlLogger::setHandler(CustomLoggerHandler handler)
{
    pHandler = handler;
}

RailroadControlLogger& RailroadControlLogger::getInstance()
{
    static RailroadControlLogger instance;
    return instance;
}
