// small_leaf_functions.cpp -- a virtual function of UStaticMesh that no header declares yet
//
// Every class, function and member name here is an invented placeholder. The function stands in
// slot 16 of the table UStaticMesh installs.

struct UnkElement_109caff0
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_109caff0
{
public:
    unsigned char unk_0[0xdc];
    UnkElement_109caff0* unk_dc;
    int unk_e0;

    void Unk_109caff0();
};

// UnkType_109caff0::Unk_109caff0: copies unk_4 to unk_8 in the first element where they differ.
void UnkType_109caff0::Unk_109caff0()
{
    int Index;
    UnkElement_109caff0* Element;

    for (Index = 0; Index < unk_e0; Index++) {
        Element = &unk_dc[Index];
        if (Element->unk_4 != Element->unk_8) {
            Element->unk_8 = Element->unk_4;
            return;
        }
    }
}
