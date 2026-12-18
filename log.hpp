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
        UNKNOWN,
    };
    constexpr std::string_view stats_to_string(STATUS level) noexcept;
    struct RGB{
        const uint8_t r;
        const uint8_t g;
        const uint8_t b;

        RGB(uint8_t red, uint8_t green, uint8_t blue) : r(red), g(green), b(blue){
            red = static_cast<int>(red);
        }
    };
    class Log_handler{
        private:
            STATUS global_status = STATUS::DEBUG;
            void info_format(const std::string_view& message);
            void debug_format(const std::string_view& message, const std::source_location& loc);
            void warn_format(const std::string_view& message, const std::string_view func_name);
            void error_format(const std::string_view& message, const std::source_location& loc);
            void unknown_fomat(const std::source_location& loc);
            std::string change_color(const std::string_view& text, RGB color);
        public:
            //TODO: add a non-verbose output for log check in comptime
            bool verbose;
            std::string get_line(const std::string_view& file_name, const uint_least32_t num_line);
            void println(const std::string_view& message, STATUS stat,
                    const std::source_location& loc = std::source_location::current());
            void println(const std::string_view& message,
                const std::source_location& loc = std::source_location::current());
            void set_status(STATUS);
    };
}

#endif//LOG_HPP
