#pragma once
#include <cstdint>
#include <Windows.h>
#include <assert.h>

namespace WhattaEngine
{
	int64_t GetCurrentCPUCounter();
	float Calc_LastFrameTime_ms();
	double GetCPUCounterFrequency_ms();
}