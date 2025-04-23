#pragma once
#include <cmath>

class AnalogADSR
{
public:
    void setSampleRate(double sr)            { sampleRate = sr; }
    void setParameters(float attackSec,
                       float decaySec,
                       float sustainLevel,
                       float releaseSec)
    {
        sustain = sustainLevel;
        aCoef   = std::exp(-1.0f / (attackSec  * (float)sampleRate));
        dCoef   = std::exp(-1.0f / (decaySec   * (float)sampleRate));
        rCoef   = std::exp(-1.0f / (releaseSec * (float)sampleRate));
    }

    /** Call this once per sample (or block) with true while a key is down. */
    void setGate(bool g)
    {
        if (g && !gate)   { state = State::Attack; env = 0.0f; }
        if (!g && gate)   { state = State::Release; }
        gate = g;
    }

    float getNextSample()
    {
        switch (state)
        {
            case State::Idle:    break;
            case State::Attack:
                env = 1.0f + (env - 1.0f) * aCoef;
                if (env >= 0.999f) state = State::Decay;
                break;
            case State::Decay:
                env = sustain + (env - sustain) * dCoef;
                if (env <= sustain + 0.001f) state = State::Sustain;
                break;
            case State::Sustain:
                env = sustain;
                break;
            case State::Release:
                env = 0.0f + (env - 0.0f) * rCoef;
                if (env <= 0.0001f) state = State::Idle;
                break;
        }
        return env;
    }

    bool isActive() const   { return state != State::Idle; }

private:
    enum class State { Idle, Attack, Decay, Sustain, Release } state{State::Idle};
    double aCoef=0, dCoef=0, rCoef=0, sustain=1, sampleRate=44100;
    float  env=0;
    bool   gate=false;
};
