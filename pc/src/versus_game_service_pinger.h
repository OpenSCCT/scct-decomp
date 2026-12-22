// versus_game_service_pinger.h -- the object that times the hosts of the listed game rooms
//
// Class and member names are ours.
#ifndef VERSUS_GAME_SERVICE_PINGER_H
#define VERSUS_GAME_SERVICE_PINGER_H

#include "versus_game_service_room.h"
#include "versus_ubi_arrays.h"

typedef unsigned int SOCKET;

struct FPingEntry {
    INT SendTime;
    INT Sequence;                  // -1 while no request is under way
    INT unk_8;
    INT NumTimeouts;
    INT NumFailures;
    INT NumReplies;
    FRoomInfo *Room;
};

class FRoomPinger {
public:
    FRoomPinger(FRoomDirectory *InCache);
    ~FRoomPinger();
    void AddRoom(FRoomInfo *Room);
    void RemoveRoom(FRoomInfo *Room);
    void RemoveRoom(INT GroupId, INT ServerId);
    FPingEntry *FindSequence(INT Sequence, INT &Index);
    void Receive(SOCKET InSocket);
    INT Tick();
    void Send(SOCKET InSocket, INT Index);
    void Restart();
    void Stop();
    void RemoveAllRooms();

    TArray<FPingEntry> Entries;
    INT Current;
    INT unk_10;
    SOCKET Socket;
    INT unk_18;
    FRoomDirectory *Cache;
};

#endif
