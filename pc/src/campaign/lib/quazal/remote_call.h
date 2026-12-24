// remote_call.h -- calls of methods of duplicated objects on other stations
#ifndef CAMPAIGN_QUAZAL_REMOTE_CALL_H
#define CAMPAIGN_QUAZAL_REMOTE_CALL_H

#include <vector>

#include "duplicated_object.h"
#include "quazal_string.h"
#include "result.h"

namespace Quazal {

// MethodIDGenerator.cpp and a log line name the class.
class MethodIDGenerator {
public:
    static unsigned short GetID(String name);                                           // 0x4a3740
    static unsigned short AddMethod(String name);                                       // 0x4a4220: invented name
};

// operator<< -- appends the number of an object. The operator is what the callers need.
inline Message &operator<<(Message &message, const DOHandle &handle)
{
    return message << handle.GetValue();
}

// The call of a method that has arrived. Its own text gives the name; the members' names are invented.
class CallMethodOperation : public Operation {
public:
    // GetTarget -- the object whose method is called. The name is invented.
    DuplicatedObject *GetTarget();                                                      // 0x4a2350
    Message *GetParameters();                                                           // 0x4a2360: invented name
    Message *MakeReply();                                                               // 0x4a24a0: invented name

    // GetMethod -- the number of the method. The name is invented.
    unsigned short GetMethod() const { return m_method; }

private:
    unsigned int unk_4[3];
    DuplicatedObject *m_pTarget;    // +0x10
    unsigned int unk_14[7];
    unsigned short m_us30;          // +0x30
    unsigned short m_method;        // +0x32
    Message *m_pParameters;         // +0x34
    Message *m_pReply;              // +0x38
    unsigned int m_flags;           // +0x3c
    Result m_result;                // +0x40
};

// RMCContext.cpp names the class. The members' names are invented.
class RMCContext {
public:
    RMCContext(DOHandle target, unsigned int flags);                                    // 0x49cc40
    virtual ~RMCContext();                                                              // 0x49c6d0

    void AddResult(void *result);                                                       // 0x49cca0
    bool Begin(DOHandle target, unsigned short method);                                 // 0x49ccd0
    void *GetResult(unsigned int index);                                                // 0x49c5a0
    Message *GetReply();                                                                // 0x49bed0
    Message *GetParameters();                                                           // 0x4a2950
    bool Send();                                                                        // 0x4a2bd0

    // GetMethod -- the number of the method. The name is invented.
    unsigned short GetMethod() const { return m_method; }

private:
    unsigned char unk_4[0x6c];
    DORef m_target;                 // +0x70
    unsigned char unk_7c[0x20];
    Message *m_pParameters;         // +0x9c
    unsigned short m_method;        // +0xa0
    std::vector<void *, MemAllocator<void *> > m_results;   // +0xa4
    unsigned int unk_b4;
    void *m_pUnusedResult;          // +0xb8
    Message *m_pReply;              // +0xbc
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_REMOTE_CALL_H
