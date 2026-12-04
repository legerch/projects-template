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
/* Main method               */
/*****************************/

int main(int argc, char *argv[])
{
    /* Set basic application properties */
    QCoreApplication::setOrganizationName(APPNAME_INFO_COMPANY);
    QCoreApplication::setApplicationName(APPNAME_INFO_NAME);
    QCoreApplication::setApplicationVersion(APPNAME_VERSION_STR);

    /* Initialize logs */
    const QString logFile = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/" + APP_LOG_FILE;
    QLogger::QLoggerFactory::instance().initLoggerRotating(QFileInfo(logFile), APP_LOG_NB_FILES, APP_LOG_SIZE, APP_LOG_ENABLE_CONSOLE);
    qInfo("Application %s is started [version: %s]", APPNAME_INFO_NAME, APPNAME_VERSION_STR);

    /* Choose between QML or widget app */
#if APPNAME_USE_QML
    QGuiApplication app(argc, argv);
#else
    QApplication app(argc, argv);
#endif

    /* Load translations (according to system language, source strings are used if language isn't supported) */
    // Qt translations: standard dialogs and widgets of all used Qt modules ("Cancel", "Yes", etc...)
    QTranslator translatorQt;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const QString pathTranslationsQt = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
#else
    const QString pathTranslationsQt = QLibraryInfo::location(QLibraryInfo::TranslationsPath);
#endif
    if(translatorQt.load(QLocale(), "qt", "_", pathTranslationsQt)){
        app.installTranslator(&translatorQt);
    }

    // Application translations
    QTranslator translatorApp;
    if(translatorApp.load(QLocale(), APP_TRANSLATIONS_NAME, "_", APP_TRANSLATIONS_PATH)){
        app.installTranslator(&translatorApp);
    }

    /* Set advanced application properties */
    app.setWindowIcon(QIcon(":/logo/main"));

    /* Manage theme */
    // Set ressources theme path
    QStringList themePathsList = QIcon::themeSearchPaths();
    themePathsList << ":/assets/icons";
    QIcon::setThemeSearchPaths(themePathsList);
    QIcon::setFallbackThemeName(QIcon::themeName());

    // Force theme to light (since dark is not supported on our app)
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    app.styleHints()->setColorScheme(Qt::ColorScheme::Light);
#endif
    QIcon::setThemeName("light");

    /* Load application */
#if APPNAME_USE_QML
    /* Load engine */
    QQmlApplicationEngine engine;
    /* Exit application if main QML file can't be loaded (process would keep running without any window otherwise) */
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app, [](){
        QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
#else
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated, &app, [](QObject *obj, const QUrl &){
        if(!obj){
            QCoreApplication::exit(-1);
        }}, Qt::QueuedConnection);
#endif

    /* Set context properties */
    std::unique_ptr<ExampleManager> exManager = std::make_unique<ExampleManager>();
    engine.rootContext()->setContextProperty("exManager", exManager.get());

    /* Load QML modules */
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    engine.loadFromModule(QML_MODULE_URI, "Main");
#else
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main")));
#endif

#else
    MainWindow window;
    window.show();
#endif

    /* Start the application */
    return app.exec();
}
