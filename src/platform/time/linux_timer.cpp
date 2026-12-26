#include "plumgfx/platform/time/timer.hpp"

#include <time.h>
#include <system_error>
#include <xmmintrin.h>

namespace plum::detail {
    struct Timer::Impl {};

    Timer::Timer() = default;

    Timer::~Timer() = default;

    // linux better fr
    void Timer::sleep_until(const std::chrono::steady_clock::time_point deadline) {
        const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(deadline.time_since_epoch());
        const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(ns);
        const auto nanoseconds = ns - seconds;

        timespec ts = {};
        ts.tv_sec = static_cast<time_t>(seconds.count());
        ts.tv_nsec = static_cast<long>(nanoseconds.count());

        int result;

        do {
            result = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, nullptr);
        } while (result == EINTR);

        if (result != 0)
            throw std::system_error(result,std::generic_category(),"clock_nanosleep failed");
    }

    void Timer::spin_until(const std::chrono::steady_clock::time_point deadline) {
        const auto deadline_ns =std::chrono::duration_cast<std::chrono::nanoseconds>(deadline.time_since_epoch()).count();
        const auto deadline_sec = deadline_ns / 1'000'000'000;
        const auto deadline_nsec = deadline_ns % 1'000'000'000;

        timespec ts{};
        while (true) {
            _mm_pause(); // so cpu doesnt go brrrrrrr
            clock_gettime(CLOCK_MONOTONIC, &ts);

            const auto now_ns = ts.tv_sec * 1'000'000'000LL + ts.tv_nsec;

            if (now_ns >= deadline_sec * 1'000'000'000LL + deadline_nsec)
                break;
        }
    }
}
