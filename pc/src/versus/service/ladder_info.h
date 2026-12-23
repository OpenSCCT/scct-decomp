// ladder_info.h -- one row of a ladder (Versus)
#ifndef VERSUS_SERVICE_LADDER_INFO_H
#define VERSUS_SERVICE_LADDER_INFO_H

// The includer brings FString.

// Core.Object.GsLadderInfo; the member names are the script's.
struct FGsLadderInfo {
    FString Gamertag;                       // 0x00
    INT     NbMatch;                        // 0x0c
    INT     NbVictory;
    INT     TimePlayed;
    INT     XPPenalty;
    INT     XP;
    INT     Rank;                           // 0x20
    INT     WinRatio;
    INT     Level;
    INT     Spy_NbMatch;                    // 0x2c
    INT     Spy_NbVictory;
    INT     Spy_TimePlayed;
    INT     Spy_XPPenalty;
    INT     Spy_XP;
    INT     Spy_Rank;
    INT     Spy_WinRatio;
    INT     Spy_Level;
    INT     Sen_NbMatch;                    // 0x4c
    INT     Sen_NbVictory;
    INT     Sen_TimePlayed;
    INT     Sen_XPPenalty;
    INT     Sen_XP;
    INT     Sen_Rank;
    INT     Sen_WinRatio;
    INT     Sen_Level;
};

#endif
