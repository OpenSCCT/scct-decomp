/* versus_atl_string_reallocate.cpp -- ATL string manager: grows a string block
   The classes are the ones of versus_atl_string_manager.cpp, without the nil string. */

struct IAtlMemMgr {
    virtual void *Allocate(unsigned int size) = 0;
    virtual void Free(void *block) = 0;
    virtual void *Reallocate(void *block, unsigned int size) = 0;
};

/* Header in front of the characters of every string. */
struct CStringData {
    void *pStringMgr;
    int nDataLength;
    int nAllocLength;
    long nRefs;
};

struct IAtlStringMgr {
    virtual CStringData *Allocate(int length, int charSize) = 0;
    virtual void Free(CStringData *data) = 0;
    virtual CStringData *Reallocate(CStringData *data, int length, int charSize) = 0;
};

class CAtlStringMgr : public IAtlStringMgr {
public:
    virtual CStringData *Reallocate(CStringData *data, int length, int charSize);

private:
    IAtlMemMgr *MemoryManager;
};

/* CAtlStringMgr::Reallocate -- rounds the length up as Allocate does */
CStringData *CAtlStringMgr::Reallocate(CStringData *data, int length, int charSize)
{
    length = (length + 1 + 7) & ~7;
    CStringData *grown = static_cast<CStringData *>(
        MemoryManager->Reallocate(data, sizeof(CStringData) + length * charSize));
    if (!grown)
        return 0;
    grown->nAllocLength = length - 1;
    return grown;
}
