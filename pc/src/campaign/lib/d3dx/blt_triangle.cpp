// blt_triangle.cpp -- D3DX 9: the triangle filter between two pictures of any sizes
//
// The name CD3DXBlt is that of the library's own object. The other names are invented. PixelWeight
// and TriangleEntry are those of blt.cpp.
#include "blt.h"
#include "d3dx_error.h"
#include "surface_api.h"

#include <string.h>

// PixelWeight: the share that a pixel has in one pixel of the result.
struct PixelWeight {
    UINT index;
    FLOAT weight;
};

// TriangleEntry: where one pixel goes. The entries follow each other, each as long as it says.
struct TriangleEntry {
    UINT bytes;
    PixelWeight weights[1];
};

BYTE *BuildTriangleFilter(UINT source, UINT dest, BOOL wrap);

// CLAMP: a value held between two bounds.
#define CLAMP(value, low, high) ((low) > (value) ? (low) : (value) < (high) ? (value) : (high))

// NextEntry: the entry behind this one.
inline TriangleEntry *NextEntry(TriangleEntry *entry)
{
    return (TriangleEntry *)((BYTE *)entry + entry->bytes);
}

// ColorRow: a row or a slice of the result while pixels are added to it.
struct ColorRow {
    D3DXCOLOR *colors;
    ColorRow *next;
    UINT users;

    ColorRow() : colors(0), next(0), users(0) {}
    // ~ColorRow: gives back the colours of the row. The name is invented.
    ~ColorRow() { delete[] colors; }
};

