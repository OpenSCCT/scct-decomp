// promotion_referee_definition.h -- the part of PromotionReferee that its definition gives
#ifndef CAMPAIGN_PROMOTION_REFEREE_DEFINITION_H
#define CAMPAIGN_PROMOTION_REFEREE_DEFINITION_H

#include "remote_call.h"
#include "root_do.h"

namespace Quazal {

// The part of PromotionReferee that is made from its definition. The name is invented.
class PromotionRefereeData : public RootDO {
public:
    PromotionRefereeData();
    virtual ~PromotionRefereeData() {}
    virtual bool IsWellKnown() const { return true; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return true; }
    virtual bool unk_slot_14() { return false; }

    static DuplicatedObject *Create(unsigned int flags);
    static DuplicatedObject *Create(DOHandle handle);
    static DuplicatedObject *Create(DORequest *request);
    static DOHandle GetNewHandle();
    static void unk_nothing();

    void WriteDataSets(Message *message, void *context);
    void ReadDataSets(Message *message);
    bool Update(DataSet *dataSet, const unsigned __int64 &time);
    bool Read(Message *message, unsigned char id);
    bool Forget(DataSet *dataSet, void *context);

    bool CallConfirmElection(RMCContext *context, const DOHandle &group,
        const DOHandle &candidate, const DOHandle &elector);
    void DispatchConfirmElection(CallMethodOperation *operation);
    static void ReadConfirmElection(RMCContext *context);
    void ConfirmElection(DOHandle group, DOHandle candidate, DOHandle elector);

    bool CallDeclinePromotion(RMCContext *context, const DOHandle &group,
        const DOHandle &candidate);
    void DispatchDeclinePromotion(CallMethodOperation *operation);
    static void ReadDeclinePromotion(RMCContext *context);
    void DeclinePromotion(DOHandle group, DOHandle candidate);

    bool CallElectNewMaster(RMCContext *context, const DOHandle &group, const DOHandle &candidate,
        const unsigned char &reason, const DOHandle &elector, const unsigned char &round,
        const unsigned short &load, DOHandle *master, unsigned char *answer);
    void DispatchElectNewMaster(CallMethodOperation *operation);
    static void ReadElectNewMaster(RMCContext *context);
    void ElectNewMaster(DOHandle group, DOHandle candidate, unsigned char reason,
        DOHandle elector, unsigned char round, unsigned short load, DOHandle *master,
        unsigned char *answer);

};

// The strings of the library name the class.
class PromotionReferee : public PromotionRefereeData {
public:
    PromotionReferee();
    virtual ~PromotionReferee();

    // ForgetStation -- all referees drop a station that has gone. The name is invented.
    static void ForgetStation(DOHandle station);                                        // 0x4a53a0

private:
    unsigned int unk_44[3];
};

// The name is invented.
class PromotionRefereeClass : public DOClassOf<PromotionRefereeData, RootDOClass> {
public:
    PromotionRefereeClass(unsigned int id);
    virtual void AddDataSets(int remove);
    virtual DuplicatedObject *Create();
    virtual void Delete(DuplicatedObject *object);
    virtual bool unk_slot_5(DuplicatedObject *object);
    virtual bool unk_slot_6(DuplicatedObject *object, int value);
    virtual void Trace(DuplicatedObject *object, unsigned int flags);
    virtual bool IsA(unsigned int classId);
    virtual const wchar_t *GetName();
    virtual bool DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member,
        String *text);
    virtual bool DispatchMessage(DuplicatedObject *object, unsigned short method, Message *message);
    virtual bool DispatchCall(CallMethodOperation *operation);
    virtual bool DispatchResult(RMCContext *context);
    virtual void unk_slot_22(int a, int b, int c);

    static void Register(unsigned int id);

    static unsigned int s_id;

private:
    unsigned short m_confirmElection;               // number of the method
    unsigned short m_declinePromotion;              // number of the method
    unsigned short m_electNewMaster;                // number of the method
};

} // namespace Quazal

#endif // CAMPAIGN_PROMOTION_REFEREE_DEFINITION_H
