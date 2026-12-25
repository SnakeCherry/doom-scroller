#include "Backend/Utils/Utils.h"
#include "Backend/Logger/logger.hpp"
#include <sstream>

extern Logger logger;

namespace utils {
/** ALL UTILITY METHODS are in this namespace
    REFERENCED BY utils::method_name **/

    /** FILE EXISTENCE CHECK **/
    bool fileExists(const std::string& filename) {
        std::string logMessage = "Checking if " + filename + " exists";
        logger.log(INFO, logMessage);
        std::ifstream file(filename);
        return file.good();
    }
    /** ANONYMOUS NAMESPACE KEEPS THIS PRIVATE **/
    namespace {
        static inline void ltrim(std::string &s) {
            s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {    
                        return !std::isspace(ch);                                         /** USERNAME FORMATTING **/
                    }));                                                                  // Trim from start (in place)
        }

        // Trim from end (in place)
        static inline void rtrim(std::string &s) {
            s.erase(std::find_if(s.rbegin(), s.rend(),
                                 [](unsigned char ch) { return !std::isspace(ch); })
                        .base(),
                    s.end());
            }
    }

        // Trim from both ends (in place)
    void trim(std::string &s) {
        ltrim(s);
        rtrim(s);
    }
} // namespace utils
