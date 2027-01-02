// session_clock_class.h -- the time that the stations of a session share, from SessionClock.cpp
#ifndef CAMPAIGN_QUAZAL_SESSION_CLOCK_CLASS_H
#define CAMPAIGN_QUAZAL_SESSION_CLOCK_CLASS_H

#include "clock.h"
#include "context_variable_class.h"
#include "job_scheduler.h"
#include "remote_call.h"
#include "root_do.h"

namespace Quazal {

#pragma pack(push, 4)

// An average in which old samples count less and less. The names are invented.
class WeightedAverage {
public:
    WeightedAverage(float weight)                                                           // 0x4f0960
    {
        Reset();
        m_weight = weight;
    }

    void Reset()                                                                            // 0x4f0850
    {
        m_average = 0;
        m_total = 0;
    }
    void Add(int sample, float weight)                                                      // 0x4f0700
    {
        float part = weight;
        float total = weight + m_total;
        if (total < 1.0f) {
            part = weight / total;
        }
        m_total = total;
        m_average = (1.0f - part) * m_average + (float)sample * part;
    }
    void Add(int sample) { Add(sample, m_weight); }                                         // 0x4f0750
    int GetAverage() const { return (int)m_average; }                                       // 0x4f07b0
    void SetWeight(float weight) { m_weight = weight; }

private:
    float m_average;                // +0x00
    float m_weight;                 // +0x04: of a new sample
    float m_total;                  // +0x08: the weights of all samples so far
};

// VIEW: all of SessionClockData, to be joined with session_clock_definition.h
// The part of SessionClock that is made from its definition. The name is invented.
class SessionClockData : public RootDO {
public:
    SessionClockData();                                                                     // 0x4f0300
    virtual ~SessionClockData() {}
    virtual bool IsWellKnown() const { return true; }
    virtual void OnOperation(Operation *operation, int phase);

    bool CallAdjustTime(RMCContext *context, const __int64 &adjustment);                    // 0x4eff40
    bool CallSyncRequest(RMCContext *context, const unsigned __int64 &sendTime);            // 0x4f0010
    bool CallSyncResponse(RMCContext *context, const unsigned __int64 &sendTime,
        const unsigned __int64 &receiveTime, const int &offset);                            // 0x4f00f0
};

// VIEW: all of SessionClock, to be joined with session_clock_definition.h
// The strings of the library name the class. Most names of its members are invented.
class SessionClock : public SessionClockData {
public:
    // Asks the master for the time again and again. Its own text gives the name.
    class JobSendPulse : public Job {
    public:
        JobSendPulse();                                                                     // 0x4f0570
        virtual void Prepare();                                                             // slot 3: 0x4f0bc0
    };

    SessionClock();                                                                         // 0x4f1450
    virtual ~SessionClock();                                                                // 0x4f0ae0
    virtual void unk_slot_9(Operation *operation);                                          // slot 9: 0x4f1590

    static SessionClock *GetInstance();                                                     // 0x4f0b40
    static void SetDefaults();                                                              // 0x4f08c0
    static bool SetReadyCount(unsigned int count);                                          // 0x4f05e0
    static bool SetInterval(int milliseconds);                                              // 0x4f0610
    static bool SetSampleCount(unsigned int count);                                         // 0x4f0900
    static bool IsReady();                                                                  // 0x4f0b60
    static void RequestTime();                                                              // 0x4f0b90
    static void ResetSpeed();                                                               // 0x4f0f80
    static Time GetSessionTime();                                                           // 0x4f1550
    static unsigned __int64 GetMilliseconds();                                              // 0x4f1640
    static bool SetSessionTime(Time time);                                                  // 0x4f1690

    void GetResolution(Time *resolution);                                                      // 0x4f0640
    bool SendRequest();                                                                     // 0x4f0650
    bool SetTime(Time time);                                                                // 0x4f0c40
    Time GetTime();                                                                         // 0x4f0d30
    void AddSample(Time time);                                                              // 0x4f0e00
    bool SetSpeed(float speed);                                                             // 0x4f0f00
    bool Pause();                                                                           // 0x4f0fc0
    bool Resume();                                                                          // 0x4f1000
    void StartPulse();                                                                      // 0x4f1040
    void StopPulse();                                                                       // 0x4f10f0
    void Start();                                                                           // 0x4f1510

    // The methods that other stations call. The definition names them.
    void SyncRequest(Time sendTime);                                                        // 0x4f1140
    void SyncResponse(Time sendTime, Time receiveTime, int offset);                         // 0x4f1220
    void AdjustTime(__int64 adjustment);                                                    // 0x4f1410

private:
    WeightedAverage m_offsets;      // +0x44: the time of the session minus the time of this machine
    int m_offset;                   // +0x50
    bool m_bSynchronized;           // +0x54
    bool m_bPaused;                 // +0x55
    float m_speed;                  // +0x58
    float m_savedSpeed;             // +0x5c: during a pause
    unsigned int m_sampleCount;     // +0x60
    Time m_lastRequest;             // +0x64
    bool m_bReady;                  // +0x6c
    bool m_bRequesting;             // +0x6d
    Time unk_70;                    // +0x70
    JobSendPulse *m_pPulse;         // +0x78

    static PseudoGlobalVariable<SessionClock *> s_instance;     // 0x1131b370
    static unsigned int s_interval;         // 0x111cdd60: milliseconds between two requests
    static unsigned int s_readyCount;       // 0x111cdd64: samples until the clock is ready
    static unsigned int s_averageCount;     // 0x111cdd68: samples that the average is made of
    static bool s_bUseStationDelays;        // 0x1131b36c
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SESSION_CLOCK_CLASS_H
