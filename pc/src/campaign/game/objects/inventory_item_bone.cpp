// inventory_item_bone.cpp -- AEInventoryItem: the bone an item hung on before the present one
// The names are those of the virtual functions of AActor that these methods replace.

#include "inventory_item.h"

// AEInventoryItem::GetPrevAttachTag (0x2f6140) -- the former bone, its share in the present place, and how fast that
// share goes down.
void AEInventoryItem::GetPrevAttachTag(FName &PrevAttachName, FLOAT &PrevAttachAlpha, FLOAT &Speed)
{
    PrevAttachName = PrevAttachmentBone;
    PrevAttachAlpha = PrevAttachmentAlpha;
    Speed = 3.0f;
}

// AEInventoryItem::BackupAttachBone (0x2f6180) -- keeps the present bone before the item changes to another one.
void AEInventoryItem::BackupAttachBone()
{
    PrevAttachmentBone = AttachmentBone;
    PrevAttachmentAlpha = 1.0f;
}
