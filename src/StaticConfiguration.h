#pragma once

#include "Feature.h"
#include "StudentInfo.h"
#include "InstructorInfo.h"
#include "CommunicationEndpoint.h"

#include <QCoreApplication>
#include <QDir>
#include <QRect>
#include <QString>
#include <boost/optional.hpp>
#include <boost/property_tree/ptree.hpp>
#include <string>
#include <vector>
#include <unordered_map>
#include "neokon-shared/DistanceUnit.h"
#include "neokon-shared/WorldGroup.h"
/**
 * Stores read-only settings.
 */
class StaticConfiguration
{
    Q_DECLARE_TR_FUNCTIONS(StaticConfiguration)

public:
    struct World
    {
        enum class UnitsSystem
        {
            Metric,
            Imperial
        };

        /**
         * The folder name under "WorldRelease".
         *
         * @see Scenario::worldName()
         */
        QString worldName;

        /**
         * The name to be displayed in the GUI.
         */
        QString friendlyName;


        UnitsSystem unitSystem = UnitsSystem::Metric;

        DistanceUnit lengthUnit() const;

        /**
         * World's family(group).
         */
        WorldGroup group = WorldGroup::Default;

        /**
         * Power control buttons visibility.
         */
        bool launcherPowerControlVisibility = false;
    };

    struct WindowConfiguration
    {
        /**
         * Window boundaries.
         */
        QRect boundingRect;

        /**
         * Start state: Qt::WindowMaximized or Qt::WindowFullScreen.
         */
        Qt::WindowStates state = Qt::WindowNoState;

        /**
         * Qt Windows flags. Only Qt::WindowStaysOnTopHint is supported at this moment.
         */
        boost::optional<Qt::WindowType> windowType{};
    };

    /**
     * Various settings related to graphics scene.
     */
    struct GraphicsParams
    {
        /**
         * Corresponds to path Config.GUI.Graphics.MaxMetersPerPixel.
         */
        boost::optional<double> maxMetersPerPixel;

        /**
         * Corresponds to path Config.GUI.Graphics.ZoomPerTick.
         */
        boost::optional<double> zoomPerTick;
    };

    struct GsmrConfig
    {
        QStringList signallers;
        QStringList otherDrivers;
        QString eco;
        QString toc;
    };

    /**
     * External utility to be launch on our startup.
     */
    struct ExternalAuxiliary
    {
        enum class ExecMode
        {
            OnTabCreate,
            OnTabToggle,
            OnTabClose
        };

        QString cmd;
        QDir workingDir;
        QStringList requiredTitleStartsWith;
        QStringList arguments;

        ExecMode mode = ExecMode::OnTabCreate;
    };

    StaticConfiguration() = default;

    /**
     * @throw std::exception If anything goes wrong.
     */
    explicit StaticConfiguration(boost::property_tree::ptree const& tree);

    QString const& name() const { return m_name; }

    std::string const& instructorServerBindPoint() const { return m_instructorServerBindPoint; }

    std::string const& launcherBroadcastAddr() const { return m_launcherBroadcastAddr; }

    std::string const& launcherConnectPoint() const { return m_launcherConnectPoint; }

    std::string const& radioCommBindPoint() const { return m_radioCommBindPoint; }

    std::vector<std::string> const& remoteMacAddresses() const { return m_remoteMacAddresses; }

    QString const& videoStreamURL() const { return m_videoStreamURL; }

    std::vector<World> const& worlds() const { return m_worlds; }

    World const* findWorld(QString const& worldName) const;

    QDir const& worldsDir() const { return m_worldsDir; }

    QDir worldDir(QString const& worldName) const;

    QDir layersDir(QString const& worldName) const;

    QDir propertiesDir(QString const& worldName) const;

    /**
     * The global (that is, not world-specific) directory with Unigine *.prop files.
     */
    QDir globalPropsDir() const;

    QDir databaseManagerDir() const;

    QDir terrainEditorDir() const;

    QString const& databaseManagerExecutable() const { return m_databaseManagerExecutable; }

