FString::~FString()
{
    ArrayNum = 0;
    if (Data)
    {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}
