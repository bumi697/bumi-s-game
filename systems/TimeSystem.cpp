#include "TimeSystem.h"

TimeSystem::TimeSystem() {
    lastUpdate = steady_clock::now();
}

bool TimeSystem::isTimeToUpdate(int ms) {
    auto now = steady_clock::now();
    duration<double> elapsed = now - lastUpdate;
    return elapsed.count() * 1000 >= ms;
}

void TimeSystem::resetTimer() {
    lastUpdate = steady_clock::now();
}