    boost::optional<QString> const& scheduleEditorExecutable() const {
        return m_scheduleEditorExecutable;
    }

    boost::optional<QString> const& blackBoxVisualizerExecutable() const {
        return m_blackBoxVisualizerExecutable;
    }

    boost::optional<QString> const& profileEditorExecutable() const {
        return m_profileEditorExecutable;
    }

    boost::optional<QString> const& trainSimExecutable() const {
        return m_trainSimExecutable;
    }

    QString trainRepositoryFileName() const;

    QString vehicleRepositoryFileName() const;

    QString const& skinName() const { return m_skinName; }

    QString const& displayLanguage() const { return m_displayLanguage; }

    /**
     * Returns the window configuration by specified name of window. 
     * Parameters described in Config.GUI.Layouts section.
     */
    boost::optional<WindowConfiguration> windowConfiguration(std::string const& windowName) const;

    /**
     * Autologin info in Config.Autologin(Instructor/Student)
     */
    boost::optional<InstructorInfo> autologinInstructorInfo() const;
    boost::optional<StudentInfo>    autologinStudentInfo() const;

    /**
     * If password specified all users must enter password to access a traction table
     * for a main train.
     * Password stored in md5 hash way in SMC.xml.
     * See TractionTable property aspect in Vehicles.xml.
     */
    QByteArray tractionTableEditPassword() const;

    bool                            skipScenarioEdit()    const { return m_skipScenarioEdit; }

    /**
     * Tests if the specified @p feature is enabled.
     */
    bool hasFeature(Feature feature) const;

    GraphicsParams const& graphicsParam() const { return m_graphicsParams; }

    std::vector<CommunicationEndpoint> const& communications() const { return m_communications; }

    boost::optional<GsmrConfig> const& gsmrConfig() const { return m_gsmrConfig; }

    /**
     * List of external utilities to be launched on our startup.
     */
    std::vector<ExternalAuxiliary> const& externalAuxiliaries() const {
        return m_externalAuxiliaries;
    }

    int profileRestoreTimeoutMs() const;

private:
    std::vector<World> loadWorlds(boost::property_tree::ptree const& worldsNode) const;

    static World loadWorld(boost::property_tree::ptree const& worldNode);

    static QString getPathFromUmountFile(QString const& uMountPath);

    QString const m_name;
    std::string m_instructorServerBindPoint;
    std::string m_launcherBroadcastAddr;
    std::string m_launcherConnectPoint;
    std::string m_radioCommBindPoint;
    std::vector<std::string> m_remoteMacAddresses;

    QString m_videoStreamURL;

    QDir m_worldsDir;

    QString m_databaseManagerExecutable;
    boost::optional<QString> m_scheduleEditorExecutable;
    boost::optional<QString> m_blackBoxVisualizerExecutable;
    boost::optional<QString> m_profileEditorExecutable;
    boost::optional<QString> m_trainSimExecutable;
    boost::optional<QString> m_vehicleRepositoryFilePath;
    boost::optional<QString> m_trainRepositoryFilePath;

    boost::optional<QString> m_autologinInstructor;
    boost::optional<QString> m_autologinStudent;
    QByteArray               m_tractionTableEditPassword;
    bool                     m_skipScenarioEdit = false;

    std::vector<World> m_worlds;

    std::unordered_map<std::string, WindowConfiguration> m_wndConfigs;

    Feature m_features = Feature::Default;
    GraphicsParams m_graphicsParams;

    std::vector<CommunicationEndpoint> m_communications;
    boost::optional<GsmrConfig> m_gsmrConfig;
    std::vector<ExternalAuxiliary> m_externalAuxiliaries;

    QString m_skinName = QString("default");
    QString m_displayLanguage = QString("ru");

    int m_profileRestoreTimeoutMs = 2000;
};

/**
 * Reads static configuration from an XML file (SMC.xml).
 *
 * @throw std::exception If anything goes wrong.
 */
std::vector<std::shared_ptr<StaticConfiguration const>>
    loadStaticConfiguration(QString const& xmlFilePath, QString const& userSpecXmlFilePath);
