// engine_part_44.h -- the object that UEngine keeps at +0x44; its class is not known
#ifndef VERSUS_ENGINE_ENGINE_PART_44_H
#define VERSUS_ENGINE_ENGINE_PART_44_H

// It sees a key before the menus do.
class UEnginePart_44 : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();           // +0x60
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL InputEvent(INT Key, INT Action, FLOAT Delta);
};

#endif // VERSUS_ENGINE_ENGINE_PART_44_H
