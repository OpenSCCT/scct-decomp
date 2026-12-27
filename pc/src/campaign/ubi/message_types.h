// message_types.h -- the numbers of the messages of the ubi.com servers
//
// clGSMessage::GetTypeName prints the names of the router's messages: GSSUCCESS and GSFAIL for the
// answers, LOBBY_MSG for the wrapper of the lobby. Names the program does not print are invented
// after what the game's callbacks do with them. Numbers nobody could explain stay numbers.

#ifndef CAMPAIGN_UBI_MESSAGE_TYPES_H
#define CAMPAIGN_UBI_MESSAGE_TYPES_H

// A message of the router. A success or a failure names the request it answers; a message of the
// lobby or of the services carries a list of its own, which starts with a second type.
enum {
    MESSAGE_NEW_USER_REQUEST = 0x01,
    MESSAGE_SEARCH_PLAYER = 0x08,
    MESSAGE_PLAYER_INFO = 0x13,
    MESSAGE_SUCCESS = 0x26,
    MESSAGE_FAILURE = 0x27,
    MESSAGE_STILL_ALIVE = 0x3a,
    MESSAGE_UPDATE_FRIEND = 0x4a,
    MESSAGE_ADD_FRIEND = 0x4b,
    MESSAGE_DEL_FRIEND = 0x4c,
    MESSAGE_LOGIN_WAIT_MODULE = 0x4d,
    MESSAGE_LOGIN_FRIENDS = 0x4e,
    MESSAGE_ADD_IGNORE_FRIEND = 0x4f,
    MESSAGE_DEL_IGNORE_FRIEND = 0x50,
    MESSAGE_STATUS_CHANGE = 0x51,
    MESSAGE_IGNORE_LIST = 0x54,
    MESSAGE_IGNORE_FRIEND = 0x55,
    MESSAGE_PAGE_PLAYER = 0x58,
    MESSAGE_FRIEND_LIST = 0x59,
    MESSAGE_PEER_MSG = 0x5a,
    MESSAGE_PEER_PLAYER = 0x5b,
    MESSAGE_DISCONNECT_FRIENDS = 0x5c,
    MESSAGE_JOIN_WAIT_MODULE = 0x5d,
    MESSAGE_MODIFY_USER = 0x62,
    MESSAGE_PAGER = 0x65,
    MESSAGE_LOGIN = 0x66,
    MESSAGE_CHANGE_FRIEND = 0x85,
    MESSAGE_REQUEST_98 = 0x98,
    MESSAGE_SLEEP = 0xb3,
    MESSAGE_WAKE_UP = 0xb4,
    MESSAGE_SYSTEM_PAGE = 0xb5,
    MESSAGE_LOBBY = 0xd1,

    // The program prints no name for these.
    MESSAGE_SERVICE_READY = 0xc8,
    MESSAGE_SERVICE_LOST = 0xc9,
    MESSAGE_SERVICE = 0xcc,
    MESSAGE_KEYS = 0xdb,
    MESSAGE_OF_THE_DAY = 0xde
};

// A message of the lobby servers. DiagnosticLog::AppendLobbyName prints names for them, such as
// LB_GROUPLEAVE for the first one; these say the same in words.
enum {
    LOBBY_JOIN_LOBBY_SERVER = 0x03,
    LOBBY_SLEEP = 0x05,
    LOBBY_WAKE_UP = 0x06,
    LOBBY_LEAVE_GROUP = 0x08,
    LOBBY_GET_GROUP_INFO = 0x09,
    LOBBY_KICK_PLAYER = 0x0a,
    LOBBY_CREATE_ROOM = 0x0c,
    LOBBY_GET_PARENT_GROUP_ID = 0x0e,
    LOBBY_START_GAME = 0x0f,
    LOBBY_START_MATCH = 0x11,
    LOBBY_SERVER_REMOVED = 0x13,
    LOBBY_LOGIN = 0x15,
    LOBBY_JOIN_LOBBY = 0x17,
    LOBBY_JOIN_ROOM = 0x18,
    LOBBY_NEW_MASTER = 0x1b,
    LOBBY_SUBMIT_MATCH_RESULTS = 0x1e,
    LOBBY_UPDATE_GROUP_SETTINGS = 0x1f,
    LOBBY_UPDATE_PING = 0x20,
    LOBBY_GAME_READY = 0x21,
    LOBBY_GAME_CONNECTED = 0x22,
    LOBBY_GAME_FINISHED = 0x23,
    LOBBY_BAN_PLAYER = 0x24,
    LOBBY_UNBAN_PLAYER = 0x28,
    LOBBY_UPDATE_GAME_INFO = 0x29,
    LOBBY_PLAYER_MATCH_STARTED = 0x2c,
    LOBBY_FINISH_MATCH = 0x2d,
    LOBBY_PLAYER_JOINED = 0x32,
    LOBBY_PLAYER_LEFT = 0x33,
    LOBBY_GROUP_INFO = 0x35,
    LOBBY_GROUP_ADDED = 0x36,
    LOBBY_GROUP_REMOVED = 0x37,
    LOBBY_GAME_STARTED = 0x38,
    LOBBY_GROUP_CONFIG_UPDATE = 0x39,
    LOBBY_MASTER_CHANGED = 0x3b,
    LOBBY_MATCH_STARTED = 0x3e,
    LOBBY_BANNED_PLAYER_LIST = 0x40,
    LOBBY_MATCH_READY = 0x41,
    LOBBY_PLAYER_STATUS_CHANGED = 0x45,
    LOBBY_PLAYER_MATCH_FINISHED = 0x46,
    LOBBY_GET_PLAYER_GROUP = 0x6a,
    LOBBY_MEMBER_LIST = 0x97,

    // The program prints no name for these.
    LOBBY_SERVER_LEFT = 0x12,
    LOBBY_REQUEST_25 = 0x25,
    LOBBY_CHANGE_PLAYER_INFO = 0x2a,
    LOBBY_LAST_SERVER_LEFT = 0x2b,
    LOBBY_REQUEST_2E = 0x2e,
    LOBBY_KICKED = 0x3d,
    LOBBY_ROOM_CLOSED = 0x3f,
    LOBBY_PLAYER_INFO_CHANGED = 0x42,
    LOBBY_MATCH_RESULTS = 0x47,
    LOBBY_SERVER_LOGIN = 0xd2
};

#endif
