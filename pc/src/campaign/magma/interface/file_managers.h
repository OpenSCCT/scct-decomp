// file_managers.h -- the managers that read the files of the menus
//
// Files may lie beside those of the game, and another manager reads them then. The names are invented.
#ifndef CAMPAIGN_MAGMA_INTERFACE_FILE_MANAGERS_H
#define CAMPAIGN_MAGMA_INTERFACE_FILE_MANAGERS_H

#include "../../core/file_manager.h"

extern UBOOL GUsesSecondFileManager;                // 0x1123281c
extern UBOOL GDeviceCanLoad;                        // 0x11232820
extern FFileManager *GSecondFileManager;            // 0x111c88a8

#endif // CAMPAIGN_MAGMA_INTERFACE_FILE_MANAGERS_H
