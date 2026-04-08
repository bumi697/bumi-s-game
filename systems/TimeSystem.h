#ifndef TIMESYSTEM_H
#define TIMESYSTEM_H

#include <chrono>
using namespace std::chrono;

class TimeSystem {
private:
    steady_clock::time_point lastUpdate;
public:
    TimeSystem();
    bool isTimeToUpdate(int ms);
    void resetTimer();
};

#endif