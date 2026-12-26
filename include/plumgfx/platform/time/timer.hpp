#pragma once
#include <chrono>
#include <memory>

namespace plum::detail {
    // ======================
    // accurate timer functions mainly for fps limiter maybe i will publish this to user?

    // TODO --------------
    // giving user access to this?
    class Timer {
    public:
        Timer();
        ~Timer();

        Timer(const Timer&) = delete;
        Timer& operator=(const Timer&) = delete;

        // Less accurate
        void sleep_until(std::chrono::steady_clock::time_point deadline);
        // More accurate
        void spin_until(std::chrono::steady_clock::time_point deadline);

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };
}
