#include "WapConfiguration.h"
#include "WapController.h"
#include "FileNames.h"
#include "LogMessageHandler.h"

#include <QApplication>
#include <QDir>
#include <QFontDatabase>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    Q_INIT_RESOURCE(wap);

    QApplication app(argc, argv);
    app.setOrganizationName("S.M.A.R.T");
    app.setApplicationDisplayName("Wap Controller");
    app.setApplicationVersion("0.1");
    QDir const appDir(QCoreApplication::applicationDirPath());

    std::optional<LogMessageHandler> handler;
    try
    {
        handler.emplace(appDir.absoluteFilePath(FileNames::wapControllerLogFileName()));
    }
    catch (std::exception const& e)
    {
        QMessageBox::critical(nullptr, qApp->applicationDisplayName(), QStringLiteral(
            "Failed to install the logging service: %1.").arg(QString::fromLocal8Bit(e.what())));

        return EXIT_FAILURE;
    }

    std::shared_ptr<WapConfiguration const> staticConfig;
    QString const configPath = appDir.filePath(FileNames::wapSettings());
    qDebug() << "Loading settings from " << configPath;

    try
    {
        staticConfig = loadWapConfiguration(configPath);
    }
    catch (std::exception const& e)
    {
        QMessageBox::critical(nullptr, app.applicationDisplayName(),
            QStringLiteral("Failed to load config from %1 : %2")
            .arg(configPath, QString::fromLocal8Bit(e.what())));

        return EXIT_FAILURE;
    }

    static auto const fontName = QStringLiteral(":/fonts/Oswald-VariableFont_wght.ttf");
    int const dottedFontId = QFontDatabase::addApplicationFont(fontName);

    if (dottedFontId == -1)
    {
        qWarning() << "Failed to load custom font " << fontName;
    }
    else
    {
        qDebug() << "Added custom font:" << QFontDatabase::applicationFontFamilies(dottedFontId);
    }

    WapController controller{ staticConfig };

    auto flags = controller.windowFlags() | Qt::FramelessWindowHint;

    if (staticConfig->controllerSettings().topMost)
    {
        flags |= Qt::WindowStaysOnTopHint;
    }

    controller.setWindowFlags(flags);
    controller.move(staticConfig->controllerSettings().position);

    controller.show();

    return app.exec();
}
