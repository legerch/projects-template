#include "libname/libnametypes.h"

#include <QHash>

/*****************************/
/* Namespace documentations  */
/*****************************/

/*!
 * \namespace myns
 * \brief Namespace used for \b LibraryName library
 *
 * \sa getLibraryVersion()
 */

/*****************************/
/* Start namespace           */
/*****************************/

namespace myns
{

/*****************************/
/* Functions implementation  */
/*****************************/

/*!
 * \brief Use to convert library errors to string.
 *
 * \param[in] idErr
 * Error ID to convert. \n
 * If unknown, string "unknown error" will be returned.
 *
 * \return
 * Returns string equivalent.
 */
QString errorToString(Error idErr)
{
    static const QHash<Error, QString> MAP_STR_ERR =
    {
        {Error::ERR_NO_ERROR, "no error"}
    };

    return MAP_STR_ERR.value(idErr, "unknown error");
}

/*!
 * \brief Use to retrieve library version.
 * \details
 * Unlike \c LIBRARYNAME_VERSION macros (set when application is compiled),
 * this method returns version of the library really loaded at runtime.
 *
 * \return
 * Returns semantic version of the library.
 */
QVersionNumber getLibraryVersion()
{
    return QVersionNumber(LIBRARYNAME_VERSION_MAJOR, LIBRARYNAME_VERSION_MINOR, LIBRARYNAME_VERSION_PATCH);
}

/*****************************/
/* End namespace             */
/*****************************/

} // namespace myns
