// versus_upackage_link.cpp -- UPackage::UPackage, linked in as context
//
// Its caller passes `this` in eax, as link-time code generation chose. The function is a unit of
// versus_object_create_package.cpp; noinline stands for the callers this link does not have.
class UObject {
public:
    virtual ~UObject();

    unsigned char unk_4[0x24];
};

class UPackage : public UObject {
public:
    unsigned char unk_28[8];
    void *DllHandle;

    UPackage();
};

// UPackage::UPackage
__declspec(noinline) UPackage::UPackage() : DllHandle(0) {}
