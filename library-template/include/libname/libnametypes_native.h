#ifndef LIBRARYNAME_LIBNAMETYPES_H
#define LIBRARYNAME_LIBNAMETYPES_H

#include "libname/library_global.h"

#include <string>

/*****************************/
/* Namespace instructions    */
/*****************************/

namespace myns
{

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

    LIBRARYNAME_EXPORT std::string errorToString(Error idErr);

/*****************************/
/* Library methods           */
/*****************************/

    LIBRARYNAME_EXPORT std::string getLibraryVersion();

/*****************************/
/* End namespaces            */
/*****************************/

} // namespace myns

#endif // LIBRARYNAME_LIBNAMETYPES_H
