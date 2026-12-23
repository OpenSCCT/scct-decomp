// canvas_font_metrics.h -- UFont as text layout reads it: character sizes and remapping
#ifndef VERSUS_CANVAS_CANVAS_FONT_METRICS_H
#define VERSUS_CANVAS_CANVAS_FONT_METRICS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../object/object.h"
#include "font.h"
#include "character_map_find.h"
#include "font_char_size.h"

class UMaterial;

template <class T> class TFontArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
    const T &operator()(INT Index) const { return Data[Index]; }
};

inline DWORD GetTypeHash(const TCHAR Key) { return Key; }

// The engine's hash map, read only.
template <class TK, class TI> class TFontMap {
public:
    struct TPair {
        INT HashNext;
        TK Key;
        TI Value;
    };

    TFontArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;

    const TI *Find(const TK &Key) const
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }
};

#endif
