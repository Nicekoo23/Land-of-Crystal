#include "stdafx.h"
#include "Clock.h"

time_point Clock::start;

void Clock::startClock() {
	start = std::chrono::steady_clock::now();
}

time_point Clock::getTimeStampNow() {
	return std::chrono::steady_clock::now();
}

time_duration Clock::getGlobalElapsedTime() {
	return std::chrono::steady_clock::now() - Clock::start;
}

ClockComp::ClockComp()
{
	this->timeStamp = Clock::getTimeStampNow();
}

ClockComp::~ClockComp() {}

void ClockComp::takeTimeStamp()
{
	this->timeStamp = Clock::getTimeStampNow();
}

int ClockComp::getElapsedTimeSinceStamp()
{
	auto diff = (std::chrono::steady_clock::now() - this->timeStamp);
	auto diffdelta = time_duration(diff).count();

	//std::cout << "DURATION : " << intdelta << "\n";
	return static_cast<int>(diffdelta);
}