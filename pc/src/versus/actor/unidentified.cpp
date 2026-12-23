// unidentified.cpp

class UMaterial;

class AActor
{
public:
    UMaterial *GetSkin(int Index);

private:
    unsigned char unk_00[0x240];    // not read by this function
    UMaterial **Skins;
    int NumSkins;
};

class AEmitter
{
public:
    void MarkEmittersForDeletion();

private:
    unsigned char unk_00[0x360];    // not read by this function
    unsigned int EmitterFlags;
};

// AActor::GetSkin
UMaterial *AActor::GetSkin(int Index)
{
    if ( Index < NumSkins )
    {
        return Skins[Index];
    }
    return 0;
}

// AEmitter::MarkEmittersForDeletion
void AEmitter::MarkEmittersForDeletion()
{
    EmitterFlags |= 4;
}
