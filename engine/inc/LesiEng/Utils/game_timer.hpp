#pragma once

namespace lesi_utils {
class GameTimer final {
public:
    GameTimer();
    ~GameTimer() = default;
    
    float TotalTime() const; // in seconds
    float DeltaTime() const; // in seconds

    void Reset(); // Call before message loop.
    void Start(); // Call when unpaused.
    void Stop(); // Call when paused.
    void Tick(); // Call every frame.

private:
    double _seconds_per_count{};
    double _delta_time{};
    __int64 _base_time{};
    __int64 _paused_time{};
    __int64 _stop_time{};
    __int64 _prev_time{};
    __int64 _curr_time{};
    bool _stopped{};
};
} // namespace lesi_utils