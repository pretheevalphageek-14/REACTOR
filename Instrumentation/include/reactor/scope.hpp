
#pragma once

#include <string>

namespace reactor {

    class ScopeGuard {
    public:

        ScopeGuard(
            const char* function,
            const char* file,
            int line
        );

        ~ScopeGuard();

        // Prevent accidental copying.
        ScopeGuard(const ScopeGuard&) = delete;

        ScopeGuard& operator=(
            const ScopeGuard&
        ) = delete;

    private:

        std::string function_;
        std::string file_;
        int line_;
    };

}

// Automatically create a scope tracker.
#define REACTOR_FUNCTION() \
    ::reactor::ScopeGuard reactor_scope_guard( \
        __func__, __FILE__, __LINE__ \
    )
