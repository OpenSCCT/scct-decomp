// online_pinger_restart.cpp -- the small part of COnlinePinger that stands among the functions of the client
//
// The names are invented.
#include "online_pinger.h"

// COnlinePinger::Restart: forgets the answers and allows five more echoes.
void COnlinePinger::Restart()
{
    NumReplies = 0;
    NumSendsLeft = 5;
}
