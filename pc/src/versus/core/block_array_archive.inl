// block_array_archive.inl -- arrays of plain records, which an archive reads and writes in one block
template<class T> __forceinline FArchive &SerializeBlock(FArchive &Ar, TArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(T), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.FArray::Realloc(sizeof(T));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(T));
    return Ar;
}
