// movie_page.h -- the page that shows the credits or the teaser
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_MOVIE_PAGE_H
#define CAMPAIGN_MENUS_MOVIE_PAGE_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id MoviesPage;          // P_Movies
extern FString GCreditsMovie;               // 0x111fa32c

#pragma pack(push, 4)

// P_Movies: the credits or the teaser. Vtables at VA 0x110e3388, 0x110e336c and 0x110e3360.
class CMoviesPage : public CMenuPage {
public:
    enum { Credits, Teaser };

    CMoviesPage(CMenuManager *InManager);
    virtual ~CMoviesPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();
    virtual void OnMovieEnded(INT Option);

    void SetMovie(INT InMovie);

private:
    TMovieListener<CMoviesPage> Listener;
    magma::Text *Title;
    magma::Widget *Back;
    magma::Widget *Exit;
    INT Movie;
    bool bShown;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_MOVIE_PAGE_H
