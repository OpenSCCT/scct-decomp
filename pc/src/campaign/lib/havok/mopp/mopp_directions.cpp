// mopp_directions.cpp -- hkMoppDefaultAssembler: constructor and the directions a box can be cut
// along
//
// The names in this file are invented.
#include "mopp_assembler.h"

// Fills the directions. A slanted cut costs more.
static __forceinline void initDirections()
{
    hkMoppDirections[0].m_normal.set(1.0f, 0.0f, 0.0f);
    hkMoppDirections[1].m_normal.set(0.0f, 1.0f, 0.0f);
    hkMoppDirections[2].m_normal.set(0.0f, 0.0f, 1.0f);
    hkMoppDirections[0].m_cost = 0.0f;
    hkMoppDirections[1].m_cost = 0.0f;
    hkMoppDirections[2].m_cost = 0.0f;
    hkMoppDirections[3].m_normal.set(0.0f, 1.0f, 1.0f);
    hkMoppDirections[4].m_normal.set(1.0f, 0.0f, 1.0f);
    hkMoppDirections[5].m_normal.set(1.0f, 1.0f, 0.0f);
    hkMoppDirections[3].m_cost = 0.2f;
    hkMoppDirections[4].m_cost = 0.2f;
    hkMoppDirections[5].m_cost = 0.2f;
    hkMoppDirections[6].m_normal.set(0.0f, 1.0f, -1.0f);
    hkMoppDirections[7].m_normal.set(1.0f, 0.0f, -1.0f);
    hkMoppDirections[8].m_normal.set(1.0f, -1.0f, 0.0f);
    hkMoppDirections[6].m_cost = 0.25f;
    hkMoppDirections[7].m_cost = 0.25f;
    hkMoppDirections[8].m_cost = 0.25f;
    hkMoppDirections[9].m_normal.set(1.0f, 1.0f, 1.0f);
    hkMoppDirections[10].m_normal.set(1.0f, 1.0f, -1.0f);
    hkMoppDirections[11].m_normal.set(1.0f, -1.0f, -1.0f);
    hkMoppDirections[12].m_normal.set(1.0f, -1.0f, -1.0f);
    hkMoppDirections[9].m_cost = 0.3f;
    hkMoppDirections[10].m_cost = 0.32f;
    hkMoppDirections[11].m_cost = 0.32f;
    hkMoppDirections[12].m_cost = 0.34f;
    for (int i = 0; i < 13; ++i) {
        hkMoppDirections[i].m_normal.normalize3();
        hkMoppDirections[i].m_index = i;
    }
}

// Takes over the settings.
inline void hkMoppDefaultAssembler::setSettings(const hkMoppAssemblerSettings& settings)
{
    m_settings = settings;
}

// Constructor. Retail fills the directions each time.
hkMoppDefaultAssembler::hkMoppDefaultAssembler(const hkMoppAssemblerSettings& settings,
                                               hkMoppCodeWriter* writer, void* newUnk_08)
{
    initDirections();
    setSettings(settings);
    m_writer = writer;
    unk_08 = newUnk_08;
    m_owner = 0;
}
