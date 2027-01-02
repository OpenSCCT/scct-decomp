// mopp_cuts.cpp -- hkMoppDefaultAssembler: the instructions that cut a box in two parts
//
// The names in this file are invented.
#include "mopp_assembler.h"

// Adds the instruction for a cut. Parts that overlap little and lie near need a short one.
void hkMoppDefaultAssembler::addCut(int low, int high, int direction, int leftAddress,
                                    int rightAddress)
{
    int rightDistance = m_writer->getSize() - rightAddress;
    if (direction < 3) {
        int leftDistance = m_writer->getSize() - leftAddress;
        if ((leftDistance > 0 || rightDistance > 0xf8) && leftDistance < 0x10000
            && rightDistance < 0x10000) {
            m_writer->add(rightDistance & 0xff);
            m_writer->add(rightDistance >> 8 & 0xff);
            m_writer->add(leftDistance & 0xff);
            m_writer->add(leftDistance >> 8 & 0xff);
            m_writer->add(low);
            m_writer->add(high);
            m_writer->add(0x23 + direction);
            return;
        }
        if (high - low == 1) {
            if (rightDistance > 0xfb) {
                addJump(rightAddress);
                rightAddress = m_writer->getSize();
            }
            addJump(leftAddress);
            m_writer->add(m_writer->getSize() - rightAddress);
            m_writer->add(low);
            m_writer->add(0x20 + direction);
            return;
        }
    }
    if (rightDistance > 0xfb) {
        addJump(rightAddress);
        rightAddress = m_writer->getSize();
    }
    addJump(leftAddress);
    m_writer->add(m_writer->getSize() - rightAddress);
    m_writer->add(low);
    m_writer->add(high);
    m_writer->add(0x10 + direction);
}

// The number of a direction in the instructions, by the signs of its coordinates.
int hkMoppDefaultAssembler::getDirectionCode(const hkMoppDirection* direction) const
{
    const hkVector4& normal = direction->m_normal;
    int code;
    if (normal(0) > 0.1f) {
        code = 0;
        if (normal(2) > 0.1f) {
            code = 5;
            if (normal(1) > 0.1f) {
                code = 9;
            } else if (normal(1) < -0.1f) {
                code = 11;
            }
        } else if (normal(2) < -0.1f) {
            code = 6;
            if (normal(1) > 0.1f) {
                code = 10;
            } else if (normal(1) < -0.1f) {
                code = 12;
            }
        } else if (normal(1) > 0.1f) {
            code = 7;
        } else if (normal(1) < -0.1f) {
            code = 8;
        }
    } else if (normal(1) > 0.1f) {
        code = 1;
        if (normal(2) > 0.1f) {
            code = 3;
        } else if (normal(2) < -0.1f) {
            code = 4;
        }
    } else {
        code = 2;
    }
    return code;
}

// A number in whole steps.
static inline int toSteps(double value)
{
    return hkMathBits::truncateToInt(hkMathBits::floor((hkReal)value));
}

// A place along an axis in whole steps from the corner.
static inline int toSteps(double value, const hkVector4& scale, int axis)
{
    hkReal corner = scale(axis);
    hkReal factor = scale(3);
    return toSteps(factor * (value - corner));
}

// The two numbers of a cut: the right part lies above the first one, the left part below the
// second.
void hkMoppDefaultAssembler::findCut(const hkMoppInnerNode* node, const hkMoppState& state,
                                     int& high,
                                     int& low)
{
    const hkVector4& normal = node->m_direction->m_normal;
    int numAxes = 0;
    int numNegative = 0;
    int axis = 0;
    for (int i = 0; i < 3; ++i) {
        hkReal x = normal(i);
        if (x != 0.0f) {
            ++numAxes;
            axis = i;
            if (x < 0.0f) {
                ++numNegative;
            }
        }
    }
    double rightMin = node->m_rightMin;
    double leftMax = node->m_leftMax;
    if (numAxes == 1) {
        int lowStep = toSteps(rightMin, m_scale, axis);
        int highStep = toSteps(leftMax, m_scale, axis);
        int offset = state.m_offsets[axis];
        highStep = (highStep - offset) >> state.m_shift;
        lowStep = (lowStep - offset) >> state.m_shift;
        low = lowStep;
        high = highStep + 1;
        if (low < 0) {
            low = 0;
        }
        return;
    }
    double distance;
    {
        hkVector4 offset;
        hkVector4 corner;
        offset.set((hkReal)state.m_offsets[0], (hkReal)state.m_offsets[1],
                   (hkReal)state.m_offsets[2]);
        corner = m_scale;
        corner.addMul(1.0f / m_scale(3), offset);
        distance = corner(0) * normal(0) + (corner(1) * normal(1) + corner(2) * normal(2));
    }
    double invStep = 1.0 / (1 << state.m_shift);
    // FAKEMATCH: an inline function that takes the two numbers by reference, as it seems.
    double& lowEnd = rightMin;
    double& highEnd = leftMax;
    lowEnd = (lowEnd - distance) * m_scale(3) * invStep;
    highEnd = (highEnd - distance) * m_scale(3) * invStep;
    // Back from the unit vector to the sum of the coordinates, and that to the range of a byte.
    double length = 1.0;
    double factor = 1.0;
    if (numAxes == 2) {
        length = 1.4142135623730951f;
        factor = 0.5;
    } else if (numAxes == 3) {
        length = 1.7320508075688772f;
        factor = 0.33333333333333333;
    }
    lowEnd *= length;
    highEnd *= length;
    if (numNegative) {
        double bias = numNegative * 255;
        lowEnd += bias;
        highEnd += bias;
    }
    int lowStep = toSteps(factor * lowEnd);
    int highStep = toSteps(factor * highEnd);
    low = lowStep;
    high = highStep + 1;
}
