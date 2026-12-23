// esb_patch_edited.cpp -- an ESBPatchActor builds its cloth again when its shape changed
#include "esb_classes.h"

// AESBPatchActor::VirtualSlot16, after a property was edited
void AESBPatchActor::PostEditChange()
{
    if (nbU != prevNbU || nbV != prevNbV || ULength != prevUlength || VLength != prevVlength
        || FixedTopLeft != prevTopLeftFixed || FixedTopRight != prevTopRightFixed
        || FixedBottomLeft != prevBottomLeftFixed || FixedBottomRight != prevBottomRightFixed
        || FixedTop != prevTopFixed || FixedBottom != prevBottomFixed
        || FixedLeft != prevLeftFixed || FixedRight != prevRightFixed) {
        Build(L"BUILD");
        prevNbU = nbU;
        prevNbV = nbV;
        prevUlength = ULength;
        prevVlength = VLength;
        prevTopLeftFixed = FixedTopLeft;
        prevTopRightFixed = FixedTopRight;
        prevBottomLeftFixed = FixedBottomLeft;
        prevBottomRightFixed = FixedBottomRight;
        prevTopFixed = FixedTop;
        prevBottomFixed = FixedBottom;
        prevLeftFixed = FixedLeft;
        prevRightFixed = FixedRight;
    }
    AActor::PostEditChange();
    if (!SoftBody)
        Build(L"BUILD");
    SoftBody->InitFromOwner();
}
