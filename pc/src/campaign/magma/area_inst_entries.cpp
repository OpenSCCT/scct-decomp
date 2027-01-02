// area_inst_entries.cpp -- the texts and materials an area instance sets for the children it shows
#include "instances.h"
#include "lookups.h"

// FAKEMATCH: push_back stays a call here. The original file held more instances, and the compiler
// did not expand it. A declared specialization keeps the body out of this file.
template <>
void std::vector<magma::MaterialEntry, magma::Allocator<magma::MaterialEntry> >::push_back(
    const magma::MaterialEntry &);
template <>
void std::vector<magma::TextEntry, magma::Allocator<magma::TextEntry> >::push_back(
    const magma::TextEntry &);

namespace magma {

// AreaInst::SetMaterial sets the material of the child with a number. The name is invented.
void AreaInst::SetMaterial(Id id, Material *material)
{
    if (!materials)
        materials = new MaterialEntryVector;
    MaterialEntryVector::iterator it;
    for (it = materials->begin(); it != materials->end(); ++it) {
        if (it->id == id)
            break;
    }
    if (it != materials->end())
        it->material = material;
    else
        materials->push_back(MaterialEntry(id, material));
}

// AreaInst::SetText sets the text of the child with a number. The name is invented.
void AreaInst::SetText(Id id, const wchar_t *text)
{
    if (!texts)
        texts = new TextEntryVector;
    TextEntryVector::iterator it;
    for (it = texts->begin(); it != texts->end(); ++it) {
        if (it->id == id)
            break;
    }
    if (it != texts->end())
        it->text = text;
    else
        texts->push_back(TextEntry(id, text));
}

} // namespace magma
