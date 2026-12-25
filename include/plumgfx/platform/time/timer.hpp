#pragma once
#include <chrono>
#include <memory>

namespace plum::detail {
    class Timer {
    public:
        Timer();
        ~Timer();

        Timer(const Timer&) = delete;
        Timer& operator=(const Timer&) = delete;

        void sleep_until(std::chrono::steady_clock::time_point deadline);
        void spin_until(std::chrono::steady_clock::time_point deadline);

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };
}
