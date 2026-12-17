#include "log.hpp"
#include <format>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <cctype>
namespace fy {
    const RGB red(255,0,0);
    const RGB yellow(255,255,0);
    const RGB cyan(50,128,128);
    const RGB green(0,255,0);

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
    void Log_handler::print_rgb(const std::string_view &text, const RGB& color){
        std::cerr << "\033[38;2;"
                      << static_cast<int>(color.r) << ";"
                      << static_cast<int>(color.g) << ";"
                      << static_cast<int>(color.b) << "m"
                      << text << "\033[0m";
    }
    std::string Log_handler::change_color_message(const std::string_view& text,STATUS level){
        switch (level) {
            case STATUS::DEBUG: return std::format("\033[38;2;0;255;0m{}\033[0m", text);
            case STATUS::ERROR: return std::format("\033[38;2;255;0;0m{}\033[0m", text);
            case STATUS::INFO: return std::format("\033[38;2;50;128;128m{}\033[0m", text);
            case STATUS::WARN: return std::format("\033[38;2;255;255;0m{}\033[0m", text);
            default:
                return "";
        }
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
        print_rgb("[INFO]: ", cyan);
        std::cout << message << '\n';
    }
    void Log_handler::warn_format(const std::string_view &message, const std::string_view func_name){
        print_rgb("[WARN]: ", yellow);
        std::cerr << "Func = " << func_name << " => " << message << '\n';
    }
    void Log_handler::error_format(const std::string_view &message, const std::source_location &loc){
        print_rgb("[Error]:", red);
        std::cerr <<" Func = " << loc.function_name() << " |"<<
            loc.line() << ":" << loc.column() <<"| => "<< message <<
            "\t(File " << loc.file_name() << ") \n";
        std::string line = get_line(loc.file_name(), loc.line() - 1);
        if (line.empty()) {
            return;
        }
        trim(line);
        std::string text = std::format("\n\tLine : {} => {} \n\n", loc.line(), line);
        print_rgb(text, red);
    }
    void Log_handler::debug_format(const std::string_view &message, const std::source_location &loc){
        print_rgb("[DEBUG]: ", green);
        std::cerr << "Func = " << loc.function_name() << " |"<<
            loc.line() << ":" << loc.column() <<"| => "<< message <<
            "\t(File " << loc.file_name() << ") \n";
    }
    void Log_handler::unknown_fomat(const std::source_location& loc){
        std::string line = get_line(loc.file_name(), loc.line() - 1);
        if (line.empty()) {
            std::cerr << "[UNKNOWN]: "  << "Func = " << loc.function_name()<< " |"
                << loc.line() << ":" << loc.column() << "|"
                << "\t(File "<< loc.file_name() <<")\n";
            return;
        }
        std::cerr << "[UNKNOWN]: check this line: "<< loc.line() << " in " << loc.file_name()<<" => ";
        trim(line);
        std::cerr << line << '\n';
    }
    //INFO: [message]
    //WARN: funtion_name [message]
    //ERROR: file_name line:collum func_name => [message]\n actual line| i can get the line of the file for printing
    //DEBUG: file_name line:collum func_name => [message]
    void Log_handler::println(const std::string_view& message,STATUS stat ,const std::source_location& loc){
        switch (stat) {
            case STATUS::INFO: {
                    std::string text = change_color_message(message, STATUS::INFO);
                    info_format(text);
                    break;
                }
            case STATUS::WARN: {
                    std::string text = change_color_message(message, STATUS::WARN);
                    warn_format(text, loc.function_name());
                    break;
                }
            case STATUS::ERROR:{
                    std::string text = change_color_message(message, STATUS::ERROR);
                    error_format(text, loc);
                    break;
                }
            case STATUS::DEBUG: {
                    std::string text = change_color_message(message, STATUS::DEBUG);
                    debug_format(text, loc);
                    break;
                }
            case STATUS::UNKNOWN: unknown_fomat(loc);
                break;
        }
    }
}
