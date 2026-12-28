#pragma once

#include <chrono>
#include <source_location>
#include <string>
#include <type_traits>
#include <unordered_map>

struct Log {
  public:
    template <typename Fn> struct Traceable {
        Fn fn;
        std::source_location location;

        Traceable(Fn fn, std::source_location = std::source_location::current());
    };

    template <typename Fn, typename... WriteT>
    static std::invoke_result_t<Fn, WriteT...> trace(Traceable<Fn> traceable, WriteT... writeVal);

  private:
    static std::chrono::steady_clock clock;
    static std::unordered_map<std::string, decltype(clock.now())> startTimeFromPath;

    static int indentSize;
    static uint32_t logCount;

    static void startTrace(std::string header, std::string path);
    static void endTrace(std::string path);
    template <typename... Msg> static void logIndentLine(bool header, Msg... msg);
    template <typename... Msg> static std::string seperatePack(Msg... msg);

    template <typename... Msg> static std::string format(bool header, Msg... msg);
};

#include "log.tpp"