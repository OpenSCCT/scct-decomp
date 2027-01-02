// audio_save_data.cpp -- FAudioSaveData: what a saved game keeps of the sounds of a level.

#include "../actor/level_infos.h"

// Builds the record in a place; the constructor itself is the implicit one. The name is invented.
void ConstructAudioSaveData(void *Place) { new(Place) FAudioSaveData; }

// Ends the record; the destructor itself is the implicit one. The name is invented.
void DestroyAudioSaveData(FAudioSaveData *Data) { Data->~FAudioSaveData(); }
