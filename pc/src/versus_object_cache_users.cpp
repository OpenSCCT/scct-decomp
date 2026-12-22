// versus_object_cache_users.cpp -- ordinary callers for the destructors CacheDrivers unwinds
//
// Compiled without link-time code generation, as other retail objects that destroy strings and
// arrays are, so the destructors keep their ordinary convention.
class FArray {
public:
    ~FArray();
};
template<class T> class TArray : public FArray {
public:
    ~TArray();
};
class FString {
public:
    ~FString();
};
class FInlineString {
public:
    ~FInlineString();
};

// Scaffolding for the link, not part of any unit.
void DestroyTexts(FArray *Array, TArray<unsigned short> *Characters, TArray<FString> *Texts,
                  FInlineString *Text)
{
    Array->~FArray();
    Characters->~TArray();
    Texts->~TArray();
    Text->~FInlineString();
}
void (*GObjectCacheDestroyTexts)(FArray *, TArray<unsigned short> *, TArray<FString> *,
                                 FInlineString *) = &DestroyTexts;
