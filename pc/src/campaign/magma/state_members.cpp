// state_members.cpp -- small members of the render state and the keyframes that the program keeps a copy of
//
// The program holds these members on their own although every user has them in line. The functions named
// Emit... are not the program's: they only make the compiler write the members out. The names are invented.
#include "areas.h"
#include "render_state.h"

namespace magma {

// FAKEMATCH: PositionKeyframe::PositionKeyframe, the copy constructor the compiler makes. Some source of the
// program refers to it without having it in line. An array member does that here.
struct KeyframePair {
    PositionKeyframe keys[2];
};
KeyframePair *EmitPositionKeyframeCopy(void *place, const KeyframePair &source)
{
    return ::new (place) KeyframePair(source);
}

// FAKEMATCH: LinearColor::LinearColor, LinearColor::operator*=, RenderState::PushColor, RenderState::MultiplyColor and
// RenderState::PopColor, members of render_state.h that the real source also had in line.
#pragma inline_depth(0)
void EmitRenderStateMembers(RenderState &state, LinearColor &scale, Color color)
{
    state.PushColor();
    scale *= LinearColor(color);
    state.MultiplyColor(scale);
    state.PopColor();
}

// FAKEMATCH: Object::Object and Keyframe::Keyframe, the copy constructors the compiler makes for the bases of a
// position keyframe.
#pragma inline_depth(1)
PositionKeyframe *EmitKeyframeCopy(void *place, const PositionKeyframe &source)
{
    return ::new (place) PositionKeyframe(source);
}
#pragma inline_depth()

} // namespace magma
