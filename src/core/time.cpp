#include "plumgfx/core/time.hpp"

#include <thread>
#include "chrono"

namespace plum {
    void Time::start() {
        reset();
    }

    double Time::elapsed_time() const {
        const auto elapsed = Clock::now() - start_time_;
        return std::chrono::duration_cast<std::chrono::duration<double>>(elapsed).count();
    }

    double Time::elapsed_milliseconds() const {
        const auto elapsed = Clock::now() - start_time_;
        return std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed).count();
    }

    void Time::update() {
        const auto now = Clock::now();
        frame_time_ = now - last_frame_time_;
        last_frame_time_ = now;

        // This caused me brain damage so I made everything in seconds
        delta_time_ = frame_time_;
        if (max_delta_time_ >= 0.0 && delta_time_.count() > max_delta_time_)
            delta_time_ = Duration(max_delta_time_);
        delta_time_ = Duration(delta_time_.count() * time_scale_);

        frames_++;
        total_frames_++;
        const auto fps_elapsed = now - fps_time_;
        if (fps_elapsed >= std::chrono::milliseconds(500)) {
            fps_ = static_cast<double>(frames_) / std::chrono::duration<double>(fps_elapsed).count();

            frames_ = 0;
            fps_time_ = now;
        }
        frame_start_ = now;
    }

    double Time::delta_time() const {
        return delta_time_.count();
    }

    double Time::frame_time() const {
        return frame_time_.count();
    }

    double Time::fps() const {
        return fps_;
    }

    double Time::average_fps() const {
        const auto elapsed = elapsed_time();

        if (elapsed <= 0.0)
            return 0.0;

        return static_cast<double>(total_frames_) / elapsed;
    }

    void Time::reset() {
        start_time_ = Clock::now();
        last_frame_time_ = start_time_;
        fps_time_ = start_time_;
        frame_start_ = start_time_;

        frame_time_ = Duration::zero();
        delta_time_ = Duration::zero();

        total_frames_ = 0;
        frames_ = 0;
        fps_ = 0;
    }

    void Time::limit_fps() {
        // So all values <= 0 dont limit framerate
        if (target_fps_ <= Duration::zero())
            return;

        constexpr auto sleep_margin = std::chrono::microseconds(500);
        constexpr auto spin_margin = std::chrono::microseconds(5); // This makes more harm than good

        // I hate this stupid but brilliant library called chrono
        const auto deadline = Clock::time_point(std::chrono::duration_cast<Clock::duration>((frame_start_ + target_fps_).time_since_epoch()));
        const auto now = Clock::now();

        if (now >= deadline)
            return;

        const auto sleep_deadline = deadline - sleep_margin;
        const auto spin_deadline = deadline - spin_margin;

        if (now < sleep_deadline)
            timer_.sleep_until(sleep_deadline);

        // Shouldnt make cpu go brrrrrr but we will see
        if (Clock::now() < spin_deadline)
            timer_.spin_until(spin_deadline);
    }
}
