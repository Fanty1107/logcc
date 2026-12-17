#include "log.hpp"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <cctype>
namespace fy {
    constexpr std::string_view stats_to_string(STATUS level) noexcept {
        switch (level) {
            case STATUS::DEBUG: return "DEBUG";
            case STATUS::INFO:  return "INFO";
            case STATUS::WARN:  return "WARN";
            case STATUS::ERROR: return "ERROR";
        }
        return "UNKNOWN";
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
    std::string get_line(const std::string_view &file_name, const uint_least32_t num_line){
        std::ifstream file{std::filesystem::path(file_name)};
        if (!file.is_open()) {
            std::cerr << "[LOG ERROR]: could not read file: " << file_name << '\n';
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
    void info_format(const std::string_view& message){
        std::cout << "[INFO]: " << message << '\n';
    }
    void warn_format(const std::string_view &message, const std::string_view func_name){
        std::cerr << "[WARN]: Func = " << func_name << " => " << message << '\n';
    }
    void error_format(const std::string_view &message, const std::source_location &loc){
        std::cerr << "[ERROR]: Func = " << loc.function_name() << " |"<<
            loc.line() << ":" << loc.column() <<"| => "<< message <<
            "\t(File " << loc.file_name() << ") \n\n";
        std::string line = get_line(loc.file_name(), loc.line());
        if (line.empty()) {
            return;
        }
        trim(line);
        std::cerr <<'\t'<<"Line : "<< loc.line() << " => "<< line << "\n\n";
    }
    void debug_format(const std::string_view &message, const std::source_location &loc){
        std::cerr << "[DEBUG]: Func = " << loc.function_name() << " |"<<
            loc.line() << ":" << loc.column() <<"| => "<< message <<
            "\t(File " << loc.file_name() << ") \n";
    }
    //INFO: [message]
    //WARN: funtion_name [message]
    //ERROR: file_name line:collum func_name => [message]\n actual line| i can get the line of the file for printing
    //DEBUG: file_name line:collum func_name => [message]
    void Log_handler::println(const std::string_view& message,STATUS stat ,const std::source_location& loc){
        switch (stat) {
            case STATUS::INFO: info_format(message);
               break;
            case STATUS::WARN: warn_format(message, loc.function_name());
               break;
            case STATUS::ERROR: error_format(message, loc);
               break;
            case STATUS::DEBUG: debug_format(message, loc);
               break;
        }
    }
}
