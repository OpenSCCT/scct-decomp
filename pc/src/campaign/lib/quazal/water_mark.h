// water_mark.h -- a counter that remembers its extremes and its average, from WaterMark.cpp
#ifndef CAMPAIGN_QUAZAL_WATER_MARK_H
#define CAMPAIGN_QUAZAL_WATER_MARK_H

#include "list.h"

namespace Quazal {

// WaterMark.cpp and its log line name the class; its members' names are invented.
class WaterMark : public RootObject {
public:
    WaterMark(const wchar_t *name, unsigned int period);                // 0x4be570
    ~WaterMark();                                                       // 0x4be470

    void Reset(unsigned int value, unsigned int now);                   // 0x4bd970
    void UpdateAverage(unsigned int now);                               // 0x4bd9b0
    void Increase(unsigned int amount, unsigned int now);               // 0x4bda30
    void Decrease(unsigned int amount, unsigned int now);               // 0x4bda60
    unsigned int GetCurrent() const;                                    // 0x4bda90
    unsigned int GetHigh() const;                                       // 0x4bdaa0
    void SetPeriod(unsigned int period);                                // 0x4bdab0
    unsigned int GetPeriod() const;                                     // 0x4bdac0
    unsigned int GetLow() const;                                        // 0x4bdad0
    unsigned int GetAverage() const;                                    // 0x4bdae0
    void Trace(unsigned int unread) const;                              // 0x4bdaf0
    void Log() const;                                                   // 0x4bdb00
    static List<WaterMark *> *GetList();                                             // 0x4bdb30
    void Reset(unsigned int value);                                     // 0x4bdcd0
    void Set(unsigned int value);                                       // 0x4bdd50
    void Increase(unsigned int amount);                                 // 0x4bddc0
    void Decrease(unsigned int amount);                                 // 0x4bde30
    static void ResetAll();                                             // 0x4be180
    static void TraceAll();                                             // 0x4be1b0
    static void LogAll(bool usedOnly);                                  // 0x4be1d0
    static void Remove(WaterMark *mark);                                // 0x4be380
    static void Add(WaterMark *mark);                                   // 0x4be500
    const wchar_t *GetName() const;                                     // 0x4be5a0

private:
    unsigned int m_current;         // +0x00
    unsigned int m_high;            // +0x04
    unsigned int m_low;             // +0x08
    const wchar_t *m_name;          // +0x0c
    unsigned int m_lastUpdate;      // +0x10
    unsigned int m_period;          // +0x14: milliseconds that the average looks back
    float m_average;                // +0x18
    unsigned int unk_1c;            // +0x1c
    float m_totalWeight;            // +0x20

    static List<WaterMark *> *s_pList;           // 0x1131b23c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_WATER_MARK_H
