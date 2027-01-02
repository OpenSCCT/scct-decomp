// mopp_code_building.cpp -- makes the program of a tree of boxes for a collection of shapes
//
// The names are invented.
#include "mopp_builder.h"

// Makes the program for a collection of shapes.
hkMoppCode* hkBuildMoppCode(const hkShapeCollection* collection, const hkMoppSettings& settings)
{
    hkMoppCollectionSource source(collection);
    hkMoppBuilder builder(0);
    {
        hkMoppCostSettings costSettings(0);
        costSettings.m_overlap = 1.0f;
        if (!settings.m_keepsIdsTogether) {
            costSettings.m_ids = 0.0f;
        }
        builder.setCostSettings(costSettings);
    }
    {
        hkMoppAssemblerSettings assemblerSettings;
        assemblerSettings.unk_00 = settings.getUnk20();
        assemblerSettings.unk_04 = settings.getUnk24();
        assemblerSettings.unk_08 = settings.getUnk28();
        assemblerSettings.m_tolerance = settings.getTolerance();
        builder.setAssemblerSettings(assemblerSettings);
    }
    {
        hkMoppSplitterLevel splitterSettings(0);
        if (settings.m_isSlow) {
            splitterSettings.m_maxNumOpen = 50;
        } else {
            splitterSettings.m_numFree = 0;
            splitterSettings.m_maxNumOpen = 0;
        }
        splitterSettings.m_searchRange = 5;
        builder.setSplitterSettings(splitterSettings);
    }
    int size = builder.getBufferSize(&source);
    void* buffer = hkMemoryInstance->allocate(size, HK_USE_MOPP);
    hkMoppCode* code = builder.build(&source, buffer, size);
    hkMemoryInstance->deallocate(buffer);
    return code;
}
