// script_members_zone_info.inl -- the script members of Engine.ZoneInfo (0x340 bytes), in memory
// order
    class ASkyZoneInfo *SkyZone;
    class ASkyZoneInfo *ForcedSkyZone;
    FName ZoneTag;
    FString LocationName;
    BITFIELD bDistanceFog : 1;
    BITFIELD bClearToFogColor : 1;
    BITFIELD unk_310_b2 : 30;
    FColor m_RefAmbientColor;
    BYTE AmbientBrightness;
    BYTE AmbientHue;
    BYTE AmbientSaturation;
    BYTE unk_31b[0x1];
    FColor DistanceFogColor;
    FLOAT DistanceFogStart;
    FLOAT DistanceFogEnd;
    FLOAT DistanceFogBlendTime;
    class UI3DL2Listener *ZoneEffect;
    BITFIELD bLonelyZone : 1;
    BITFIELD unk_330_b1 : 31;
    TArray<class AZoneInfo *> ManualExcludes;
