#pragma once

#include "log.hpp"
#include <chrono>
#include <iostream>
#include <source_location>
#include <sstream>
#include <string>
#include <type_traits>
#include <unordered_map>

std::unordered_map<std::string, decltype(Log::clock.now())> Log::startTimeFromPath = {};
int Log::indentSize = 0;
uint32_t Log::logCount = 0;

template <typename Fn, typename... WriteT>
decltype(auto) Log::Traceable::operator()(Fn fn, WriteT... writeVal) {
    return Log::executeTrace(location, fn, writeVal...);
};

void Log::startTrace(std::string header, std::string path) {
    startTimeFromPath[path] = clock.now();

    logCount++;
    logIndentLine(true, format(true, "[", logCount, "]") + header);

    indentSize++;
};

void Log::endTrace(std::string path) {
    const int duration = std::chrono::duration_cast<std::chrono::milliseconds>(
                             clock.now() - startTimeFromPath.at(path))
                             .count();

    logIndentLine(false, format(false, " runtime: "), duration, format(false, "ms"));

    indentSize--;
    if (indentSize == 0)
        std::cout << "\n";

    startTimeFromPath.erase(path);
};

template <typename Fn, typename... WriteT>
decltype(auto) Log::executeTrace(std::source_location location, Fn fn, WriteT... writeVal) {
    const std::string &functionName = std::string(location.function_name());
    const std::string &fileName = std::string(location.file_name());
    const int &line = location.line();
    const std::string path = fileName + std::to_string(line);
    startTrace(functionName + format(true, " called: "), path);

    if constexpr (sizeof...(writeVal) > 0)
        logIndentLine(false, format(false, " with: "), seperatePack(writeVal...));

    logIndentLine(false, format(false, " at: ") + fileName + format(false, ":"), line);
    if constexpr (std::is_void_v<std::invoke_result_t<Fn, WriteT...>>) {
        fn(writeVal...);

        endTrace(path);
        return;
    } else {
        const auto returnVal = fn(writeVal...);
        logIndentLine(false, format(false, " returned: "), returnVal);

        endTrace(path);
        return returnVal;
    }
};

template <typename... Msg> void Log::logIndentLine(bool header, Msg... msg) {
    std::cout << "\n" << std::string(indentSize * 2, ' ');
    if (!header)
        std::cout << format(false, "|");

    (std::cout << ... << msg);
};

template <typename... Msg> std::string Log::seperatePack(Msg... msg) {
    std::ostringstream out;
    std::string seperator = "";
    ((out << seperator << msg, seperator = format(false, ", ")), ...);
    return out.str();
}

template <typename... Msg> std::string Log::format(bool header, Msg... msg) {
    std::ostringstream out;
    (out << ... << msg);
    return (header ? std::string("\033[4m") : std::string("")) + "\033[2m" + out.str() + "\033[0m";
}

Log::Traceable Log::trace(std::source_location location) {
    return Traceable(location);
}