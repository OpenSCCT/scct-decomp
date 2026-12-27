// stat_graph_line.h -- FStatGraphLine, one measured value of the statistics graph
#ifndef VERSUS_ENGINE_STAT_GRAPH_LINE_H
#define VERSUS_ENGINE_STAT_GRAPH_LINE_H

struct FStatGraphLine {
    UBOOL         bHideLine;
    TArray<FLOAT> DataHistory;              // +0x04
    INT           WritePos;                 // +0x10
    FColor        LineColor;
    FString       LineName;                 // +0x18
    FLOAT         YRange[2];                // +0x24
    FLOAT         AutoScale;
    UBOOL         bAutoScale;               // +0x30
};

#endif // VERSUS_ENGINE_STAT_GRAPH_LINE_H
