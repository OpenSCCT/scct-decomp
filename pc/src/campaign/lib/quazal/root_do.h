// root_do.h -- the class that all duplicated objects derive from, from RootDODDL.cpp
#ifndef CAMPAIGN_QUAZAL_ROOT_DO_H
#define CAMPAIGN_QUAZAL_ROOT_DO_H

#include "do_class.h"
#include "object_operation.h"

namespace Quazal {

// The part of RootDO that is made from its definition. The names are invented.
class RootDOData : public DuplicatedObject {
public:
    RootDOData();                                                                       // 0x4a0de0
    virtual ~RootDOData() {}                                                            // slot 0: 0x4a0e10
    virtual void OnOperation(Operation *operation, int phase);                          // slot 6: 0x4a0960

    void WriteDataSets(Message *message, void *context);                                // 0x4a0940
    void ReadDataSets(Message *message);                                                // 0x4a0950
    bool Update(DataSet *dataSet, const unsigned __int64 &time);                                    // 0x4a0970
    bool Read(Message *message, unsigned char id);                                      // 0x4a09a0
    bool Forget(DataSet *dataSet, void *context);                                       // 0x4a0990

    static DuplicatedObject *Create(unsigned int flags);                                // 0x4a0890
    static DuplicatedObject *Create(DOHandle handle);                                   // 0x4a08b0
    static DuplicatedObject *Create(DORequest *request);                                // 0x4a08d0
    static DOHandle GetNewHandle();                                                     // 0x4a0910
    static void unk_nothing();                                                          // 0x4a0930

    void SendAddDuplicaLocation(DOHandle station, DOHandle sender, bool known, DOHandle location);      // 0x4a09b0
    void ForwardAddDuplicaLocation(DOHandle station, DOHandle sender, bool known, DOHandle location);   // 0x4a0a20
    void DispatchAddDuplicaLocation(Message *message);                                  // 0x4a0a90
    void SendDeleteDuplica(DOHandle station);                                           // 0x4a0b20
    void ForwardDeleteDuplica(DOHandle station);                                        // 0x4a0b70
    void DispatchDeleteDuplica(Message *message);                                       // 0x4a0bc0
    void SendRemoveFromCachedDuplicationSet(DOHandle station);                          // 0x4a0c00
    void ForwardRemoveFromCachedDuplicationSet(DOHandle station);                       // 0x4a0c50
    void DispatchRemoveFromCachedDuplicationSet(Message *message);                      // 0x4a0ca0

    bool AddDuplicaLocation(DOHandle station, DOHandle sender, bool known, DOHandle location);          // 0x4a2810
    void DeleteDuplica(DOHandle station);                                               // 0x4a2750
};

// RootDODDL.cpp names the class. The members' names are invented.
class RootDO : public RootDOData {
public:
    RootDO();                                                                           // 0x4a2720
    ~RootDO();                                                                          // 0x4a2740
};

// The name is invented.
class RootDOClass : public DOClassOf<RootDOData, DOClass> {
public:
    RootDOClass(unsigned int id);                                                       // 0x4a0d00
    virtual void AddDataSets(int remove);                                               // slot 2: 0x4a0840
    virtual DuplicatedObject *Create();                                                 // slot 3: 0x4a0780
    virtual void Delete(DuplicatedObject *object);                                      // slot 4: 0x4a07a0
    virtual bool unk_slot_5(DuplicatedObject *object);                                  // slot 5: 0x4a07d0
    virtual bool unk_slot_6(DuplicatedObject *object, int value);                       // slot 6: 0x4a07e0
    virtual void Trace(DuplicatedObject *object, unsigned int flags);                        // slot 7: 0x4a0800
    virtual bool IsA(unsigned int classId);                                             // slot 15: 0x4a0820
    virtual const wchar_t *GetName();                                                   // slot 16: 0x4a07c0
    // slot 17: 0x4a0850
    virtual bool DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member, String *text);
    virtual bool DispatchMessage(DuplicatedObject *object, unsigned short method, Message *message);    // slot 18
    virtual bool DispatchCall(CallMethodOperation *operation);                          // slot 19: 0x4a0860
    virtual bool DispatchResult(RMCContext *context);                                   // slot 20: 0x4a0870
    virtual void unk_slot_22(int a, int b, int c);                                      // slot 22: 0x4a0880

    static void Register(unsigned int id);                                              // 0x4a0e40

    static unsigned int s_id;       // 0x1131b154

private:
    unsigned short m_addDuplicaLocation;                // +0x18: number of the method
    unsigned short m_deleteDuplica;                     // +0x1a: number of the method
    unsigned short m_removeFromCachedDuplicationSet;    // +0x1c: number of the method
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ROOT_DO_H
