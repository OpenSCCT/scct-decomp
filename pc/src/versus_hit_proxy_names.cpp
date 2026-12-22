// versus_hit_proxy_names.cpp -- what the actor and the surface hit proxies call themselves
//
// The names are the constants that IsA of the same class compares with.

typedef unsigned short TCHAR;

extern const TCHAR HActor_Name[];       // L"HActor"
extern const TCHAR HBspSurf_Name[];     // L"HBspSurf"

struct HHitProxy {
    virtual const TCHAR *GetName() const;
};

struct HActor : public HHitProxy {
    virtual const TCHAR *GetName() const;
};

struct HBspSurf : public HHitProxy {
    virtual const TCHAR *GetName() const;
};

// 0x117ee0: HActor::GetName
const TCHAR *HActor::GetName() const
{
    return HActor_Name;
}

// 0x150810: HBspSurf::GetName
const TCHAR *HBspSurf::GetName() const
{
    return HBspSurf_Name;
}
