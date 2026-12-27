// binary_reader.h -- reads a package from its binary file
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_BINARY_READER_H
#define CAMPAIGN_MAGMA_BINARY_READER_H

#include "edit_box.h"
#include "factories.h"
#include "instances.h"
#include "list_content.h"
#include "package.h"
#include "slider_content.h"

namespace magma {

// What a binary file starts with.
extern const char fileSignature[];

// Fills a package and its objects from a file. The file tells first how many objects of each class
// follow. The Reserve functions make room for them. Vtable at VA 0x1113aaa8.
class BinaryReader : public Visitor {
public:
    DECLARE_MAGMA_ALLOCATION

    BinaryReader(Package *inPackage, const char *inDirectory, const PackageList &inPackages);
    virtual ~BinaryReader();
    virtual void VisitPackage(Package &package);
    virtual void VisitText(Text &text);
    virtual void VisitImage(Image &image);
    virtual void VisitRectShape(RectShape &rectShape);
    virtual void VisitList(List &list);
    virtual void VisitEditBox(EditBox &editBox);
    virtual void VisitSlider(Slider &slider);
    virtual void VisitAreaInst(AreaInst &instance);
    virtual void VisitAutonomousAreaInst(AutonomousAreaInst &instance);
    virtual void VisitButtonInst(ButtonInst &instance);
    virtual void VisitCheckBoxInst(CheckBoxInst &instance);
    virtual void VisitRadioButtonInst(RadioButtonInst &instance);
    virtual void VisitArea(Area &area);
    virtual void VisitPage(Page &page);
    virtual void VisitButtonArea(ButtonArea &area);
    virtual void VisitCheckBoxArea(CheckBoxArea &area);
    virtual void VisitCursor(Cursor &cursor);
    virtual void VisitChild(Child &child);
    virtual void VisitTimedKey(TimedKey &key);
    virtual void VisitKeyframe(Keyframe &keyframe);
    virtual void VisitRectKeyframe(RectKeyframe &keyframe);
    virtual void VisitPositionKeyframe(PositionKeyframe &keyframe);
    virtual void VisitTextKeyframe(TextKeyframe &keyframe);
    virtual void VisitImageKeyframe(ImageKeyframe &keyframe);
    virtual void VisitRectShapeKeyframe(RectShapeKeyframe &keyframe);
    virtual void VisitWidget(Widget &widget);
    virtual void VisitCheckButton(CheckButton &button);
    virtual void VisitRadioButton(RadioButton &button);
    virtual void VisitAreaLink(AreaLink &link);
    virtual void VisitMaterial(Material &material);
    virtual void VisitGotoFrameAction(GotoFrameAction &action);
    virtual void VisitContinueAction(ContinueAction &action);
    virtual void VisitStopAction(StopAction &action);
    virtual void VisitPushPageAction(PushPageAction &action);
    virtual void VisitPopPageAction(PopPageAction &action);
    virtual void VisitActionEventHandler(ActionEventHandler &handler);
    virtual void VisitExternalFont(ExternalFont &font);