// CD3DXBlt::CopyTriangle3D: spreads each pixel of a volume over all the pixels of the result that
// it touches, with a whole slice at a time. The name is invented.
HRESULT CD3DXBlt::CopyTriangle3D()
{
    HRESULT hr;
    BYTE *filterX;
    BYTE *filterY = 0;
    BYTE *filterZ = 0;
    ColorRow *slices = 0;
    ColorRow *free = 0;
    D3DXCOLOR *source = 0;
    D3DXCOLOR *dest = 0;
    PixelWeight *weightX, *weightY, *weightZ;
    TriangleEntry *entryX, *entryY, *entryZ;
    TriangleEntry *nextX, *nextY, *nextZ;
    TriangleEntry *endX, *endY, *endZ;
    BOOL wrapX, wrapY, wrapZ;
    UINT sourceZ;

    wrapX = !(m_filter & D3DX_FILTER_MIRROR_U);
    wrapY = !(m_filter & D3DX_FILTER_MIRROR_V);
    wrapZ = !(m_filter & D3DX_FILTER_MIRROR_W);
    if ((filterX = BuildTriangleFilter(m_source->m_width, m_dest->m_width, wrapX)) == 0
        || (filterY = BuildTriangleFilter(m_source->m_height, m_dest->m_height, wrapY)) == 0
        || (filterZ = BuildTriangleFilter(m_source->m_depth, m_dest->m_depth, wrapZ)) == 0) {
        goto failed;
    }

    endX = (TriangleEntry *)(filterX + *(UINT *)filterX);
    endY = (TriangleEntry *)(filterY + *(UINT *)filterY);
    endZ = (TriangleEntry *)(filterZ + *(UINT *)filterZ);

    if ((slices = new ColorRow[m_dest->m_depth]) == 0
        || (source = new D3DXCOLOR[m_source->m_width]) == 0) {
        goto outOfMemory;
    }

    entryZ = (TriangleEntry *)(filterZ + 4);
    while (entryZ < endZ) {
        nextZ = NextEntry(entryZ);
        for (weightZ = entryZ->weights; weightZ < (PixelWeight *)nextZ; weightZ++) {
            slices[weightZ->index].users++;
        }
        entryZ = nextZ;
    }

    sourceZ = 0;
    entryZ = (TriangleEntry *)(filterZ + 4);
    while (entryZ < endZ) {
        nextZ = NextEntry(entryZ);
        for (weightZ = entryZ->weights; weightZ < (PixelWeight *)nextZ; weightZ++) {
            ColorRow *slice = &slices[weightZ->index];
            if (!slice->colors) {
                if (free) {
                    slice->colors = free->colors;
                    free->colors = 0;
                    free = free->next;
                } else {
                    slice->colors = new D3DXCOLOR[m_dest->m_width * m_dest->m_height];
                    if (!slice->colors) {
                        goto outOfMemory;
                    }
                }
                memset(slice->colors, 0, m_dest->m_width * m_dest->m_height * sizeof(D3DXCOLOR));
            }
        }

        UINT sourceY = 0;
        for (entryY = (TriangleEntry *)(filterY + 4); entryY < endY;) {
            nextY = NextEntry(entryY);

            m_source->Decode(sourceY, sourceZ, source);
            D3DXCOLOR *color = source;
            for (entryX = (TriangleEntry *)(filterX + 4); entryX < endX;) {
                nextX = NextEntry(entryX);
                for (weightZ = entryZ->weights; weightZ < (PixelWeight *)nextZ; weightZ++) {
                    for (weightY = entryY->weights; weightY < (PixelWeight *)nextY; weightY++) {
                        D3DXCOLOR *colors = slices[weightZ->index].colors
                                          + m_dest->m_width * weightY->index;
                        for (weightX = entryX->weights; weightX < (PixelWeight *)nextX; weightX++) {
                            FLOAT weight = weightX->weight * weightY->weight
                                         * weightZ->weight;
                            colors[weightX->index].r += color->r * weight;
                            colors[weightX->index].g += color->g * weight;
                            colors[weightX->index].b += color->b * weight;
                            colors[weightX->index].a += color->a * weight;
                        }
                    }
                }
                color++;
                entryX = nextX;
            }
            sourceY++;
            entryY = nextY;
        }

        for (weightZ = entryZ->weights; weightZ < (PixelWeight *)nextZ; weightZ++) {
            ColorRow *slice = &slices[weightZ->index];
            if (--slice->users == 0) {
                for (UINT y = 0; y < m_dest->m_height; y++) {
                    D3DXCOLOR *colors = slice->colors + m_dest->m_width * y;
                    switch (m_source->m_channels) {
                    case 1:
                        for (UINT x = 0; x < m_dest->m_width; x++) {
                            colors[x].r = CLAMP(colors[x].r, 0.0f, 1.0f);
                            colors[x].g = CLAMP(colors[x].g, 0.0f, 1.0f);
                            colors[x].b = CLAMP(colors[x].b, 0.0f, 1.0f);
                            colors[x].a = CLAMP(colors[x].a, 0.0f, 1.0f);
                        }
                        break;
                    case 2:
                        for (UINT x = 0; x < m_dest->m_width; x++) {
                            colors[x].r = CLAMP(colors[x].r, -1.0f, 1.0f);
                            colors[x].g = CLAMP(colors[x].g, -1.0f, 1.0f);
                            colors[x].b = CLAMP(colors[x].b, -1.0f, 1.0f);
                            colors[x].a = CLAMP(colors[x].a, 0.0f, 1.0f);
                        }
                        break;
                    case 3:
                        for (UINT x = 0; x < m_dest->m_width; x++) {
                            colors[x].r = CLAMP(colors[x].r, -1.0f, 1.0f);
                            colors[x].g = CLAMP(colors[x].g, -1.0f, 1.0f);
                            colors[x].b = CLAMP(colors[x].b, -1.0f, 1.0f);
                            colors[x].a = CLAMP(colors[x].a, -1.0f, 1.0f);
                        }
                        break;
                    }
                    m_dest->Encode(y, weightZ->index,
                                   slice->colors + m_dest->m_width * y);
                }
                slice->next = free;
                free = slice;
            }
        }
        sourceZ++;
        entryZ = nextZ;
    }
    hr = S_OK;
    goto done;

outOfMemory:
    hr = E_OUTOFMEMORY;
    goto done;

failed:
    hr = E_FAIL;

done:
    delete[] slices;
    delete[] filterZ;
    delete[] filterY;
    delete[] filterX;
    delete[] source;
    delete[] dest;
    return hr;
}

