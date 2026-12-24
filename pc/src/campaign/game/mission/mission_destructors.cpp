// mission_destructors.cpp -- destructors of the level and game information: a class's destructor
// comes out where the class is constructed
#include "echelon_game_info.h"
#include "echelon_level_info.h"

// ConstructchelonLevelInfo: constructs an object of the class over a copy of its defaults. The name
// is invented.
void ConstructchelonLevelInfo(void *Place)
{
    new(Place) AEchelonLevelInfo;
}

// ConstructchelonGameInfo: constructs an object of the class over a copy of its defaults. The name
// is invented.
void ConstructchelonGameInfo(void *Place)
{
    new(Place) AEchelonGameInfo;
}
