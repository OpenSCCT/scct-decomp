// versus_property_item_focus_users.cpp -- ordinary callers of what FPropertyItem::OnItemSetFocus
// calls, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold a function to the
// ordinary member convention when everything else is generated at link time.

class UClass;

class UObject {
public:
    unsigned long IsA(const UClass *Base) const;
};

class FName {
public:
    int Index;
};

class FArray {
public:
    void *Data;
    int ArrayNum;
    int ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    ~TArray();
};

void UseFocusCallees(const UObject *Object, const UClass *Base, TArray<FName> *Names)
{
    if (Object->IsA(Base))
        Names->~TArray<FName>();
}
