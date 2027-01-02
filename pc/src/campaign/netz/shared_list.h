// shared_list.h -- a list that a data set shares with the other stations change by change
#ifndef CAMPAIGN_NETZ_SHARED_LIST_H
#define CAMPAIGN_NETZ_SHARED_LIST_H

#include "../lib/quazal/data_set_operations.h"
#include "../lib/quazal/list.h"
#include "../lib/quazal/quazal_string.h"

namespace Quazal {

Message &operator<<(Message &message, const String &text);                      // 0x4a44e0

// What has been done to a list. The values are those of the messages, the names are invented.
enum ListChangeKind {
    LIST_TOUCH_BACK = 4,
    LIST_TOUCH_FRONT = 5,
    LIST_PUSH_FRONT = 7,
    LIST_PUSH_BACK = 8,
    LIST_POP_FRONT = 9,
    LIST_POP_BACK = 10,
    LIST_INSERT = 11,
    LIST_INSERT_COUNT = 12,
    LIST_NOTHING = 13,
    LIST_REMOVE = 14,
    LIST_CLEAR = 15,
    LIST_SET = 16
};

// One change of a list. The names are invented.
template<class T> struct ListChange {
    ListChange()
    {
        m_kind = 0;
        m_index = 0;
        m_count = 0;
    }

    ListChange(unsigned char kind, unsigned int index, const T &value, unsigned int count)
    {
        m_kind = kind;
        m_index = index;
        m_count = count;
        m_value = value;
    }

    ListChange(const ListChange<T> &other)
    {
        m_kind = other.m_kind;
        m_index = other.m_index;
        m_value = other.m_value;
        m_count = other.m_count;
    }

    void Read(Message *message);
    void Write(Message *message);
    unsigned int GetIndex() { return m_index; }
    unsigned int GetCount() { return m_count; }

    unsigned char m_kind;            // +0x00: a ListChangeKind
    unsigned int m_index;            // +0x04
    T m_value;                  // +0x08
    unsigned int m_count;            // +0x0c
};

// A list whose changes are sent instead of its content. The names are invented.
template<class T> class SharedListBase {
public:
    SharedListBase() : m_bComplete(true), m_touch(0) {}
    virtual ~SharedListBase()                                                   // slot 0
    {
        while (m_changes.size()) {
            m_changes.pop_front();
        }
    }
    virtual void unk_slot_1() {}                                                // slot 1
    virtual bool Apply() { return true; }                                       // slot 2
    virtual List<ListChange<T> > *GetChanges() { return &m_changes; }                // slot 3
    virtual bool IsCompleteShorter() { return false; }                          // slot 4
    virtual void WriteAll(Message *) {}                                         // slot 5
    virtual void ReadAll(Message *) {}                                          // slot 6
    virtual void WriteChanges(Message *message);                                // slot 7
    virtual bool LogTouch() { return true; }                                    // slot 8
    virtual void ReadChanges(Message *message);                                 // slot 9
    virtual void Write(Message *message, bool bComplete);                       // slot 10
    virtual void Read(Message *message);                                        // slot 11

    // MarkTouched -- remembers that the value at a place has been handed out to be written
    void MarkTouched(int index)
    {
        m_index = index;
        m_touch = LIST_SET;
    }

    // AddChange -- remembers a change, the newest one stands in front
    bool AddChange(ListChange<T> change)
    {
        m_changes.push_front(change);
        return true;
    }

    List<ListChange<T> > m_changes;      // +0x04
    bool m_bComplete;                // +0x14: the changes can be sent alone
    unsigned char m_touch;           // +0x15: which value has been handed out to be written
    int m_index;                     // +0x18: its place
};

template<class T> class SharedList;

// A place in a shared list that knows its number. The names are invented.
template<class T> class SharedListCursor {
public:
    void Attach(SharedList<T> *owner);

    void Rewind()
    {
        m_index = 0;
        m_current = m_list->begin();
    }

    bool Previous();
    bool Next();
    bool GoTo(int index);
    int UpdateIndex();
    T &Touch();

    // Move -- goes some places further
    void Move(int count)
    {
        for (int i = 0; i < count; i++) {
            Next();
        }
    }

    void Move(unsigned int count)
    {
        for (unsigned int i = 0; i < count; i++) {
            Next();
        }
    }

    typename List<T>::iterator m_current; // +0x00
    SharedList<T> *m_owner;         // +0x04
    List<T> *m_list;            // +0x08
    int m_index;                     // +0x0c
};

// A list of texts whose changes are sent. The names are invented.
template<class T> class SharedList : public SharedListBase<T> {
public:
    SharedList()
    {
        m_cursor.Attach(this);
        m_cursor3c.Attach(this);
        m_cursor4c.Attach(this);
    }
    virtual bool Apply();                                                       // slot 2
    virtual bool IsCompleteShorter() { return m_texts.size() <= m_changes.size(); } // slot 4
    virtual void WriteAll(Message *message);                                    // slot 5
    virtual void ReadAll(Message *message);                                     // slot 6
    virtual bool LogTouch();                                                    // slot 8
    virtual bool IsEqual(const SharedList<T> &other);                          // slot 12
    virtual bool unk_slot_13() { return true; }                                 // slot 13

    bool LogSet(unsigned int index, const T &value);
    bool Remove(int index);
    bool Set(int index, const T &value);
    bool Insert(int index, const T &value);
    bool InsertCount(int index, unsigned int count, const T &value);

    List<T> m_texts;            // +0x1c
    SharedListCursor<T> m_cursor;       // +0x2c
    SharedListCursor<T> m_cursor3c;     // +0x3c
    SharedListCursor<T> m_cursor4c;     // +0x4c
};

// ListChange::Read -- takes a change from a message. The name is invented.
template<class T>
void ListChange<T>::Read(Message *message)
{
    *message >> m_kind;
    *message >> m_index;
    *message >> m_value;
    *message >> m_count;
}

// ListChange::Write -- appends a change to a message. The name is invented.
template<class T>
void ListChange<T>::Write(Message *message)
{
    *message << m_kind;
    *message << m_index;
    *message << m_value;
    *message << m_count;
}

// SharedListBase::Read -- takes the changes or the whole content from a message. The name is invented.
template<class T>
void SharedListBase<T>::Read(Message *message)
{
    unsigned char kind = 0;

    message->Extract(&kind, 1);
    switch (kind) {
    case 0:
        ReadChanges(message);
        Apply();
        break;
    case 1:
        ReadAll(message);
        break;
    }
}

// SharedListBase::Write -- appends the changes or the whole content to a message. The name is invented.
template<class T>
void SharedListBase<T>::Write(Message *message, bool bComplete)
{
    if (IsCompleteShorter() || bComplete) {
        m_bComplete = false;
    }
    if (m_bComplete) {
        LogTouch();
        *message << (unsigned char)0;
        WriteChanges(message);
    } else {
        *message << (unsigned char)1;
        WriteAll(message);
        m_changes.clear();
    }
    if (!bComplete) {
        m_touch = 0;
        m_bComplete = true;
    } else {
        m_touch = 0;
        m_index = -1;
    }
}

// SharedListBase::ReadChanges -- takes the changes from a message. The name is invented.
template<class T>
void SharedListBase<T>::ReadChanges(Message *message)
{
    ListChange<T> change;
    unsigned int count = 0;

    message->Extract(&count, 1);
    m_changes.clear();
    while (count > 0) {
        change.Read(message);
        m_changes.push_front(change);
        count--;
    }
}

// SharedListBase::WriteChanges -- appends the changes to a message, the oldest one first. The name is invented.
template<class T>
void SharedListBase<T>::WriteChanges(Message *message)
{
    List<ListChange<T> > changes(m_changes);

    *message << m_changes.size();
    while (m_changes.size()) {
        m_changes.back().Write(message);
        m_changes.pop_back();
    }
}

// SharedListCursor::Attach -- stands at the first text of a list. The name is invented.
template<class T>
void SharedListCursor<T>::Attach(SharedList<T> *owner)
{
    m_owner = owner;
    m_list = &owner->m_texts;
    Rewind();
}

// SharedList::IsEqual -- whether two lists have the same texts. The name is invented.
template<class T>
bool SharedList<T>::IsEqual(const SharedList<T> &other)
{
    return m_texts == other.m_texts;
}

// SharedList::ReadAll -- takes the texts from a message. The name is invented.
template<class T>
void SharedList<T>::ReadAll(Message *message)
{
    unsigned int count = 0;
    T text;

    m_texts.clear();
    message->Extract(&count, 1);
    while (count > 0) {
        *message >> text;
        m_texts.push_front(text);
        count--;
    }
}

// SharedList::WriteAll -- appends the texts to a message, the last one first. The name is invented.
template<class T>
void SharedList<T>::WriteAll(Message *message)
{
    List<T> texts(m_texts);

    *message << texts.size();
    while (texts.size()) {
        *message << texts.back();
        texts.pop_back();
    }
}

// SharedList::LogTouch -- remembers the text that was handed out to be written. The name is invented.
template<class T>
bool SharedList<T>::LogTouch()
{
    bool bDone = true;

    switch (m_touch) {
    case LIST_SET:
        m_cursor.GoTo(m_index);
        bDone = LogSet(m_index, m_cursor.Touch());
        m_touch = 0;
        m_index = -1;
        break;
    case LIST_TOUCH_FRONT:
        bDone = LogSet(0, m_texts.front());
        m_touch = 0;
        m_index = -1;
        break;
    case LIST_TOUCH_BACK: {
        unsigned int last = m_texts.size() - 1;
        bDone = LogSet(last, m_texts.back());
        m_touch = 0;
        m_index = -1;
        break;
    }
    }
    return bDone;
}

// SharedListCursor::Touch -- the text to be written, which has to be sent afterwards. The name is invented.
template<class T>
T &SharedListCursor<T>::Touch()
{
    int index = UpdateIndex();

    m_owner->MarkTouched(index);
    return *m_current;
}

// SharedListCursor::UpdateIndex -- counts the texts in front of the place. The name is invented.
template<class T>
int SharedListCursor<T>::UpdateIndex()
{
    int count = 0;

    while (m_current != m_list->begin()) {
        Previous();
        count++;
    }
    Move(count);
    m_index = count;
    return count;
}

// SharedListCursor::Previous -- goes one text back. The name is invented.
template<class T>
bool SharedListCursor<T>::Previous()
{
    if (m_current != m_list->begin()) {
        --m_current;
        m_index--;
        return true;
    }
    m_index = -1;
    return true;
}

// SharedListCursor::Next -- goes one text further. The name is invented.
template<class T>
bool SharedListCursor<T>::Next()
{
    if (m_current != m_list->end()) {
        ++m_current;
        m_index++;
        return true;
    }
    m_index = -1;
    return true;
}

// SharedListCursor::GoTo -- goes to the text with a number. The name is invented.
template<class T>
bool SharedListCursor<T>::GoTo(int index)
{
    Rewind();
    int count = index + 1;
    do {
        Next();
        count--;
    } while (count);
    if (index == m_index) {
        return true;
    }
    m_index = -1;
    return false;
}

// SharedList::LogSet -- remembers that a text has a new value. The name is invented.
template<class T>
bool SharedList<T>::LogSet(unsigned int index, const T &value)
{
    ListChange<T> change(LIST_SET, index, value, 1);

    return AddChange(change);
}

// SharedList::Apply -- does all remembered changes. The name is invented.
template<class T>
bool SharedList<T>::Apply()
{
    bool bDone = true;

    while (m_changes.size()) {
        ListChange<T> &change = m_changes.back();
        switch (change.m_kind) {
        case LIST_PUSH_FRONT:
            m_texts.push_front(change.m_value);
            break;
        case LIST_PUSH_BACK:
            m_texts.push_back(change.m_value);
            break;
        case LIST_POP_FRONT:
            m_texts.pop_front();
            break;
        case LIST_POP_BACK:
            m_texts.pop_back();
            break;
        case LIST_INSERT:
            bDone = Insert(change.GetIndex(), change.m_value);
            break;
        case LIST_INSERT_COUNT:
            bDone = InsertCount(change.GetIndex(), change.GetCount(), change.m_value);
            break;
        case LIST_NOTHING:
            break;
        case LIST_REMOVE:
            bDone = Remove(change.GetIndex());
            break;
        case LIST_CLEAR:
            m_texts.clear();
            break;
        case LIST_SET:
            bDone = Set(change.GetIndex(), change.m_value);
            break;
        default:
            return false;
        }
        m_changes.pop_back();
    }
    return bDone;
}

// SharedList::Remove -- takes a text out. The name is invented.
template<class T>
bool SharedList<T>::Remove(int index)
{
    m_cursor.Rewind();
    m_cursor.Move(index);
    m_texts.erase(m_cursor.m_current);
    m_cursor.m_index = -1;
    return true;
}

// SharedList::Set -- gives a text a new value. The name is invented.
template<class T>
bool SharedList<T>::Set(int index, const T &value)
{
    m_cursor.Rewind();
    m_cursor.Move(index);
    *m_cursor.m_current = value;
    return true;
}

// SharedList::Insert -- puts a text in front of another one. The name is invented.
template<class T>
bool SharedList<T>::Insert(int index, const T &value)
{
    m_cursor.Rewind();
    m_cursor.Move(index - 1);
    m_texts.insert(m_cursor.m_current, value);
    return true;
}

// SharedList::InsertCount -- puts a text in several times. The name is invented.
template<class T>
bool SharedList<T>::InsertCount(int index, unsigned int count, const T &value)
{
    m_cursor.Rewind();
    m_cursor.Move(index - count);
    m_texts.insert(m_cursor.m_current, count, value);
    m_cursor.m_index = -1;
    return true;
}

} // namespace Quazal

#endif // CAMPAIGN_NETZ_SHARED_LIST_H
