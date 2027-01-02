// online_client_callbacks.h -- the functions that the ubi.com library calls for the online client
//
// All names are invented. Each finds the client through GOnlineClient.
#ifndef CAMPAIGN_NETZ_ONLINE_CLIENT_CALLBACKS_H
#define CAMPAIGN_NETZ_ONLINE_CLIENT_CALLBACKS_H

#include "online_client.h"

// The chat.
void __stdcall OnChatWelcome();                                 // 0x219fe0
void __stdcall OnChatNowAway();                                 // 0x21a010
void __stdcall OnChatBack();                                    // 0x21a030
void __stdcall OnChatQuit(char *Nick, char *Text);              // 0x21a050
void __stdcall OnChatJoin(char *Nick, int LobbyId, int GroupId);                    // 0x21a080
void __stdcall OnChatPart(char *Nick, int LobbyId, int GroupId, char *Reason);      // 0x21a0a0
void __stdcall OnChatNames(int LobbyId, int GroupId, char **Names, short Count);    // 0x21a0d0
void __stdcall OnChatMessage(char *Nick, char *Name, int LobbyId, int GroupId, char *Text,
                             int Color, int Size, int unk_28, int unk_2c, char *Font);  // 0x21a0f0
void __stdcall OnChatAction(char *Nick, char *Name, int LobbyId, int GroupId, char *Text,
                            int Color, int Size, int unk_28, int unk_2c, char *Font);   // 0x21a130
void __stdcall OnPrivateChatMessage(char *Nick, char *Name, char *Text, int Color, int Size,
                                    int unk_28, int unk_2c, char *Font);    // 0x21a150
void __stdcall OnPrivateChatAction(char *Nick, char *Name, char *Text, int Color, int Size,
                                   int unk_28, int unk_2c, char *Font);     // 0x21a170
void __stdcall OnChatAway(char *Nick, char *Text);              // 0x21a190
void __stdcall OnChatError(char *Text);                         // 0x21a1b0
void __stdcall OnChatLine(char *Text);                          // 0x21a1d0

// The service that finds the outside address of a socket.
void __stdcall OnAddressSend(unsigned char Handle, const int *Context, const void *Data, int Size,
                             const UbiMappedAddress *Address);  // 0x21a1f0
void __stdcall OnAddressAnswer(unsigned char Handle, int Result, const int *Context,
                               const UbiMappedAddress *Address);        // 0x21a210

// The CD key server.
void __stdcall OnCdKeyActivation(const CdKeyResult &Result, const UbiAddress *From,
                                 const unsigned char *ActivationId,
                                 const unsigned char *GlobalId);        // 0x21c560
void __stdcall OnCdKeyAuthorization(const CdKeyResult &Result, const UbiAddress *From,
                                    const unsigned char *AuthorizationId);      // 0x21c580
void __stdcall OnCdKeyValidation(const CdKeyResult &Result, const UbiAddress *From,
                                 const unsigned char *AuthorizationId, unsigned long Status,
                                 const unsigned char *GlobalId);        // 0x21c5a0
void __stdcall OnCdKeyStatus(const UbiAddress *From, const unsigned char *AuthorizationId); // 0x21c5c0

#endif // CAMPAIGN_NETZ_ONLINE_CLIENT_CALLBACKS_H