// CD3DXBlt::CopyTriangle2D: spreads each pixel over all the pixels of the result that it touches.
// The name is invented.
HRESULT CD3DXBlt::CopyTriangle2D()
{
    HRESULT hr;
    BYTE *filterX;
    BYTE *filterY = 0;
    ColorRow *rows = 0;
    ColorRow *free = 0;
    D3DXCOLOR *source = 0;
    D3DXCOLOR *dest = 0;

    if (m_dest->m_depth != 1 || m_source->m_depth != 1) {
        return E_FAIL;
    }

    PixelWeight *weightY;
    BOOL wrapX = !(m_filter & D3DX_FILTER_MIRROR_U);
    BOOL wrapY = !(m_filter & D3DX_FILTER_MIRROR_V);
    if ((filterX = BuildTriangleFilter(m_source->m_width, m_dest->m_width, wrapX)) != 0
        && (filterY = BuildTriangleFilter(m_source->m_height, m_dest->m_height, wrapY)) != 0) {
        TriangleEntry *endX = (TriangleEntry *)(filterX + *(UINT *)filterX);
        TriangleEntry *endY = (TriangleEntry *)(filterY + *(UINT *)filterY);

        if ((rows = new ColorRow[m_dest->m_height]) != 0
            && (source = new D3DXCOLOR[m_source->m_width]) != 0) {
            TriangleEntry *entryY = (TriangleEntry *)(filterY + 4);
            while (entryY < endY) {
                TriangleEntry *nextY = NextEntry(entryY);
                for (weightY = entryY->weights; weightY < (PixelWeight *)nextY; weightY++) {
                    rows[weightY->index].users++;
                }
                entryY = nextY;
            }

            UINT sourceY = 0;
            entryY = (TriangleEntry *)(filterY + 4);
            while (entryY < endY) {
                TriangleEntry *nextY = NextEntry(entryY);
                for (weightY = entryY->weights; weightY < (PixelWeight *)nextY; weightY++) {
                    ColorRow *row = &rows[weightY->index];
                    if (!row->colors) {
                        if (free) {
                            row->colors = free->colors;
                            free->colors = 0;
                            free = free->next;
                        } else {
                            row->colors = new D3DXCOLOR[m_dest->m_width];
                            if (!row->colors) {
                                hr = E_OUTOFMEMORY;
                                goto done;
                            }
                        }
                        memset(row->colors, 0, m_dest->m_width * sizeof(D3DXCOLOR));
                    }
                }

                m_source->Decode(sourceY, 0, source);
                D3DXCOLOR *color = source;
                for (TriangleEntry *entryX = (TriangleEntry *)(filterX + 4); entryX < endX;) {
                    TriangleEntry *nextX = NextEntry(entryX);
                    for (weightY = entryY->weights; weightY < (PixelWeight *)nextY; weightY++) {
                        D3DXCOLOR *colors = rows[weightY->index].colors;
                        for (PixelWeight *weightX = entryX->weights; weightX < (PixelWeight *)nextX;
                             weightX++) {
                            FLOAT weight = weightX->weight * weightY->weight;
                            colors[weightX->index].r += color->r * weight;
                            colors[weightX->index].g += color->g * weight;
                            colors[weightX->index].b += color->b * weight;
                            colors[weightX->index].a += color->a * weight;
                        }
                    }
                    color++;
                    entryX = nextX;
                }

                for (weightY = entryY->weights; weightY < (PixelWeight *)nextY; weightY++) {
                    ColorRow *row = &rows[weightY->index];
                    if (--row->users == 0) {
                        UINT x;
                        switch (m_source->m_channels) {
                        case 1:
                            for (x = 0; x < m_dest->m_width; x++) {
                                row->colors[x].r = CLAMP(row->colors[x].r, 0.0f, 1.0f);
                                row->colors[x].g = CLAMP(row->colors[x].g, 0.0f, 1.0f);
                                row->colors[x].b = CLAMP(row->colors[x].b, 0.0f, 1.0f);
                                row->colors[x].a = CLAMP(row->colors[x].a, 0.0f, 1.0f);
                            }
                            break;
                        case 2:
                            for (x = 0; x < m_dest->m_width; x++) {
                                row->colors[x].r = CLAMP(row->colors[x].r, -1.0f, 1.0f);
                                row->colors[x].g = CLAMP(row->colors[x].g, -1.0f, 1.0f);
                                row->colors[x].b = CLAMP(row->colors[x].b, -1.0f, 1.0f);
                                row->colors[x].a = CLAMP(row->colors[x].a, 0.0f, 1.0f);
                            }
                            break;
                        case 3:
                            for (x = 0; x < m_dest->m_width; x++) {
                                row->colors[x].r = CLAMP(row->colors[x].r, -1.0f, 1.0f);
                                row->colors[x].g = CLAMP(row->colors[x].g, -1.0f, 1.0f);
                                row->colors[x].b = CLAMP(row->colors[x].b, -1.0f, 1.0f);
                                row->colors[x].a = CLAMP(row->colors[x].a, -1.0f, 1.0f);
                            }
                            break;
                        }
                        m_dest->Encode(weightY->index, 0, row->colors);
                        row->next = free;
                        free = row;
                    }
                }
                sourceY++;
                entryY = nextY;
            }
            hr = S_OK;
        } else {
            hr = E_OUTOFMEMORY;
        }
    } else {
        hr = E_FAIL;
    }

done:
    delete[] rows;
    delete[] filterY;
    delete[] filterX;
    delete[] source;
    delete[] dest;
    return hr;
}
