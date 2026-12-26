#include "plumgfx/platform/time/timer.hpp"

#include "windows.h"

namespace plum::detail {
    struct Timer::Impl {
        HANDLE handle;
        LARGE_INTEGER frequency;
    };

    Timer::Timer() {
        HANDLE handle = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);

        if (!handle) {
            handle = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
        }

        if (!handle)
            throw std::runtime_error("Failed to create Windows timer");

        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        impl_ = std::make_unique<Impl>(handle, frequency);
    }

    Timer::~Timer() {
        if (impl_) {
            CloseHandle(impl_->handle);
        }
    }

    void Timer::sleep_until(const std::chrono::steady_clock::time_point deadline) {
        const auto now = std::chrono::steady_clock::now();

        if (deadline <= now)
            return;

        const auto remaining = deadline - now;

        using Tick = std::chrono::duration<long long,std::ratio<1, 10'000'000>>;
        const auto ticks = std::chrono::ceil<Tick>(remaining).count();

        if (ticks <= 0)
            return;

        LARGE_INTEGER due_time{};
        due_time.QuadPart = -ticks;

        if (!SetWaitableTimer(impl_->handle, &due_time, 0, nullptr, nullptr, FALSE)) {
            throw std::runtime_error("Failed to set Windows timer");
        }

        const DWORD result = WaitForSingleObject(impl_->handle,INFINITE);

        if (result != WAIT_OBJECT_0)
            throw std::runtime_error("Failed waiting for Windows timer");
    }

    void Timer::spin_until(const std::chrono::steady_clock::time_point deadline) {
        LARGE_INTEGER start;

        const auto remaining = deadline - std::chrono::steady_clock::now();
        if (remaining <= std::chrono::steady_clock::duration::zero())
            return;

        QueryPerformanceCounter(&start);

        const auto remaining_seconds = std::chrono::duration<double>(remaining).count();
        const auto target_ticks = static_cast<LONGLONG>(remaining_seconds * impl_->frequency.QuadPart);

        const LONGLONG target = start.QuadPart + target_ticks;
        LARGE_INTEGER current;

        while (true) {
            _mm_pause(); // so cpu doesnt go brrrrrrr
            QueryPerformanceCounter(&current);
            if (current.QuadPart >= target) break;
        }
    }
}
