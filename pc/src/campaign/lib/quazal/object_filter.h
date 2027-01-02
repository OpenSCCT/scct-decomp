// object_filter.h -- chooses among the duplicated objects
#ifndef CAMPAIGN_QUAZAL_OBJECT_FILTER_H
#define CAMPAIGN_QUAZAL_OBJECT_FILTER_H

#include "duplicated_object.h"
#include "reference_counted.h"

namespace Quazal {

// The names of all these classes and of their members are invented.
class ObjectFilter : public ReferenceCounted {
public:
    ObjectFilter();                                                                     // 0x4bd740
    virtual ~ObjectFilter();                                                            // 0x4bd760
    virtual bool AcceptsHandle(DOHandle handle) = 0;                                    // slot 3
    virtual unsigned char Accepts(DuplicatedObject *object) = 0;                                 // slot 4
    virtual DOHandle GetLowest();                                                       // slot 5
    virtual DOHandle GetHighest();                                                      // slot 6
};

// Accepts the objects of one class.
class ClassFilter : public ObjectFilter {
public:
    ClassFilter(unsigned int classId) : m_class(classId) {}
    virtual bool AcceptsHandle(DOHandle handle) { return handle.GetClassId() == m_class; }      // 0x487ff0
    virtual unsigned char Accepts(DuplicatedObject *object) ;                                     // 0x487fd0
    virtual DOHandle GetLowest();                                                       // 0x488010
    virtual DOHandle GetHighest();                                                      // 0x488050

private:
    unsigned int m_class;           // +0x08
};

// Accepts the objects of a class and of the classes below it. Keeps the last answer.
class KindFilter : public ObjectFilter {
public:
    KindFilter(unsigned int classId);                                                   // 0x488090
    virtual bool AcceptsHandle(DOHandle handle);                                        // 0x488120
    virtual unsigned char Accepts(DuplicatedObject *object);                                     // 0x4880f0
    virtual DOHandle GetLowest();                                                       // 0x488150
    virtual DOHandle GetHighest();                                                      // 0x488200

private:
    unsigned int m_lastClass;       // +0x08
    bool m_bLastAnswer;             // +0x0c
    unsigned int m_kind;            // +0x10
};

// Accepts all objects or none.
class ConstantFilter : public ObjectFilter {
public:
    ConstantFilter(bool answer) : m_bAnswer(answer) {}
    virtual bool AcceptsHandle(DOHandle) { return m_bAnswer; }
    virtual unsigned char Accepts(DuplicatedObject *) { return m_bAnswer; }                      // 0x4882d0
    virtual DOHandle GetLowest();                                                       // 0x4882e0
    virtual DOHandle GetHighest();                                                      // 0x488310

private:
    bool m_bAnswer;                 // +0x08
};

// Accepts what one of two filters accepts. Deletes both.
class OrFilter : public ObjectFilter {
public:
    OrFilter(ObjectFilter *first, ObjectFilter *second);                                // 0x488330
    virtual ~OrFilter();                                                                // 0x488360
    virtual bool AcceptsHandle(DOHandle handle);                                        // 0x4883e0
    virtual unsigned char Accepts(DuplicatedObject *object);                                     // 0x4883a0
    virtual DOHandle GetLowest();                                                       // 0x488420
    virtual DOHandle GetHighest();                                                      // 0x488470

private:
    ObjectFilter *m_pFirst;         // +0x08
    ObjectFilter *m_pSecond;        // +0x0c
};

// Accepts what both of two filters accept. Deletes both.
class AndFilter : public ObjectFilter {
public:
    AndFilter(ObjectFilter *first, ObjectFilter *second);                               // 0x4884c0
    virtual ~AndFilter();                                                               // 0x4884f0
    virtual bool AcceptsHandle(DOHandle handle);                                        // 0x488570
    virtual unsigned char Accepts(DuplicatedObject *object);                                     // 0x488530
    virtual DOHandle GetLowest();                                                       // 0x4885b0
    virtual DOHandle GetHighest();                                                      // 0x488600

private:
    ObjectFilter *m_pFirst;         // +0x08
    ObjectFilter *m_pSecond;        // +0x0c
};

// Accepts what another filter does not accept. Deletes it.
class NotFilter : public ObjectFilter {
public:
    NotFilter(ObjectFilter *filter);                                                    // 0x488650
    virtual ~NotFilter();                                                               // 0x488670
    virtual bool AcceptsHandle(DOHandle handle);                                        // 0x4886c0
    virtual unsigned char Accepts(DuplicatedObject *object);                                     // 0x4886a0

private:
    ObjectFilter *m_pFilter;        // +0x08
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_OBJECT_FILTER_H
