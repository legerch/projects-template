#include "apppaths.h"

#include <QDir>
#include <QStandardPaths>

/*!
 * \brief Get application writable data folder
 * \details
 * Base folder of all application files.
 *
 * \return
 * Returns absolute path of application data folder.
 */
QString AppPaths::dirAppData()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
}

/*!
 * \brief Get folder containing application log files
 *
 * \return
 * Returns absolute path of logs folder.
 */
QString AppPaths::dirLogs()
{
    return QDir(dirAppData()).filePath("logs");
}

/*!
 * \brief Get main log file of application
 *
 * \return
 * Returns absolute path of main log file.
 */
QString AppPaths::fileLog()
{
    return QDir(dirLogs()).filePath("log.txt");
}
