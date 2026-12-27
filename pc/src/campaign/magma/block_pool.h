// block_pool.h -- blocks of memory that a package reserves for its objects
//
// The reader of a package knows from the file how many objects of each class follow. It reserves
// one block for all of them, and new takes the objects from it one after the other. The names are
// invented.
#ifndef CAMPAIGN_MAGMA_BLOCK_POOL_H
#define CAMPAIGN_MAGMA_BLOCK_POOL_H

#include "allocator.h"
#include <vector>

namespace magma {

// The blocks of one class. An object goes back to the last block, which is freed with its last
// object.
template <class T>
class BlockPool {
public:
    struct Block {
        char *first, *next;
        unsigned int count, capacity;
    };

    BlockPool() : enabled(false) {}

    void SetEnabled(bool value) { enabled = value; }
    void Reserve(unsigned int count, const wchar_t *tag)
    {
        if (count > 0) {
            Block block;
            block.first = (char *)Malloc(count * sizeof(T), tag);
            block.next = block.first;
            block.count = 0;
            block.capacity = count;
            blocks.push_back(block);
            enabled = true;
        }
    }

    void *Allocate()
    {
        Block &block = blocks.back();
        ++block.count;
        char *memory = block.next;
        block.next = memory + sizeof(T);
        return memory;
    }

    bool Contains(void *pointer) const
    {
        if (blocks.empty())
            return false;
        const Block &block = blocks.back();
        return pointer >= block.first && pointer < block.next;
    }

    void Drop(void *pointer)
    {
        if (pointer) {
            Block &block = blocks.back();
            if (--block.count == 0) {
                Free(blocks.back().first);
                blocks.pop_back();
            }
        }
    }

    std::vector<Block, Allocator<Block> > blocks;
    bool enabled;
};

} // namespace magma

// The allocation of a class that lives in such blocks. The source of the class defines the pool.
#define DECLARE_MAGMA_POOL(Class) \
    static void *operator new(size_t bytes) \
    { \
        return pool.enabled ? pool.Allocate() : magma::Malloc(bytes, 0); \
    } \
    static void operator delete(void *pointer) \
    { \
        if (pool.Contains(pointer)) \
            pool.Drop(pointer); \
        else \
            magma::Free(pointer); \
    } \
    static magma::BlockPool<Class> pool;

#endif // CAMPAIGN_MAGMA_BLOCK_POOL_H
