#include "libname/libnametypes.h"

#include <unordered_map>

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
std::string errorToString(Error idErr)
{
    static const std::unordered_map<Error, std::string> MAP_STR_ERR =
    {
        {Error::ERR_NO_ERROR, "no error"}
    };

    const auto it = MAP_STR_ERR.find(idErr);
    return (it != MAP_STR_ERR.end()) ? it->second : "unknown error";
}

/*!
 * \brief Use to retrieve library version.
 * \details
 * Unlike \c LIBRARYNAME_VERSION macros (set when application is compiled),
 * this method returns version of the library really loaded at runtime.
 *
 * \return
 * Returns semantic version of the library (format: "major.minor.patch").
 */
std::string getLibraryVersion()
{
    return LIBRARYNAME_VERSION_STR;
}

/*****************************/
/* End namespace             */
/*****************************/

} // namespace myns
