#pragma once

#include <chrono>

typedef std::chrono::time_point<std::chrono::steady_clock> time_point;
typedef std::chrono::duration<double, std::chrono::milliseconds::period> time_duration;

class Clock {
public:
	static time_point start;

	static void startClock();

	static time_point getTimeStampNow();

	// returns in milliseconds
	static time_duration getGlobalElapsedTime();
};

class ClockComp {
private:
	time_point timeStamp;
public:
	ClockComp();
	~ClockComp();

	void takeTimeStamp();
	
	// returns in milliseconds
	double getElapsedTimeSinceStamp();
	//bool hasOneSecondElapsedSinceStamp();
};