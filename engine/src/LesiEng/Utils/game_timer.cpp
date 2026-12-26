#include <Windows.h>
#include <LesiEng/Utils/game_timer.hpp>

lesi_utils::GameTimer::GameTimer()
    : _seconds_per_count(0.0), _delta_time(-1.0), _base_time(0), 
    _paused_time(0), _prev_time(0), _curr_time(0), _stopped(false)
{
    __int64 counts_per_sec;
    QueryPerformanceFrequency((LARGE_INTEGER*)&counts_per_sec);
    _seconds_per_count = 1.0 / (double)counts_per_sec;
}

float lesi_utils::GameTimer::DeltaTime() const {
    return (float)_delta_time;
}

float lesi_utils::GameTimer::TotalTime() const {
    // If we are stopped, do not count the time that has passed
    // since we stopped. Moreover, if we previously already had
    // a pause, the distance mStopTime - mBaseTime includes paused 
    // time,which we do not want to count. To correct this, we can
    // subtract the paused time from mStopTime: 
    //
    //        previous paused time
    //         |<----------->|
    // ---*------------*-------------*-------*-----------*------> time
    // mBaseTime             mStopTime  mCurrTime
    if(_stopped) {
        return (float)(((_stop_time - _paused_time) - _base_time) * _seconds_per_count);
    }
    // The distance mCurrTime - mBaseTime includes paused time,
    // which we do not want to count. To correct this, we can subtract 
    // the paused time from mCurrTime: 
    //
    // (mCurrTime - mPausedTime) - mBaseTime 
    //
    //           |<--paused time-->|
    // ----*---------------*-----------------*------------*------> time
    // mBaseTime    mStopTime    startTime   mCurrTime
    else {
        return (float)(((_curr_time - _paused_time) - _base_time) * _seconds_per_count);
    }
}

void lesi_utils::GameTimer::Reset() {
    __int64 curr_time;
    QueryPerformanceCounter((LARGE_INTEGER*)&curr_time);
    _base_time = curr_time;
    _prev_time = curr_time;
    _stop_time = 0;
    _stopped = false;
}

void lesi_utils::GameTimer::Stop() {
    // If we are already stopped, then don’t do anything.
    if(!_stopped) {
        __int64 curr_time;
        QueryPerformanceCounter((LARGE_INTEGER*)&curr_time);
        
        // Otherwise, save the time we stopped at, and set 
        // the Boolean flag indicating the timer is stopped.
        _stop_time = curr_time;
        _stopped = true;
    }
}

void lesi_utils::GameTimer::Start() {
    __int64 start_time;
    QueryPerformanceCounter((LARGE_INTEGER*)&start_time);
    
    // Accumulate the time elapsed between stop and start pairs.
    //
    //        |<-------d------->|
    // ---------------*-----------------*------------> time
    //       mStopTime    startTime   
    // If we are resuming the timer from a stopped state...
    if(_stopped) {
        // then accumulate the paused time.
        _paused_time += (start_time - _stop_time); 
        // since we are starting the timer back up, the current 
        // previous time is not valid, as it occurred while paused.
        // So reset it to the current time.
        _prev_time = start_time;
        // no longer stopped...
        _stop_time = 0;
        _stopped = false;
    }
}

void lesi_utils::GameTimer::Tick() {
    if(_stopped) {
        _delta_time = 0.0;
        return;
    }

    // Get the time this frame.
    __int64 curr_time;
    QueryPerformanceCounter((LARGE_INTEGER*)&curr_time);
    _curr_time = curr_time;
    
    // Time difference between this frame and the previous.
    _delta_time = (curr_time - _prev_time) * _seconds_per_count;
    
    // Prepare for next frame.
    _prev_time = curr_time;
    
    // Force nonnegative. The DXSDK’s CDXUTTimer mentions that if the 
    // processor goes into a power save mode or we get shuffled to
    // another processor, then mDeltaTime can be negative.
    if(_delta_time < 0.0) {
        _delta_time = 0.0;
    }
}
