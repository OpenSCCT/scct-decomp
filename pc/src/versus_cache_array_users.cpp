// versus_cache_array_users.cpp -- an ordinary caller for the string array destructor, linked in
// as context. Never a unit of its own.
class FString;
template<class T> class TArray {
public:
    ~TArray();
    void *Data;
    int ArrayNum;
    int ArrayMax;
};

void DestroyStrings(TArray<FString> *Strings)
{
    Strings->~TArray();
}
