// list_content.h -- the list content of an area
//
// The content type has the name of the library's own name table. Other names are invented.
#ifndef CAMPAIGN_MAGMA_LIST_CONTENT_H
#define CAMPAIGN_MAGMA_LIST_CONTENT_H

#include "children.h"
#include "contents.h"
#include "min_max.h"
#include "text.h"
#include "slider_content.h"

namespace magma {

// What one line shows in one of the columns.
class ListCell {
public:
    ListCell() : material(0) {}
    ListCell(const WideString &inText, Material *inMaterial) : text(inText), material(inMaterial) {}

    bool operator<(const ListCell &other) const { return text < other.text; }

    WideString text;
    Material *material;
};

// One line. The time is that of the shared line area while it draws this line.
class ListLine : public ListCell {
public:
    ListLine(WideString inText, Material *inMaterial)
        : ListCell(inText, inMaterial), time(0), playing(true), disabled(false), timeOffset(0) {}

    bool operator<(const ListLine &other) const { return text < other.text; }

    std::vector<ListCell, Allocator<ListCell> > cells;
    int time;
    bool playing;
    bool disabled;
    int timeOffset;
};

// Where the parts of a list are drawn, and which lines it shows.
struct ListLayout {
    ListLayout() : shownCount(0), topLine(0), spacing(0) {}

    Region up, lines, down;
    unsigned char shownCount;
    short topLine;
    signed char spacing;
};

// Lines that all use one area, and a button at each end. Vtables at VA 0x1113a828 and 0x1113a80c.
class List : public Content, public Scrollable {
public:
    DECLARE_MAGMA_POOL(List)

    // What stands in the place of a line's number.
    enum { None = -1, UpButton = -2, DownButton = -3 };

    List(bool inCentered, bool inShowsSelection, bool inKeepsSelection);
    virtual void Accept(Visitor &visitor);
    virtual void Draw();
    virtual int GetType() const { return CONTENT_List; }
    virtual Region &GetBounds(Region &bounds);
    virtual void Tick(int milliseconds, int elapsed);
    virtual bool OnKeyDown(Widget &widget, const KeyEvent &event);
    virtual bool OnKeyUp(Widget &widget, const KeyEvent &event);
    virtual bool OnMouseDown(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseUp(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseDblClick(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseMove(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseLeave(Widget &widget);
    virtual void OnStateChanged(Widget &widget);
    virtual Point GetAnchor();

    virtual Id GetSliderId() const { return sliderId; }
    virtual void SetSliderId(Id id) { sliderId = id; }
    virtual Child *GetSlider() const { return slider; }
    virtual void SetSlider(Child *child);
    virtual void SetScrollPosition(short position);
    virtual void ResetScrollRange();

    short GetLineCount() const { return lines.size(); }
    signed char GetColumnCount() const { return columns.size(); }
    bool IsEmpty() const { return lines.empty(); }
    bool IsFirstSelected() const { return selected == 0; }
    AreaLink &GetLineLink() { return lineArea; }
    AreaLink &GetUpLink() { return upArea; }
    AreaLink &GetDownLink() { return downArea; }
    const wchar_t *GetLineText(short line) const { return lines[line].text.c_str(); }
    const wchar_t *GetCellText(short line,
                               signed char cell) const { return lines[line].cells[cell].text.c_str(); }
    bool IsLineDisabled(short line) const { return lines[line].disabled; }
    // Nobody can choose the line until the list is filled again.
    void DisableLine(short line)
    {
        lines[line].disabled = true;
        SetLineState(line, STATE_Disabled);
    }
    void EnableLine(short line)
    {
        lines[line].disabled = false;
        SetLineState(line, STATE_Enabled);
    }
    void SetLineDisabled(short line, bool value)
    {
        lines[line].disabled = value;
        if (value)
            SetLineState(line, STATE_Disabled);
        else
            SetLineState(line, STATE_Enabled);
    }
    void SetLineTimeOffset(short line, int value) { lines[line].timeOffset = value; }
    void SetSpacing(signed char value) { layout.spacing = value; }
    void SetLineLimit(unsigned char value)
    {
        lineLimit = value;
        Layout();
    }
    void SetOrientation(int value) { orientation = value; }
    void SetWraps(bool value) { wraps = value; }
    bool IsLastSelected() const { return selected == lines.size() - 1; }
    bool IsFirstColumn() const { return column == 0; }
    bool IsLastColumn() const { return column == columns.size() - 1; }

    void SetTopLine(short line);
    void AdvancePosition(Point &position, const Region &bounds) const;
    void Center(Region &bounds);
    short FindLine(const Point &position) const;
    short FindLine(const wchar_t *text) const;
    bool PreviousColumn();
    bool NextColumn();
    void UpdateTopLine();
    // The line or the button under a point.
    short FindPart(const Point &position) const;
    void UpdateUpButton();
    void UpdateDownButton();
    void Layout();
    void UpdateLine(short line);
    void SetLineState(short line, int state);
    void TickCell(short line, signed char lineColumn, int childIndex);
    void SetSelectionFlags(bool inShowsSelection, bool inKeepsSelection);
    void DrawLine(short line, const PositionKeyframe &position);
    bool Select(short line, bool force, bool scroll);
    void UpdatePart(short part);
    bool SelectFirst();
    bool SelectLast();
    void SetHoveredPart(short part);
    void SetPressedPart(short part);
    bool SelectPrevious();
    bool SelectNext();
    // The columns are the children of the line area that take a text of their own.
    signed char AddColumn(Id childId);
    signed char AddColumn(const char *childName);
    void SetCellText(short line, signed char cell, const WideString &text);
    void SetCellMaterial(short line, signed char cell, Material *material);
    void SetCellText(short line, signed char cell, const wchar_t *text);
    void RemoveLine(short line);
    void Clear();
    int AddLine(const wchar_t *text, Material *material);
    int AddLine(const WideString &text, Material *material);
    void SortLines();
    void SortLines(signed char cell);

    PositionKeyframe key;
    int upTime;
    int downTime;
    bool upPlaying;
    bool downPlaying;
    AreaLink lineArea;
    AreaLink upArea;
    AreaLink downArea;
    Id sliderId;
    Child *slider;
    std::vector<ListLine, Allocator<ListLine> > lines;
    std::vector<unsigned int, Allocator<unsigned int> > columns;
    ListLayout layout;
    unsigned char lineLimit;
    short selected;
    short pressed;
    short hovered;
    int orientation;
    bool wraps : 1;
    bool enabled : 1;
    bool showsSelection : 1;
    bool keepsSelection : 1;
    bool centered : 1;
    bool focused : 1;
    bool needsUpdate : 1;
    bool pressesOnDblClick;
    bool selectsHovered;
    bool showsHoveredSelection;
    bool wholeLine : 1;
    signed char column;
    short drawnLine;
    bool selectsFirst;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_LIST_CONTENT_H
