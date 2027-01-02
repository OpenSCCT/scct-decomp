// shader_sort.cpp -- the D3DX 9 shader compiler: puts indices of instructions or values in order
//
// The name of the function is invented.
#include "shader_program.h"

// Sorts indices in place with a heap: first every inner node sinks to its place, then the largest
// index goes to the end again and again.
void HeapSort(CodeComparison compare, unsigned int *indices, unsigned int count,
    const CCodeTables *tables)
{
    if (count > 1) {
        unsigned int root = count / 2;
        while (root > 0) {
            unsigned int parent = --root;
            unsigned int value = indices[parent];
            for (unsigned int child = 2 * parent + 1; child < count; child = 2 * parent + 1) {
                unsigned int best = indices[child];
                if (child + 1 < count) {
                    unsigned int other = indices[child + 1];
                    if (compare(other, best, tables) > 0) {
                        child++;
                        best = other;
                    }
                }
                if (compare(best, value, tables) <= 0) {
                    break;
                }
                indices[parent] = indices[child];
                parent = child;
            }
            indices[parent] = value;
        }
        while (--count > 0) {
            unsigned int value = indices[count];
            indices[count] = indices[0];
            unsigned int parent = 0;
            for (unsigned int child = 2 * parent + 1; child < count; child = 2 * parent + 1) {
                unsigned int best = indices[child];
                if (child + 1 < count) {
                    unsigned int other = indices[child + 1];
                    if (compare(other, best, tables) > 0) {
                        child++;
                        best = other;
                    }
                }
                if (compare(best, value, tables) <= 0) {
                    break;
                }
                indices[parent] = indices[child];
                parent = child;
            }
            indices[parent] = value;
        }
    }
}
