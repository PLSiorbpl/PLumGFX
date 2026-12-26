#pragma once
#include <chrono>
#include "plumgfx/platform/time/timer.hpp"

namespace plum {
    // TODO --------------
    // Consider expanding this class with
    // Sleep() capability   (not accurate but efficient)
    // ???_Sleep()          (accurate slightly less efficient)
    // since we have direct access to detail::Timer here
    class Time {
    public:
        void start();
        void reset();
        void update(); // Use once per frame/whatever (used for FPS/dt)
        void limit_fps();


        [[nodiscard]] double elapsed_time() const; // In seconds
        [[nodiscard]] double elapsed_milliseconds() const; // In miliseconds


        [[nodiscard]] double delta_time() const;
        [[nodiscard]] double frame_time() const;
        [[nodiscard]] double fps() const;
        [[nodiscard]] double average_fps() const;

        void set_target_fps(const double target) {
            if (target <= 0.0) { target_fps_ = Duration::zero(); return; }
            target_fps_ = std::chrono::duration<double>(1.0 / target);
        }
        [[nodiscard]] double target_fps() const { return target_fps_.count() > 0.0 ? 1.0 / target_fps_.count() : 0.0; }
        void set_time_scale(const double scale) { time_scale_ = scale; }
        [[nodiscard]] double time_scale() const { return time_scale_; }
        void set_max_dt(const double max_dt) { max_delta_time_ = max_dt; }
        [[nodiscard]] double max_dt() const { return max_delta_time_; }

    private:
        detail::Timer timer_;

        using Clock = std::chrono::steady_clock;
        using Duration = std::chrono::duration<double>;
        using TimePoint = std::chrono::steady_clock::time_point;

        TimePoint start_time_;
        TimePoint last_frame_time_;
        TimePoint fps_time_;
        Clock::time_point frame_start_;

        Duration frame_time_ = {};
        Duration delta_time_ = {};
        Duration target_fps_ = {};

        double time_scale_ = 1.0f;
        double max_delta_time_ = -1.0;

        uint64_t frames_ = 0;
        uint64_t total_frames_ = 0;
        double fps_ = 0.0;
    };
}
