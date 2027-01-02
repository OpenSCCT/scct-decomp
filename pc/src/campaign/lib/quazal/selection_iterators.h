// selection_iterators.h -- goes through the duplicated objects of a class, from SelectionIteratorTemplate.h
// VIEW: the same classes as selection.h, to be joined with it. Here the constructors choose the class themselves, which
// keeps them out of line as in the original.
#ifndef CAMPAIGN_QUAZAL_SELECTION_ITERATORS_H
#define CAMPAIGN_QUAZAL_SELECTION_ITERATORS_H

#include "duplicated_object.h"
#include "object_filter.h"

namespace Quazal {

class ObjectTable;

// A text names SelectionIteratorTemplate.h; the other names are invented.
class SelectionIterator : public RootObject {
public:
    enum { COPIES = 1 };

    SelectionIterator(ObjectSet *objects, ObjectFilter *filter);                        // 0x61c40

    // ~SelectionIterator -- gives the filter back.
    ~SelectionIterator()
    {
        SetFilter(0);
        m_current = DOHandle(0);
    }

    void First();                                                                       // 0x61ad0
    void SetFilter(ObjectFilter *filter);                                               // 0x487c80
    void Advance(bool stay);                                                            // 0x61b50
    unsigned int Count();                                                               // 0x487d50

    // Start -- goes to the first object. The name is invented.
    void Start()
    {
        if (m_pObjects == 0) {
            m_current = DOHandle(0);
            return;
        }
        First();
        Advance(true);
    }

    // Start -- goes to the first object, or to the first one in the store. The name is invented.
    void Start(bool onlyStored)
    {
        m_bOnlyStored = onlyStored;
        Start();
    }

    bool IsAccepted();                                                                  // 0x487d00: invented name
    bool GoTo(DOHandle handle);                                                         // 0x487da0: invented name
    static ObjectSet *SelectObjects(bool masters, bool copies);                         // 0x487e50: invented name

    // SetObjects -- chooses the objects to go through. The name is invented.
    void SetObjects(ObjectSet *objects)
    {
        m_pObjects = objects;
        if (m_pObjects == 0) {
            m_current = DOHandle(0);
        }
    }

    bool IsAtEnd() const
    {
        bool atEnd = m_current.GetHandle() == DOHandle(0);
        return atEnd;
    }

    const DOHandle &GetHandle() const { return m_current.GetHandle(); }

    // GetObject -- the object at which the iterator stands. The name is invented.
    DuplicatedObject *GetObject() const
    {
        if (IsAtEnd()) {
            SignalError(0, 0, 0xa0000007, 0);
            return 0;
        }
        return m_current.Get();
    }

protected:
    ObjectSet *m_pObjects;          // +0x00
    DORef m_current;                // +0x04
    ObjectFilter *m_pFilter;        // +0x10
    DOHandle m_lowest;              // +0x14: the range of numbers that the filter can accept
    DOHandle m_highest;             // +0x18
    bool m_bOnlyStored;             // +0x1c
    unsigned int unk_20;            // +0x20
};

// The folder of the text that __FILE__ gives in a template of this header. Programs outside the library set another.
#ifndef QUAZAL_OBJDUP_FOLDER
#define QUAZAL_OBJDUP_FOLDER L"..\\ObjDup/"
#endif

// Goes through the objects of one class and the classes below it. The names are invented.
template<class T, class C> class SelectionIteratorOf : public SelectionIterator {
public:
    // Goes through the objects whose master is this station or, with COPIES, through the others.
    SelectionIteratorOf(unsigned int kind) : SelectionIterator(0, 0)
    {
        if (kind == COPIES) {
            SetObjects(SelectObjects(false, true));
        } else {
            SetObjects(SelectObjects(true, false));
        }
        ChooseClass();
        Start();
    }
    SelectionIteratorOf() : SelectionIterator(0, 0)
    {
        SetObjects(SelectObjects(true, true));
        ChooseClass();
        Start();
    }
    ~SelectionIteratorOf() {}

    // ChooseClass -- leaves out the objects of other classes. The name is invented.
    void ChooseClass()
    {
        ObjectFilter *filter = new (QUAZAL_OBJDUP_FOLDER L"SelectionIteratorTemplate.h", 0x80) KindFilter(C::s_id);
        SetFilter(filter);
        filter->ReleaseReference();
    }

    // GetObject -- the object at which the iterator stands. The name is invented.
    T *GetObject() const { return (T *)SelectionIterator::GetObject(); }
};

class RootDO;
class RootDOClass;
class Station;
class StationClass;

typedef SelectionIteratorOf<Station, StationClass> StationIterator;                     // 0x47f4c0
typedef SelectionIteratorOf<DuplicatedObject, RootDOClass> ObjectIterator;              // 0x485a70, 0x481b40

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SELECTION_ITERATORS_H
