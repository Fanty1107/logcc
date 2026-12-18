#include "log.hpp"
#include <format>
#include <print>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <cctype>

#define INT_CAST(value) static_cast<int>(value)

namespace fy {
    const RGB red(255,0,0);
    const RGB yellow(255,255,0);
    const RGB cyan(50,128,128);
    const RGB green(0,255,0);

    void Log_handler::set_status(STATUS st){
        global_status = st;
    }
    constexpr STATUS stats_from_string(std::string level) noexcept {
        transform(level.begin(), level.end(), level.begin(), ::toupper);
        if (level.compare("DEBUG") == 0) {
            return STATUS::DEBUG;
        }else if (level.compare("INFO") == 0) {
            return STATUS::INFO;
        }else if (level.compare("WARN") == 0){
            return STATUS::WARN;
        }else if (level.compare("ERROR") == 0){
            return STATUS::ERROR;
        }else{
            return STATUS::UNKNOWN;
        }
    }
    // Trim from the start (in place)
    inline void ltrim(std::string &s) {
        s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
            return !std::isspace(ch);
        }));
    }
    // Trim from the end (in place)
    inline void rtrim(std::string &s) {
        s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
            return !std::isspace(ch);
        }).base(), s.end());
    }
    inline void trim(std::string &s) {
        rtrim(s);
        ltrim(s);
    }
    std::string Log_handler::change_color(const std::string_view &text, RGB color){
        return std::format("\033[38;2;{};{};{}m{}\033[0m",
            INT_CAST(color.r), INT_CAST(color.g), INT_CAST(color.b), text);
    }
    std::string Log_handler::get_line(const std::string_view &file_name, const uint_least32_t num_line){
        std::ifstream file{std::filesystem::path(file_name)};
        if (!file.is_open()) {
            //std::cerr << "[LOG ERROR]: could not read file: " << file_name << '\n';
            return std::string{};
        }
        uint_least32_t cur_line = 0;
        std::string line;
        bool found = false;
        while (std::getline(file, line)) {
            if (cur_line == num_line) {
                return line;
            }
            ++cur_line;
        }
        std::cerr << "ERROR: could not find the line: " << num_line << " in " << file_name <<"\n\n";
        return std::string{};
    }
    void Log_handler::info_format(const std::string_view& message){
        std::string info = change_color("[INFO]:", cyan);
        std::println(stdout, "{} {}",
            change_color("[INFO]:", cyan), message);
    }
    void Log_handler::warn_format(const std::string_view &message, const std::string_view func_name){
        std::println(stderr, "{} Func = {} => {}",
            change_color("[WARN]:", yellow), func_name, message);
    }
    void Log_handler::error_format(const std::string_view &message, const std::source_location &loc){
        std::string err = change_color("[ERROR]:", red);

        std::println(stderr, "{} Func = {} |{}:{}| => {}\t(File {})",
            err, loc.function_name(), loc.line(), loc.column(), message, loc.file_name());

        std::string line = get_line(loc.file_name(), loc.line() - 1);
        if (line.empty()) {
            return;
        }
        trim(line);
        std::string text = std::format("\n\tLine : {} => {} \n", loc.line(), line);
        std::println(stderr, "{}", change_color(text, red));
    }
    void Log_handler::debug_format(const std::string_view &message, const std::source_location &loc){
       // print_rgb("[DEBUG]: ", green);
        std::println(stderr, "{} Func = {} |{}:{}| => {}\t(File {})",
            change_color("[DEBUG]:", green),
            loc.function_name(), loc.line(), loc.column(), message, loc.file_name());
    }
    void Log_handler::unknown_fomat(const std::source_location& loc){
        std::string line = get_line(loc.file_name(), loc.line() - 1);
        if (line.empty()) {
            std::println(stderr, "[UNKNOWN]: Func = {} |{}:{}|\t(File {})",
                loc.function_name(), loc.line(), loc.column(), loc.file_name());
            return;
        }
        trim(line);
        std::println("[UNKNOWN]: check this line: {} in {} => {}", loc.line(), loc.file_name(), line);
    }
    //INFO: [message]
    //WARN: funtion_name [message]
    //ERROR: file_name line:collum func_name => [message]\n actual line| i can get the line of the file for printing
    //DEBUG: file_name line:collum func_name => [message]
    void Log_handler::println(const std::string_view &message, const std::source_location &loc){
        switch (global_status) {
            case STATUS::INFO: info_format(message);
                    break;
            case STATUS::WARN: {
                    std::string text = change_color(message, yellow);
                    warn_format(text, loc.function_name());
                    break;
                }
            case STATUS::ERROR:{
                    std::string text = change_color(message, red);
                    error_format(text, loc);
                    break;
                }
            case STATUS::DEBUG: {
                    std::string text = change_color(message, green);
                    debug_format(text, loc);
                    break;
                }
            case STATUS::UNKNOWN: unknown_fomat(loc);
                break;
        }
    }
    void Log_handler::println(const std::string_view& message,STATUS stat ,const std::source_location& loc){
        switch (stat) {
            case STATUS::INFO: info_format(message);
                    break;
            case STATUS::WARN: {
                    std::string text = change_color(message, yellow);
                    warn_format(text, loc.function_name());
                    break;
                }
            case STATUS::ERROR:{
                    std::string text = change_color(message, red);
                    error_format(text, loc);
                    break;
                }
            case STATUS::DEBUG: {
                    std::string text = change_color(message, green);
                    debug_format(text, loc);
                    break;
                }
            case STATUS::UNKNOWN: unknown_fomat(loc);
                break;
        }
    }
}
