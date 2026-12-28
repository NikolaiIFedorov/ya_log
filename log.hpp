#pragma once

#include <chrono>
#include <source_location>
#include <string>

struct Log {
  public:
    struct Traceable {
        const char *fileName;
        const int line;
        const char *functionName;

        template <typename Fn, typename... Args> decltype(auto) operator()(Fn &&fn, Args &&...args);
    };

    static consteval Traceable
    trace(std::source_location location = std::source_location::current());

  private:
    using ChronoClock = std::chrono::steady_clock;

    struct Trace {
        using TimePoint = std::chrono::time_point<ChronoClock>;

        Trace(const std::string &functionName, const std::string &fileName, const int &line);
        ~Trace();

        const TimePoint startTimePoint;
    };

    static ChronoClock clock;

    static int indentSize;
    static uint32_t logCount;

    template <typename Fn, typename... Args>
    static decltype(auto) executeTrace(
        const char *fileName,
        const int &line,
        const char *functionName,
        Fn &&fn,
        Args &&...args);

    template <bool isHeader, typename... Msg> static void logIndentLine(Msg... msg);

    template <typename... Msg> static std::string seperatePack(const Msg &...msg);
    template <bool isHeader, typename... Msg> static std::string format(const Msg &...msg);
};

#include "log.tpp"