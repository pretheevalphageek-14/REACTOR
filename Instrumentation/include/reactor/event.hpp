
#pragma once

#include <cstdint>
#include <chrono>
#include <string>
#include <thread>

namespace reactor {

    // Types of events REACTOR can observe.
    enum class EventType : std::uint8_t {
        FunctionEnter,
        FunctionExit
    };

    // Represents one event during program execution.   
    struct Event {

        // Unique event sequence number.
        std::uint64_t sequence{0};

        // What happened?
        EventType type{EventType::FunctionEnter};

        // Which function generated the event?
        std::string function_name;

        // Where did it happen?
        std::string file;

        // Source code line.
        std::uint_least32_t line{0};

        // Which thread generated the event?
        std::thread::id thread_id{};

        // When did it happen?
        std::chrono::steady_clock::time_point timestamp{};
    };

}
