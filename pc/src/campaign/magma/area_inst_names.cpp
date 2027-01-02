// area_inst_names.cpp -- the texts an area instance sets for children it knows by name
#include "instances.h"

namespace magma {

// VIEW: part of AreaInst, to be joined with instances.h
class NamedAreaInst : public AreaInst {
public:
    void SetText(const char *name, const wchar_t *text);
};

// AreaInst::SetText sets the text of the child with a name. The name is invented.
void NamedAreaInst::SetText(const char *name, const wchar_t *text)
{
    AreaInst::SetText(HashName(name), text);
}

// AreaInst::SetText sets the text of the child with a number. The name is invented.
inline void AreaInst::SetText(Id id, const WideString &text)
{
    SetText(id, text.c_str());
}

// AreaInst::SetText sets the text of the child with a name. The name is invented.
void AreaInst::SetText(const char *name, const WideString &text)
{
    SetText(HashName(name), text);
}

} // namespace magma
