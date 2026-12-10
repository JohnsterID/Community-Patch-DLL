#pragma once
#ifndef CVTIMER_H
#define CVTIMER_H

// Elapsed wall-clock time in seconds, on the runtime clock (VpRuntime.h). Replaces FirePlace's FTimer with the same
// behaviour: Start() resets, Peek() reads the running time, Stop() also stores it.
class CvTimer
{
public:
	CvTimer() : m_iStartTicks(0), m_fStopped(0.0f) { Start(); }

	float Start()
	{
		m_iStartTicks = VpClockTicks();
		return (m_fStopped = 0.0f);
	}

	// Starts the timer as if it had been started fOffsetSeconds ago
	float StartWithOffset(float fOffsetSeconds)
	{
		Start();
		m_iStartTicks -= (long long)(fOffsetSeconds / VpClockSecondsPerTick());
		return (m_fStopped = 0.0f);
	}

	float Peek() const
	{
		return (float)((double)(VpClockTicks() - m_iStartTicks) * VpClockSecondsPerTick());
	}

	float Stop()
	{
		return (m_fStopped = Peek());
	}

private:
	long long m_iStartTicks;
	float m_fStopped; // elapsed time at the last Stop()
};

#endif // CVTIMER_H
