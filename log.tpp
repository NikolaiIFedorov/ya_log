#pragma once

#include "log.hpp"
#include <chrono>
#include <iostream>
#include <source_location>
#include <sstream>
#include <string>
#include <type_traits>

int Log::indentSize = 0;
uint32_t Log::logCount = 0;

template <typename Fn, typename... WriteT>
decltype(auto) Log::Traceable::operator()(Fn &&fn, WriteT &&...writeVal) {
    return Log::executeTrace(fileName, line, functionName, fn, writeVal...);
};

Log::Trace::Trace(const std::string &functionName, const std::string &fileName, const int &line)
    : startTimePoint(clock.now()) {

    logCount++;
    logIndentLine<true>(
        format<true>("[", logCount, "]") + functionName + format<true>(" called: "));

    indentSize++;

    logIndentLine<false>(format<false>(" at: ") + fileName + format<false>(":"), line);
};

Log::Trace::~Trace() {
    const int duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(clock.now() - startTimePoint).count();
    logIndentLine<false>(format<false>(" runtime: "), duration, format<false>("ms"));

    indentSize--;
    if (indentSize == 0)
        std::cout << "\n";
};

template <typename Fn, typename... WriteT>
decltype(auto) Log::executeTrace(
    const char *fileName,
    const int &line,
    const char *functionName,
    Fn &&fn,
    WriteT &&...writeVal) {
    const std::string &functionNameStr = std::string(functionName);
    const std::string &fileNameStr = std::string(fileName);
    const std::string path = fileNameStr + std::to_string(line);

    Trace trace(functionNameStr, fileNameStr, line);

    if constexpr (sizeof...(writeVal) > 0)
        logIndentLine<false>(format<false>(" with: "), seperatePack(writeVal...));

    if constexpr (std::is_void_v<std::invoke_result_t<Fn, WriteT...>>) {
        fn(writeVal...);
        return;
    } else {
        const auto returnVal = fn(writeVal...);
        logIndentLine<false>(format<false>(" returned: "), returnVal);

        return returnVal;
    }
};

template <bool isHeader, typename... Msg> void Log::logIndentLine(Msg... msg) {
    std::cout << "\n" << std::string(indentSize * 2, ' ');
    if constexpr (!isHeader)
        std::cout << format<false>("|");

    (std::cout << ... << msg);
};

template <typename... Msg> std::string Log::seperatePack(const Msg &...msg) {
    std::ostringstream out;
    std::string seperator = "";
    ((out << seperator << msg, seperator = format<false>(", ")), ...);
    return out.str();
}

template <bool isHeader, typename... Msg> std::string Log::format(const Msg &...msg) {
    std::ostringstream out;
    (out << ... << msg);

    std::string format = "\033[2m";
    if constexpr (isHeader)
        format += "\033[4m";

    return format + out.str() + "\033[0m";
}

consteval Log::Traceable Log::trace(std::source_location location) {
    return Traceable(location.file_name(), location.line(), location.function_name());
}