#ifndef LOG_HPP
#define LOG_HPP
#include <string_view>
#include <source_location>
#include <inttypes.h>

namespace fy {
    enum class STATUS{
        DEBUG,
        INFO,
        WARN,
        ERROR,
    };
    constexpr std::string_view stats_to_string(STATUS level) noexcept;
    void info_format(const std::string_view& message);
    void debug_format(const std::string_view& message, const std::source_location& loc);
    void warn_format(const std::string_view& message, const std::string_view func_name);
    void error_format(const std::string_view& message, const std::source_location& loc);
    std::string get_line(const std::string_view& file_name, const uint_least32_t num_line);
    class Log_handler{
        private:
        public:
        void println(const std::string_view& message, STATUS stat,
                const std::source_location& loc = std::source_location::current());
    };
}

#endif//LOG_HPP
