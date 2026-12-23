// versus_mgm_accepts.cpp -- takes each object of a Magma menu file to its method of a visitor

#include "versus_mgm_heap.h"
#include "versus_mgm_files.h"
#include "versus_mgm_contents.h"

// MgmMaterial::Accept
void MgmMaterial::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitMaterial(*this);
}

// MgmFont::Accept
void MgmFont::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitFont(*this);
}

// MgmImage::Accept
void MgmImage::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitImage(*this);
}

// MgmImageKeyframe::Accept
void MgmImageKeyframe::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitImageKeyframe(*this);
}

// MgmArea::Accept
void MgmArea::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitArea(*this);
}

// MgmPackage::Accept
void MgmPackage::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPackage(*this);
}

// MgmPage::Accept
void MgmPage::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPage(*this);
}

// MgmWidget::Accept
void MgmWidget::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitWidget(*this);
}

// MgmList::Accept
void MgmList::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitList(*this);
}

// MgmPositionKeyframe::Accept
void MgmPositionKeyframe::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPositionKeyframe(*this);
}

// MgmRectKeyframe::Accept
void MgmRectKeyframe::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitRectKeyframe(*this);
}

// MgmTextKeyframe::Accept
void MgmTextKeyframe::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitTextKeyframe(*this);
}

// MgmCursor::Accept
void MgmCursor::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitCursor(*this);
}

// MgmTimedKey::Accept
void MgmTimedKey::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitTimedKey(*this);
}

// MgmToggleArea::Accept
void MgmToggleArea::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitToggleArea(*this);
}

// MgmStateArea::Accept
void MgmStateArea::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitStateArea(*this);
}

// MgmAreaLink::Accept
void MgmAreaLink::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitAreaLink(*this);
}

// MgmButtonContent::Accept
void MgmButtonContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitButtonContent(*this);
}

// MgmCheckBoxContent::Accept
void MgmCheckBoxContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitCheckBoxContent(*this);
}

// MgmRadioButtonContent::Accept
void MgmRadioButtonContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitRadioButtonContent(*this);
}

// MgmSlider::Accept
void MgmSlider::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitSlider(*this);
}

// MgmTextEntry::Accept
void MgmTextEntry::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitTextEntry(*this);
}

// MgmAreaContent::Accept
void MgmAreaContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitAreaContent(*this);
}

// MgmRadioButton::Accept
void MgmRadioButton::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitRadioButton(*this);
}

// MgmCheckButton::Accept
void MgmCheckButton::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitCheckButton(*this);
}

// MgmChild::Accept
void MgmChild::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitChild(*this);
}

// MgmText::Accept
void MgmText::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitText(*this);
}

// MgmRectContent::Accept
void MgmRectContent::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitRectContent(*this);
}

// MgmFrameAction::Accept
void MgmFrameAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitFrameAction(*this);
}

// MgmStopAction::Accept
void MgmStopAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitStopAction(*this);
}

// MgmContinueAction::Accept
void MgmContinueAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitContinueAction(*this);
}

// MgmPushPageAction::Accept
void MgmPushPageAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPushPageAction(*this);
}

// MgmPopPageAction::Accept
void MgmPopPageAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitPopPageAction(*this);
}

// MgmSoundAction::Accept
void MgmSoundAction::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitSoundAction(*this);
}

// MgmFontBase::Accept
void MgmFontBase::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitFontBase(*this);
}
