// versus_text_users.cpp -- ordinary callers of the string's destructors
//
// Compiled without /GL. Retail destroys strings from ordinary code too, which leaves the object in
// ecx where unwind code passes it.
class FArray {
public:
    ~FArray();
};

template<class T> class TArray : public FArray {
public:
    ~TArray();
};

class FString : public TArray<unsigned short> {
public:
    ~FString();
};

void DestroyString(FString *Text) { Text->~FString(); }
void DestroyText(TArray<unsigned short> *Text) { Text->~TArray(); }
