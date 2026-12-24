// child.cpp -- the elements of an area and their timelines
#include "children.h"
#include "contents.h"
#include "render_state.h"
#include <algorithm>

namespace magma {

// Child::Child
Child::Child(Content *inContent)
    : content(inContent), keys(0), drawHandlers(0), currentKey(0), maskMode(0), visible(true)
{
}

// Child::Accept
void Child::Accept(Visitor &visitor)
{
    visitor.VisitChild(*this);
}

// Child::FindKey gives the last key that is not later than a time.
int Child::FindKey(unsigned int milliseconds, int millisecondsPerFrame) const
{
    if (!keys)
        return NoKey;
    int found = NoKey;
    for (unsigned int i = 0; i < keys->size(); ++i) {
        if ((unsigned int)((*keys)[i]->GetFrame() * millisecondsPerFrame) > milliseconds)
            return i - 1;
        found = i;
    }
    return found;
}

// Child::GetKeyAtFrame
TimedKey *Child::GetKeyAtFrame(int frame) const
{
    for (int i = 0; i < GetKeyCount(); ++i) {
        TimedKey *key = (*keys)[i];
        if (key->GetFrame() == frame)
            return key;
    }
    return 0;
}

// Child::EvaluateTime brings the content's keyframe to a time and runs the actions of a key that was reached.
void Child::EvaluateTime(int milliseconds, int millisecondsPerFrame, bool update)
{
    if (keys) {
        const int previousKey = currentKey;
        currentKey = FindKey(milliseconds, millisecondsPerFrame);
        if (currentKey != NoKey) {
            if (currentKey != keys->size() - 1 && (*keys)[currentKey + 1]->GetInterpolation()) {
                Blend blend;
                int fromTime = (*keys)[currentKey]->GetFrame() * millisecondsPerFrame;
                int toTime = (*keys)[currentKey + 1]->GetFrame() * millisecondsPerFrame;
                blend.from = (*keys)[currentKey]->value;
                blend.to = (*keys)[currentKey + 1]->value;
                blend.duration = toTime - fromTime;
                blend.elapsed = milliseconds - fromTime;
                blend.mode = (*keys)[currentKey + 1]->GetInterpolation();
                content->keyframe->Interpolate(blend);
            } else {
                content->keyframe->CopyFrom(*(*keys)[currentKey]->value);
            }
            if (previousKey != currentKey && update) {
                TimedKey *key = (*keys)[currentKey];
                for (int i = 0; i < key->GetActionCount(); ++i)
                    key->GetAction(i)->Execute();
            }
        }
    }
}

// Child::SetTime
void Child::SetTime(int milliseconds, int millisecondsPerFrame, bool update)
{
    EvaluateTime(milliseconds, millisecondsPerFrame, update);
    content->SetTime(milliseconds);
}

// Child::Tick
void Child::Tick(int milliseconds, int elapsed, int millisecondsPerFrame, bool update)
{
    EvaluateTime(milliseconds, millisecondsPerFrame, update);
    content->Tick(milliseconds, elapsed);
}

// Child::Draw
void Child::Draw()
{
    if (visible && currentKey != NoKey) {
        renderState->SetMode(maskMode);
        if (drawHandlers) {
            DrawHandlerVector::reverse_iterator it;
            for (it = drawHandlers->rbegin(); it != drawHandlers->rend(); ++it) {
                if ((*it)->Draw(this))
                    break;
            }
        }
        content->Draw();
    }
}

// Child::ReserveKeys
void Child::ReserveKeys(int count)
{
    if (count > 0) {
        if (!keys)
            keys = new TimedKeyVector;
        keys->reserve(count);
    }
}

// Child::RemoveKey
TimedKey *Child::RemoveKey(TimedKey *key)
{
    if (!keys)
        return 0;
    TimedKeyVector::iterator it = std::find(keys->begin(), keys->end(), key);
    if (it != keys->end()) {
        keys->erase(it);
        if (keys->empty()) {
            delete keys;
            keys = 0;
        }
        return key;
    }
    return 0;
}

// Child::AddKey keeps the keys in the order of their frames.
void Child::AddKey(TimedKey *key)
{
    if (keys) {
        TimedKeyVector::iterator it = keys->begin();
        while (it != keys->end() && (*it)->GetFrame() <= key->GetFrame())
            ++it;
        keys->insert(it, 1, key);
    } else {
        keys = new TimedKeyVector;
        keys->push_back(key);
    }
}

// Child::PushDrawHandler
void Child::PushDrawHandler(DrawHandlerReference handler)
{
    if (!drawHandlers)
        drawHandlers = new DrawHandlerVector;
    drawHandlers->push_back(handler);
}

// Child::PopDrawHandler
DrawHandlerReference Child::PopDrawHandler()
{
    DrawHandlerReference handler;
    if (drawHandlers) {
        handler = drawHandlers->back();
        drawHandlers->pop_back();
        if (drawHandlers->empty()) {
            delete drawHandlers;
            drawHandlers = 0;
        }
    }
    return handler;
}

// Child::ClearDrawHandlers
void Child::ClearDrawHandlers()
{
    if (drawHandlers) {
        delete drawHandlers;
        drawHandlers = 0;
    }
}

// Child::~Child
Child::~Child()
{
    delete content;
    if (keys) {
        for (TimedKeyVector::iterator it = keys->begin(); it != keys->end(); ++it)
            delete *it;
        delete keys;
    }
    delete drawHandlers;
}

} // namespace magma
