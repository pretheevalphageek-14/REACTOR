
#include "reactor/scope.hpp"
#include "reactor/event.hpp"

#include <atomic>
#include <iostream>

namespace reactor {

    namespace {

        std::atomic<std::uint64_t> next_sequence{1};

        void emit_event(
            EventType type,
            const std::string& function,
            const std::string& file,
            int line
        ) {
            Event event;

            event.sequence = next_sequence.fetch_add(1);
            event.type = type;
            event.function_name = function;
            event.file = file;
            event.line = line;
            event.thread_id = std::this_thread::get_id();
            event.timestamp = std::chrono::steady_clock::now();

            const char* event_name =
                type == EventType::FunctionEnter
                ? "FUNCTION_ENTER"
                : "FUNCTION_EXIT";

            std::cout
                << "["
                << event.sequence
                << "] "
                << event_name
                << " | "
                << event.function_name
                << " | "
                << event.file
                << ":"
                << event.line
                << " | Thread: "
                << event.thread_id
                << '\n';
        }

    }

    ScopeGuard::ScopeGuard(
        const char* function,
        const char* file,
        int line
    )
        : function_(function),
          file_(file),
          line_(line)
    {
        emit_event(
            EventType::FunctionEnter,
            function_,
            file_,
            line_
        );
    }

    ScopeGuard::~ScopeGuard()
    {
        emit_event(
            EventType::FunctionExit,
            function_,
            file_,
            line_
        );
    }

}
    