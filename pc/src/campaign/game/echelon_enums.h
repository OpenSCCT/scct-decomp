// echelon_enums.h -- the enumerations of the script class EchelonEnums
#ifndef CAMPAIGN_GAME_ECHELON_ENUMS_H
#define CAMPAIGN_GAME_ECHELON_ENUMS_H

enum GoalStatus {
    GS_Executing,
    GS_Complete,
    GS_Failure,
};

enum eTransmissionType {
    TR_NONE,
    TR_HEADQUARTER,
    TR_CONVERSATION,
    TR_INTERROGATION,
    TR_GNOME,
};

enum eSVMode {
    SV_CLOSE,
    SV_CONVERSATION,
    SV_KEYPAD,
    SV_CAMERA,
    SV_SNIPER,
    SV_IDLE,
};

enum eKEY_BIND {
    KEY_NONE,
    KEY_MOVE_UP,
    KEY_MOVE_DOWN,
    KEY_MOVE_LEFT,
    KEY_MOVE_RIGHT,
    KEY_LOOK_UP,
    KEY_LOOK_DOWN,
    KEY_LOOK_LEFT,
    KEY_LOOK_RIGHT,
    KEY_INTERACTION,
    KEY_SCOPE,
    KEY_JUMP,
    KEY_DUCK,
    KEY_FIRE,
    KEY_ALT_FIRE,
    KEY_CHANGE_ROF,
    KEY_QUICK,
    KEY_MENU,
    KEY_RESETCAMERA,
    KEY_WORLDINTERACT,
    KEY_SWITCHROF,
    KEY_BACK,
};

#endif // CAMPAIGN_GAME_ECHELON_ENUMS_H