    virtual void ReserveMaterials(unsigned int count);
    virtual void ReserveAreas(unsigned int count);
    virtual void ReservePages(unsigned int count);
    virtual void ReserveButtonAreas(unsigned int count);
    virtual void ReserveCheckBoxAreas(unsigned int count);
    virtual void ReserveCursors(unsigned int count);
    virtual void ReserveChilds(unsigned int count);
    virtual void ReserveWidgets(unsigned int count);
    virtual void ReserveCheckButtons(unsigned int count);
    virtual void ReserveRadioButtons(unsigned int count);
    virtual void ReservePositionKeyframes(unsigned int count);
    virtual void ReserveRectKeyframes(unsigned int count);
    virtual void ReserveTextKeyframes(unsigned int count);
    virtual void ReserveImageKeyframes(unsigned int count);
    virtual void ReserveRectShapeKeyframes(unsigned int count);
    virtual void ReserveImages(unsigned int count);
    virtual void ReserveTexts(unsigned int count);
    virtual void ReserveRectShapes(unsigned int count);
    virtual void ReserveEditBoxs(unsigned int count);
    virtual void ReserveLists(unsigned int count);
    virtual void ReserveSliders(unsigned int count);
    virtual void ReservePlaceholders(unsigned int count);
    virtual void ReserveAreaInsts(unsigned int count);
    virtual void ReserveAutonomousAreaInsts(unsigned int count);
    virtual void ReserveButtonInsts(unsigned int count);
    virtual void ReserveCheckBoxInsts(unsigned int count);
    virtual void ReserveRadioButtonInsts(unsigned int count);
    virtual void ReserveGotoFrameActions(unsigned int count);
    virtual void ReserveContinueActions(unsigned int count);
    virtual void ReserveStopActions(unsigned int count);
    virtual void ReservePushPageActions(unsigned int count);
    virtual void ReservePopPageActions(unsigned int count);
    virtual void ReserveActionEventHandlers(unsigned int count);
    virtual void ReserveTimedKeys(unsigned int count);
    virtual void ReserveActionVectors(unsigned int count);
    virtual void ReserveTimedKeyVectors(unsigned int count);
    virtual void EnableMaterialPool(bool value);
    virtual void EnableAreaPool(bool value);
    virtual void EnablePagePool(bool value);
    virtual void EnableButtonAreaPool(bool value);
    virtual void EnableCheckBoxAreaPool(bool value);
    virtual void EnableCursorPool(bool value);
    virtual void EnableChildPool(bool value);
    virtual void EnableWidgetPool(bool value);
    virtual void EnableCheckButtonPool(bool value);
    virtual void EnableRadioButtonPool(bool value);
    virtual void EnablePositionKeyframePool(bool value);
    virtual void EnableRectKeyframePool(bool value);
    virtual void EnableTextKeyframePool(bool value);
    virtual void EnableImageKeyframePool(bool value);
    virtual void EnableRectShapeKeyframePool(bool value);
    virtual void EnableImagePool(bool value);
    virtual void EnableTextPool(bool value);
    virtual void EnableRectShapePool(bool value);
    virtual void EnableEditBoxPool(bool value);
    virtual void EnableListPool(bool value);
    virtual void EnableSliderPool(bool value);
    virtual void EnablePlaceholderPool(bool value);
    virtual void EnableAreaInstPool(bool value);
    virtual void EnableAutonomousAreaInstPool(bool value);
    virtual void EnableButtonInstPool(bool value);
    virtual void EnableCheckBoxInstPool(bool value);
    virtual void EnableRadioButtonInstPool(bool value);
    virtual void EnableGotoFrameActionPool(bool value);
    virtual void EnableContinueActionPool(bool value);
    virtual void EnableStopActionPool(bool value);
    virtual void EnablePushPageActionPool(bool value);
    virtual void EnablePopPageActionPool(bool value);
    virtual void EnableActionEventHandlerPool(bool value);
    virtual void EnableTimedKeyPool(bool value);
    virtual void EnableActionVectorPool(bool value);
    virtual void EnableTimedKeyVectorPool(bool value);

    bool Load(const String &fileName);
    void Close();
    int GetErrorCount() const { return errorCount; }

protected:
    enum { SmallestBuffer = 0x400 };

    bool ReadHeader();
    // A buffer for the next string. It stays the reader's.
    char *GetBuffer(int size)
    {
        if (size < SmallestBuffer)
            size = SmallestBuffer;
        if (size > bufferSize) {
            Free(buffer);
            buffer = (char *)Malloc(size, 0);
            bufferSize = size;
        }
        bufferFree = false;
        return buffer;
    }
    void ReleaseBuffer() { bufferFree = true; }

    Package *package;
    String directory;
    const PackageList &packages;
    int errorCount;
    FileAccess *access;
    File *file;
    InputStream *stream;
    char *buffer;
    int bufferSize;
    bool bufferFree;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_BINARY_READER_H
