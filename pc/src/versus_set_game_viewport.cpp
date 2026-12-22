// versus_set_game_viewport.cpp -- keeps the viewport that the server browser reports read

class UViewport;
extern UViewport *GViewport;    // 0x10c92250

// SetGViewport: UGameEngine::Init passes its new viewport. The name is invented.
void SetGViewport(UViewport *Viewport)
{
    GViewport = Viewport;
}

// Scaffolding for the link, not part of the unit.
void Driver_SetGViewport(UViewport **Viewports)
{
    SetGViewport(Viewports[0]);
    SetGViewport(Viewports[1]);
}
