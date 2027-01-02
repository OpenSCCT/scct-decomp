// mopp_instructions.cpp -- hkMoppDefaultAssembler: the instructions of the program
//
// The names in this file are invented.
#include "mopp_assembler.h"

// Sets a property of all shapes that follow.
void hkMoppDefaultAssembler::addProperty(int index, int value)
{
    if (value < 0) {
        m_writer->add32(0x68 + index, value);
    } else if (value < 0x100) {
        m_writer->add8(0x60 + index, value);
    } else if (value < 0x10000) {
        m_writer->add16(0x64 + index, value);
    } else {
        m_writer->add32(0x68 + index, value);
    }
}

// Makes the steps smaller and moves the corner.
void hkMoppDefaultAssembler::addRescale(const hkMoppRescale& rescale)
{
    m_writer->add(rescale.m_offsets[2]);
    m_writer->add(rescale.m_offsets[1]);
    m_writer->add(rescale.m_offsets[0]);
    m_writer->add(rescale.m_shift);
}

// Adds a number to those of all shapes that follow.
void hkMoppDefaultAssembler::addIdOffset(unsigned int offset)
{
    if (offset < 0x100) {
        m_writer->add8(9, offset);
    } else if (offset < 0x10000) {
        m_writer->add16(10, offset);
    } else {
        m_writer->add32(11, offset);
    }
}

// Gives up when the box that is looked for lies outside the limits of a node.
void hkMoppDefaultAssembler::addLimits(hkMoppNode* node, const hkMoppState& state)
{
    const hkMoppAssemblerData& data = node->getAssemblerData();
    for (int i = 0; i < 3; ++i) {
        if (data.m_limits[i] == hkMoppAssemblerData::LIMITS_SHORT) {
            int offset = state.m_offsets[i];
            int high = (state.m_extents[i].m_high - offset) >> state.m_shift;
            int low = (state.m_extents[i].m_low - offset) >> state.m_shift;
            m_writer->add(high + 1);
            m_writer->add(low);
            m_writer->add(0x26 + i);
        }
        if (data.m_limits[i] == hkMoppAssemblerData::LIMITS_LONG) {
            int low = state.m_extents[i].m_low;
            int high = state.m_extents[i].m_high;
            m_writer->add24(high + 1);
            m_writer->add24(low);
            m_writer->add(0x29 + i);
        }
    }
}

// Sets the properties at a node below which all shapes have the same ones.
void hkMoppDefaultAssembler::addProperties(const hkMoppNode* node, const hkMoppState& parent,
                                           const hkMoppState& state)
{
    if (node->m_parent) {
        if (state.m_propertyRanges[0] == 0 && parent.m_propertyRanges[0] != 0) {
            addProperty(0, state.m_propertyOffsets[0]);
        }
    } else {
        if (state.m_propertyRanges[0] == 0 && state.m_propertyOffsets[0] != 0) {
            addProperty(0, state.m_propertyOffsets[0]);
        }
    }
}

// Reports a shape. Returns how long the instructions are.
int hkMoppDefaultAssembler::addTerminal(const hkMoppTerminalNode* node, const hkMoppState& parent,
                                        const hkMoppState& state)
{
    int start = m_writer->getSize();
    unsigned int id = node->m_primitive->m_id - state.m_idOffset;
    if (id < 0x20) {
        m_writer->addShort(0x30, id);
    } else if (id < 0x100) {
        m_writer->add8(0x50, id);
    } else if (id < 0x10000) {
        m_writer->add16(0x51, id);
    } else if (id < 0x1000000) {
        m_writer->add24(0x52, id);
    } else {
        m_writer->add32(0x53, id);
    }
    for (int i = 0; i < node->m_numProperties; ++i) {
        if (node->m_minProperties[i] != 0 && parent.m_propertyRanges[i] != 0) {
            addProperty(i, node->m_minProperties[i]);
        }
    }
    return m_writer->getSize() - start;
}

// Goes on at another place of the program, unless that place follows.
void hkMoppDefaultAssembler::addJump(int target)
{
    int distance = m_writer->getSize() - target;
    if (distance > 0) {
        if (distance < 0xff) {
            m_writer->add8(5, distance);
        } else if (distance < 0xffff) {
            m_writer->add16(6, distance);
        } else if (distance < 0xffffff) {
            m_writer->add24(7, distance);
        } else {
            m_writer->add32(8, distance);
        }
    }
}
