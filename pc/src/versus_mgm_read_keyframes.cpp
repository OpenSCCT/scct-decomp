// versus_mgm_read_keyframes.cpp -- fills the keyframes of an element from a menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_file_reader.h"
#include "versus_mgm_reader_objects.h"
#include <stdio.h>
#include <stdlib.h>

// MgmFileReader::ReadKeyframe
void MgmFileReader::ReadKeyframe(MgmKeyframe &Keyframe)
{
    if (Document.FindChildElem("ROTATION"))
        Keyframe.SetRotation((FLOAT)atof(Document.GetChildData().c_str()));
    if (Document.FindChildElem("STATECOLOR")) {
        INT Fourth, Third, Second, First;
        sscanf(Document.GetChildData().c_str(), "%d %d %d %d", &First, &Second, &Third, &Fourth);
        Keyframe.StateColor = MgmColor(Fourth, Third, Second, First);
    }
}

// MgmFileReader::ReadPositionKeyframe
void MgmFileReader::ReadPositionKeyframe(MgmPositionKeyframe &Keyframe)
{
    INT X, Y;
    Document.FindChildElem("POSITION");
    sscanf(Document.GetChildData().c_str(), "%d %d", &X, &Y);
    Keyframe.Position.X = X;
    Keyframe.Position.Y = Y;
    ReadKeyframe(Keyframe);
}

// MgmFileReader::ReadRectKeyframe
void MgmFileReader::ReadRectKeyframe(MgmRectKeyframe &Keyframe)
{
    Document.FindChildElem("LEFT");
    Keyframe.Region.Left = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("RIGHT");
    Keyframe.Region.Right = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("TOP");
    Keyframe.Region.Top = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("BOTTOM");
    Keyframe.Region.Bottom = atoi(Document.GetChildData().c_str());
    ReadKeyframe(Keyframe);
}

// MgmFileReader::ReadImageKeyframe
void MgmFileReader::ReadImageKeyframe(MgmImageKeyframe &Keyframe)
{
    if (Document.FindChildElem("ROTATIONCENTER")) {
        INT X, Y;
        sscanf(Document.GetChildData().c_str(), "%d %d", &X, &Y);
        Keyframe.SetRotationCenter(X, Y);
    }
    if (Document.FindChildElem("TILING")) {
        FLOAT X, Y;
        sscanf(Document.GetChildData().c_str(), "%f %f", &X, &Y);
        Keyframe.Tiling.X = X;
        Keyframe.Tiling.Y = Y;
    }
    if (Document.FindChildElem("OFFSET")) {
        FLOAT X, Y;
        sscanf(Document.GetChildData().c_str(), "%f %f", &X, &Y);
        Keyframe.Offset.X = X;
        Keyframe.Offset.Y = Y;
    }
    for (INT i = 0; i < 4; i++) {
        char Name[32];
        sprintf(Name, "COLOR%d", i + 1);
        if (Document.FindChildElem(Name))
            Keyframe.Color[i] = atoi(Document.GetChildData().c_str());
    }
    ReadRectKeyframe(Keyframe);
}

// MgmFileReader::ReadTextKeyframe
void MgmFileReader::ReadTextKeyframe(MgmTextKeyframe &Keyframe)
{
    INT Fourth, Third, Second, First;
    if (!Document.FindChildElem("TEXTCOLOR"))
        Document.FindChildElem("COLOR");
    sscanf(Document.GetChildData().c_str(), "%d %d %d %d", &First, &Second, &Third, &Fourth);
    Keyframe.TextColor = MgmColor(Fourth, Third, Second, First);
    Document.FindChildElem("SHADOWCOLOR");
    sscanf(Document.GetChildData().c_str(), "%d %d %d %d", &First, &Second, &Third, &Fourth);
    Keyframe.ShadowColor = MgmColor(Fourth, Third, Second, First);
    if (Document.FindChildElem("HEIGHT"))
        Keyframe.SetHeight((FLOAT)atof(Document.GetChildData().c_str()));
    if (Document.FindChildElem("SHADOWOFFSETX"))
        Keyframe.ShadowOffsetX = atoi(Document.GetChildData().c_str());
    if (Document.FindChildElem("SHADOWOFFSETY"))
        Keyframe.ShadowOffsetY = atoi(Document.GetChildData().c_str());
    if (Document.FindChildElem("OFFSETY")) {
        FLOAT OffsetY;
        sscanf(Document.GetChildData().c_str(), "%f", &OffsetY);
        Keyframe.OffsetY = OffsetY;
    }
    if (Document.FindChildElem("LEADING"))
        Keyframe.Leading = atoi(Document.GetChildData().c_str());
    if (Document.FindChildElem("TRACKING"))
        Keyframe.Tracking = atoi(Document.GetChildData().c_str());
    ReadRectKeyframe(Keyframe);
}
