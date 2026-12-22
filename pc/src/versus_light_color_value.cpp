// versus_light_color_value.cpp -- setting a light's colour in a property window
#include "versus_light_color.h"

// FTreeItem::SetValue: a colour given to a light's colour item becomes the hue, saturation and
// brightness of its children.
void FTreeItem::SetValue(const TCHAR *Value)
{
    if (GetCaption() == L"LightColor") {
        FString Text(Value);
        INT Position = Text.InStr(L"R=");
        INT Red = Position != -1 ? appAtoi(*Text.Mid(Position + 2)) : 255;
        Position = Text.InStr(L"G=");
        INT Green = Position != -1 ? appAtoi(*Text.Mid(Position + 2)) : 255;
        Position = Text.InStr(L"B=");
        INT Blue = Position != -1 ? appAtoi(*Text.Mid(Position + 2)) : 255;
        FVector HSV = RGBToHSV(FVector(Red, Green, Blue));
        for (INT i = 0; i < Children.Num(); i++) {
            FTreeItem *Child = Children(i);
            if (Child->GetCaption() == L"LightHue")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.X));
            if (Child->GetCaption() == L"LightSaturation")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.Z));
            if (Child->GetCaption() == L"LightBrightness")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.Y));
        }
        Redraw();
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SetValue(FTreeItem *Item, const TCHAR *Value)
{
    Escape(&GMalloc);
    Item->FTreeItem::SetValue(Value);
}
