// theme.cpp -- a playing theme and the order of its parts

#include "theme.h"

// Theme::operator new
void *Theme::operator new(size_t size)
{
    return SND_fn_pvMallocSnd(size);
}

// Theme::operator delete
void Theme::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// Theme::GetIndex: the place of the part that plays
unsigned long Theme::GetIndex()
{
    return index;
}

// Theme::GetTime: the length of the parts that have ended
long Theme::GetTime()
{
    return time;
}

// Theme::SetActive: marks the theme the renderer plays
void Theme::SetActive(int new_active)
{
    active = new_active;
}

// Theme::SetTime
void Theme::SetTime(long new_time)
{
    time = new_time;
}

// Theme::GetStart: the part to start with
unsigned long Theme::GetStart()
{
    return start;
}

// Theme::IsRunning: whether parts are left to play
int Theme::IsRunning()
{
    return time != THEME_ENDED;
}

// Theme::SetStart
void Theme::SetStart(unsigned long new_start)
{
    start = new_start;
}

// Theme::GetTransition: the part that leads to the next theme
ThemePart *Theme::GetTransition()
{
    return transition;
}

// Theme::GetLinkMode: how the next theme follows
int Theme::GetLinkMode()
{
    return resource->link_mode;
}

// Theme::GetResource
Holder<ThemeResource *> Theme::GetResource()
{
    return resource;
}

// Theme::End: no parts are left to play
void Theme::End()
{
    active = 0;
    time = THEME_ENDED;
}

// Theme::PartEnded: goes on to the next part and keeps the time
void Theme::PartEnded(ThemePart *part)
{
    index++;
    if (index >= parts.GetCount()) {
        index = 0;
    }
    if (part == SoundList<ThemePart *>::GetAt(parts.GetLast())) {
        if (resource->loop_count == 0) {
            if (resource->loop_start) {
                Position loop_position = parts.FindIndex(resource->loop_start);
                index = resource->loop_start;
                time = 0;
                Position position = parts.GetFirst();
                while (position && position != loop_position) {
                    ThemePart *earlier = SoundList<ThemePart *>::GetNext(position);
                    time += GetResourceLength(*earlier->GetResource());
                }
            } else {
                time = 0;
            }
        } else if (transition) {
            time += GetResourceLength(*part->GetResource());
        } else {
            time = THEME_ENDED;
        }
    } else if (part == transition) {
        time = THEME_ENDED;
    } else {
        time += GetResourceLength(*part->GetResource());
    }
}

// Theme::SetIndex
void Theme::SetIndex(unsigned long new_index)
{
    index = new_index < parts.GetCount() ? new_index : 0;
}

// Theme::GetFirstPart
ThemePart *Theme::GetFirstPart()
{
    return SoundList<ThemePart *>::GetAt(parts.GetFirst());
}

// Theme::GetPartAfter: the part that follows, or the start of the loop
ThemePart *Theme::GetPartAfter(ThemePart *part)
{
    Position position = parts.Find(part);
    if (!position) {
        return 0;
    }
    SoundList<ThemePart *>::GetNext(position);
    if (!position) {
        if (!resource->loop_count) {
            position = parts.FindIndex(resource->loop_start);
            if (position) {
                return SoundList<ThemePart *>::GetAt(position);
            }
        }
        return 0;
    }
    return SoundList<ThemePart *>::GetAt(position);
}

// Theme::Theme: lists the parts in the order they are played
Theme::Theme(ThemeResource *new_resource)
{
    ThemePartEntry *last = 0;

    time = 0;
    transition = 0;
    unk_18 = 0;
    resource = new_resource;
    active = 0;
    index = 0;
    start = LAST_INDEX;
    unsigned long loops = 0;
    int loop_found = 0;
    do {
        ThemePartEntry *entry = new_resource->parts;
        for (long i = 0; i < new_resource->part_count; i++, entry++) {
            if (new_resource->loop_start == i) {
                loop_found = 1;
            }
            if (loop_found && new_resource->loop_start > i) {
                continue;
            }
            if (!entry->resource->bIsLoaded) {
                continue;
            }
            if (!entry->random_start) {
                parts.AddLast(new ThemePart(*entry));
            } else if (!entry->random_end) {
                long group_size = 1;
                for (long j = 0; j < entry->repeat; j++) {
                    ThemePartEntry *member = entry;
                    parts.AddLast(new ThemePart(*member));
                    do {
                        member++;
                        parts.AddLast(new ThemePart(*member));
                        group_size++;
                    } while (!member->random_end);
                    last = member;
                }
                i += group_size - 1;
                entry = last;
            } else {
                for (long j = 0; j < entry->repeat; j++) {
                    parts.AddLast(new ThemePart(*entry));
                }
            }
        }
        loops++;
    } while (loops < new_resource->loop_count && new_resource->loop_count);
    if (new_resource->transition) {
        transition = new ThemePart(new_resource->transition->resource);
    }
}

// Theme::~Theme: deletes the parts that no other theme owns
Theme::~Theme()
{
    while (parts.GetCount()) {
        delete parts.RemoveFirst();
    }
    delete transition;
}

// Theme::GetPartAt: finds a part by its place and adds up the length of those before it
ThemePart *Theme::GetPartAt(unsigned long new_index, long *time_before)
{
    ThemePart *part = GetFirstPart();

    *time_before = 0;
    if (new_index >= parts.GetCount()) {
        new_index = 0;
    }
    for (unsigned long i = 0; i < new_index && part; i++) {
        *time_before += GetResourceLength(*part->GetResource());
        part = GetPartAfter(part);
    }
    if (!part) {
        *time_before = 0;
        return GetFirstPart();
    }
    return part;
}
