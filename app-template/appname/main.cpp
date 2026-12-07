#if APPNAME_USE_QML
#   include <QQmlApplicationEngine>
#   include <QQmlContext>
#else
#   include "ui/widgets/mainwindow.h"
#endif

#include <QApplication>
#include <QIcon>
#include <QLibraryInfo>
#include <QLocale>
#include <QStyleHints>
#include <QStandardPaths>
#include <QTranslator>

#include "base/appname_global.h"
#include "qlogger/qloggerfactory.h"

/*****************************/
/* Macro definitions         */
/*****************************/
#define QML_MODULE_URI          APPNAME_INFO_ID

#define APP_LOG_FILE            "logs/log.txt"      // Relative to application writable data folder
#define APP_LOG_NB_FILES        3
#define APP_LOG_SIZE            (1024 * 1024 * 5)   // Equals 5 megabytes (Mb)
#define APP_LOG_ENABLE_CONSOLE  true

#define APP_TRANSLATIONS_NAME   "appname"           // Base name of ".qm" files ("appname_<language>.qm")
#define APP_TRANSLATIONS_PATH   ":/i18n"            // Embedded by CMake into application ressources

/*****************************/
/* Local methods             */
/*****************************/

/*!
 * \brief Initialize application logs
 * \details
 * Logs are written into application writable data folder (rotating files)
 * and displayed on console.
 */
static void configureLogs()
{
    const QString logFile = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/" + APP_LOG_FILE;
    QLogger::QLoggerFactory::instance().initLoggerRotating(QFileInfo(logFile), APP_LOG_NB_FILES, APP_LOG_SIZE, APP_LOG_ENABLE_CONSOLE);
}

/*!
 * \brief Load translation file matching system language and install it into application
 *
 * \param[in] app
 * Application instance, owner of created translator
 * \param[in] fileName
 * Base name of translation file (example: "qt" for "qt_fr.qm")
 * \param[in] dirPath
 * Directory containing translation files
 */
static void installTranslator(QCoreApplication &app, const QString &fileName, const QString &dirPath)
{
    QTranslator *translator = new QTranslator(&app);    // Owned by application: translations stay available as long as application is running
    if(translator->load(QLocale(), fileName, "_", dirPath)){
        app.installTranslator(translator);
    }else{
        delete translator;                              // Language not supported: source strings are used
    }
}

/*!
 * \brief Load translations according to system language
 * \details
 * Source strings are used if language isn't supported.
 *
 * \param[in] app
 * Application instance
 */
static void configureTranslations(QCoreApplication &app)
{
    /* Qt translations: standard dialogs and widgets of all used Qt modules ("Cancel", "Yes", etc...) */
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const QString pathTranslationsQt = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
#else
    const QString pathTranslationsQt = QLibraryInfo::location(QLibraryInfo::TranslationsPath);
#endif
    installTranslator(app, "qt", pathTranslationsQt);

    /* Application translations */
    installTranslator(app, APP_TRANSLATIONS_NAME, APP_TRANSLATIONS_PATH);
}

/*!
 * \brief Configure application theme (icons and color scheme)
 *
 * \param[in] app
 * Application instance
 */
static void configureTheme(QGuiApplication &app)
{
    /* Set ressources theme path */
    QStringList themePathsList = QIcon::themeSearchPaths();
    themePathsList << ":/assets/icons";
    QIcon::setThemeSearchPaths(themePathsList);
    QIcon::setFallbackThemeName(QIcon::themeName());

    /* Force theme to light (since dark is not supported on our app) */
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    app.styleHints()->setColorScheme(Qt::ColorScheme::Light);
#else
    Q_UNUSED(app);
#endif
    QIcon::setThemeName("light");
}

#if APPNAME_USE_QML
/*!
 * \brief Load main QML file into engine
 * \details
 * Application exits if main QML file can't be loaded (process would
 * keep running without any window otherwise).
 *
 * \param[in,out] engine
 * QML engine to use, context properties must be set before calling this method
 */
static void loadQmlMain(QQmlApplicationEngine &engine)
{
    /* Exit application if main QML file can't be loaded */
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &engine, [](){
        QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
#else
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated, &engine, [](QObject *obj, const QUrl &){
        if(!obj){
            QCoreApplication::exit(-1);
        }}, Qt::QueuedConnection);
#endif

    /* Load QML modules */
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    engine.loadFromModule(QML_MODULE_URI, "Main");
#else
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main")));
#endif
}
#endif

/*****************************/
/* Main method               */
/*****************************/

int main(int argc, char *argv[])
{
    /* Set basic application properties */
    QCoreApplication::setOrganizationName(APPNAME_INFO_COMPANY_ID);
    QCoreApplication::setApplicationName(APPNAME_INFO_ID);
    QCoreApplication::setApplicationVersion(APPNAME_VERSION_STR);

    /* Initialize logs */
    configureLogs();
    qInfo("Application %s is started [version: %s]", APPNAME_INFO_NAME, APPNAME_VERSION_STR);

    /* Choose between QML or widget app */
#if APPNAME_USE_QML
    QGuiApplication app(argc, argv);
#else
    QApplication app(argc, argv);
#endif

    /* Configure application */
    app.setApplicationDisplayName(APPNAME_INFO_NAME);
    app.setWindowIcon(QIcon(":/logo/main"));
    configureTranslations(app);
    configureTheme(app);

    /* Load application */
#if APPNAME_USE_QML
    // Objects exposed to QML must be declared before engine (destroyed after it)
    std::unique_ptr<ExampleManager> exManager = std::make_unique<ExampleManager>();

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("exManager", exManager.get());
    loadQmlMain(engine);
#else
    MainWindow window;
    window.show();
#endif

    /* Start the application */
    const int exitCode = app.exec();
    qInfo("Application %s is stopped [exit code: %d]", APPNAME_INFO_NAME, exitCode);

    return exitCode;
}
