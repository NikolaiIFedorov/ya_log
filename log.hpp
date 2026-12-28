#pragma once

#include <chrono>
#include <source_location>
#include <type_traits>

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
    inline static std::chrono::time_point lastLogTime = clock.now();

    static int indentSize;
    static uint32_t logCount;

    static void startTrace(std::string header);
    static void endTrace();
    template <typename... Msg> static void logIndentLine(bool header, Msg... msg);
    template <typename... Msg> static std::string seperatePack(Msg... msg);

    template <typename... Msg> static std::string format(bool header, Msg... msg);
};

#include "log.tpp"