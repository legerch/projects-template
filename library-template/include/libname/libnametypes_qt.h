#ifndef LIBRARYNAME_LIBNAMETYPES_H
#define LIBRARYNAME_LIBNAMETYPES_H

#include "libname/library_global.h"

#include <QHashFunctions>
#include <QObject>
#include <QVersionNumber>

/*****************************/
/* Namespace instructions    */
/*****************************/

namespace myns
{
    Q_NAMESPACE_EXPORT(LIBRARYNAME_EXPORT)

/*****************************/
/* Library types             */
/*****************************/

    /*!
     * \brief List of library errors (public enum example)
     *
     * \sa errorToString()
     */
    enum class Error
    {
        ERR_NO_ERROR = 0,   /**< No error, operation succeed */
        ERR_UNKNOWN         /**< Error not identified by the library */
    };
    Q_ENUM_NS(Error)

    LIBRARYNAME_EXPORT QString errorToString(Error idErr);

/*****************************/
/* Library methods           */
/*****************************/

    LIBRARYNAME_EXPORT QVersionNumber getLibraryVersion();

/*****************************/
/* Qt related methods        */
/*****************************/

/* Allow to use enums as "QHash" keys under Qt5 (Qt6 already manage it natively) */
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)

inline uint qHash(myns::Error key, uint seed = 0)
{
    return ::qHash(static_cast<std::underlying_type<myns::Error>::type>(key), seed);
}

#endif

/*****************************/
/* End namespaces            */
/*****************************/

} // namespace myns

#endif // LIBRARYNAME_LIBNAMETYPES_H
