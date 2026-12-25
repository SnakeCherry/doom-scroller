#pragma once
#include <string>

namespace utils {
    bool fileExists(const std::string& filename);
    namespace {
        /** ANONYMOUS NAMESPACE KEEPS THIS PRIVATE **/
        static inline void ltrim(std::string &s);
        static inline void rtrim(std::string &s);
    }
    void trim(std::string &s);

}
