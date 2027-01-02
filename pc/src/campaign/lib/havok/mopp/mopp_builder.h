// mopp_builder.h -- hkMoppBuilder, which makes the program of a tree of boxes, and what it works with
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_MOPP_BUILDER_H
#define CAMPAIGN_LIB_HAVOK_MOPP_MOPP_BUILDER_H

#include "mopp_cost_function.h"

class hkShapeCollection;

// How close the boxes lie to the shapes and what a tree may cost (table at 0x1114a2fc).
//
// VIEW: full declaration of hkMoppSettings, to be joined with mopp_code_builder.h.
class hkMoppSettings {
public:
    hkMoppSettings(); // 0x507c30
    virtual ~hkMoppSettings() {}

    hkReal getUnk20() const;                       // 0x507c00
    hkReal getUnk24() const;                       // 0x507c20
    hkReal getUnk28() const;                       // 0x507be0
    void setTolerance(const hkVector4& tolerance); // 0x507c70
    hkVector4 getTolerance() const;                // 0x507cc0

    hkVector4 m_tolerance; // +0x10
    hkReal unk_20;
    hkReal unk_24;
    hkReal unk_28;
    hkBool m_keepsIdsTogether;
    hkBool m_isSlow;
};

// VIEW: hkMoppPrimitiveSource with the argument of its second function, to be joined with mopp_splitter.h.
class hkMoppPrimitiveSupply : public hkBaseObject {
public:
    virtual int getNumPrimitives() = 0;
    virtual void getPrimitives(hkMoppPrimitive* primitives) = 0;
    virtual void project(const hkMoppDirection* direction, hkMoppPrimitive* primitives, int numPrimitives, hkReal* min,
                         hkReal* max) = 0;
    virtual void findExtent(const hkMoppDirection* direction, const hkMoppPrimitive* primitives, int numPrimitives,
                            hkReal* min, hkReal* max) = 0;
    virtual void clip(const hkMoppPrimitive* from, const hkVector4* normal, hkReal distance, int depth,
                      hkMoppPrimitive* to) = 0;
    virtual int getProperties(const hkMoppPrimitive* primitive, unsigned int* properties) = 0;
};

// The shapes of a collection as the primitives of a tree (table at 0x1114a870).
class hkMoppCollectionSource : public hkMoppPrimitiveSupply {
public:
    HK_COUNTED_ALLOCATION(HK_USE_MOPP)

    explicit hkMoppCollectionSource(const hkShapeCollection* collection); // 0x510ea0
    virtual ~hkMoppCollectionSource();                                    // 0x510ec0
    virtual int getNumPrimitives();
    virtual void getPrimitives(hkMoppPrimitive* primitives);
    virtual void project(const hkMoppDirection* direction, hkMoppPrimitive* primitives, int numPrimitives, hkReal* min,
                         hkReal* max);
    virtual void findExtent(const hkMoppDirection* direction, const hkMoppPrimitive* primitives, int numPrimitives,
                            hkReal* min, hkReal* max);
    virtual void clip(const hkMoppPrimitive* from, const hkVector4* normal, hkReal distance, int depth,
                      hkMoppPrimitive* to);
    virtual int getProperties(const hkMoppPrimitive* primitive, unsigned int* properties);

    // How far one shape reaches along a direction and against it.
    void getExtent(const hkMoppPrimitive* primitive, const hkMoppDirection* direction, hkReal* min, hkReal* max); // 0x510ed0

    const hkShapeCollection* m_collection;
    int m_numPrimitives;
};

// VIEW: the constructor of hkMoppSplitterSettings, to be joined with mopp_splitter.h.
struct hkMoppSplitterLevel : public hkMoppSplitterSettings {
    explicit hkMoppSplitterLevel(int level); // 0x5113e0
};

// Makes the program of a tree.
class hkMoppBuilder {
public:
    explicit hkMoppBuilder(int level); // 0x511180
    ~hkMoppBuilder();                  // 0x5110c0

    void setSplitterSettings(const hkMoppSplitterSettings& settings);   // 0x5110d0
    void setCostSettings(const hkMoppCostSettings& settings);           // 0x511100
    void setAssemblerSettings(const hkMoppAssemblerSettings& settings); // 0x5113a0
    // How much room the nodes and primitives need.
    int getBufferSize(hkMoppPrimitiveSupply* source) const; // 0x511130
    // Takes room of its own when the one given is too small.
    hkMoppCode* build(hkMoppPrimitiveSupply* source, void* buffer, int bufferSize); // 0x511220

    hkMoppNode* m_root;
    hkMoppSplitterLevel m_splitterSettings;
    hkMoppCostSettings m_costSettings;
    hkMoppAssemblerSettings m_assemblerSettings;
};

#endif // CAMPAIGN_LIB_HAVOK_MOPP_MOPP_BUILDER_H
