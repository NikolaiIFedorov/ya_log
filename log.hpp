#pragma once

#include <chrono>
#include <source_location>
#include <string>
#include <unordered_map>

struct Log {
  public:
    struct Traceable {
        std::source_location location;

        template <typename Fn, typename... Args> decltype(auto) operator()(Fn fn, Args... args);
    };

    static Traceable trace(std::source_location location = std::source_location::current());

  private:
    static std::chrono::steady_clock clock;
    static std::unordered_map<std::string, decltype(clock.now())> startTimeFromPath;

    static int indentSize;
    static uint32_t logCount;

    static void startTrace(std::string header, std::string path);
    static void endTrace(std::string path);
    template <typename Fn, typename... Args>
    static decltype(auto) executeTrace(std::source_location location, Fn fn, Args... args);

    template <typename... Msg> static void logIndentLine(bool header, Msg... msg);
    template <typename... Msg> static std::string seperatePack(Msg... msg);

    template <typename... Msg> static std::string format(bool header, Msg... msg);
};

#include "log.tpp"