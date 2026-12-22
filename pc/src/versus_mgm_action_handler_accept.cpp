// versus_mgm_action_handler_accept.cpp -- shows a Magma action handler to a visitor

class MgmActionHandler;

// Only the slot this file calls is named. The others are declared for its place in the table.
class MgmVisitor {
public:
    virtual ~MgmVisitor();
    virtual void VisitorSlot1();
    virtual void VisitorSlot2();
    virtual void VisitorSlot3();
    virtual void VisitorSlot4();
    virtual void VisitorSlot5();
    virtual void VisitorSlot6();
    virtual void VisitorSlot7();
    virtual void VisitorSlot8();
    virtual void VisitorSlot9();
    virtual void VisitorSlot10();
    virtual void VisitorSlot11();
    virtual void VisitorSlot12();
    virtual void VisitorSlot13();
    virtual void VisitorSlot14();
    virtual void VisitorSlot15();
    virtual void VisitorSlot16();
    virtual void VisitorSlot17();
    virtual void VisitorSlot18();
    virtual void VisitorSlot19();
    virtual void VisitorSlot20();
    virtual void VisitorSlot21();
    virtual void VisitorSlot22();
    virtual void VisitorSlot23();
    virtual void VisitorSlot24();
    virtual void VisitorSlot25();
    virtual void VisitorSlot26();
    virtual void VisitorSlot27();
    virtual void VisitorSlot28();
    virtual void VisitorSlot29();
    virtual void VisitorSlot30();
    virtual void VisitorSlot31();
    virtual void VisitorSlot32();
    virtual void VisitorSlot33();
    virtual void VisitorSlot34();
    virtual void VisitActionHandler(MgmActionHandler *Handler);
};

class MgmReferenceCounted {
public:
    virtual ~MgmReferenceCounted();

    int References;
    unsigned char bActive;
};

class MgmInterface {
public:
    virtual ~MgmInterface();
    virtual void Accept(MgmVisitor *Visitor);
};

// Runs a list of actions for each event. The rest of it is in versus_mgm_timeline_objects.cpp.
class MgmActionHandler : public MgmReferenceCounted, public MgmInterface {
public:
    virtual void Accept(MgmVisitor *Visitor);
};

// MgmActionHandler::Accept
void MgmActionHandler::Accept(MgmVisitor *Visitor)
{
    Visitor->VisitActionHandler(this);
}
