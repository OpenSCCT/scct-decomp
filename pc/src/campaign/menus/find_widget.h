// find_widget.h -- lookups by the number of a name, in the order of evaluation of the pages for the online service
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_FIND_WIDGET_H
#define CAMPAIGN_MENUS_FIND_WIDGET_H

#include "../magma/areas.h"
#include "../magma/package.h"

// A page of a package. None gives 0.
inline magma::Page *FindPage(magma::Package *Package, magma::Id Id)
{
    return (magma::Page *)Package->FindArea(Id);
}

// A part of a page. None gives 0.
inline magma::Child *FindWidget(magma::Area *Area, magma::Id Id)
{
    return Area->FindChild(Id);
}

#endif // CAMPAIGN_MENUS_FIND_WIDGET_H
