#include "FrameTime.h"

namespace WhattaEngine
{
    int64_t GetCurrentCPUCounter()
    {
        LARGE_INTEGER ticks;
        if (!QueryPerformanceCounter(&ticks))
        {
            assert(1);
        }
        return ticks.QuadPart;
    }

    float Calc_LastFrameTime_ms()
    {
        static long g_LastFrameStartTick = 0;
        float g_LastFrameTime_ms;

        long currentTick = GetCurrentCPUCounter();

        if (g_LastFrameStartTick)
        {
            long elapsedTicks = currentTick - g_LastFrameStartTick;
            g_LastFrameTime_ms = elapsedTicks / GetCPUCounterFrequency_ms();
        }
        else
            g_LastFrameTime_ms = 13.3;
        
        g_LastFrameStartTick = currentTick;
        return g_LastFrameTime_ms / 1000.0;
    }
   
    double GetCPUCounterFrequency_ms()
    {
        static double frequency_ms = 0.0;
        if (frequency_ms == 0.0)
        {
            LARGE_INTEGER frequency;
            if (QueryPerformanceFrequency(&frequency))
                frequency_ms = (double)frequency.QuadPart / 1000.0;
            else
            {
                assert(0 && "QueryPerformanceFrequency Failed!");
                frequency_ms = 1.0;
            }
        }
        return frequency_ms;
    }
}