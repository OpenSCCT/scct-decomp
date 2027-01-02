// client_display_reset.cpp -- taking the picture settings of the client back to their defaults
#include "../object/class.h"

// VIEW: part of UClient, to be joined with engine/client.h
class CClientDisplay : public UObject {
public:
    void ResetDisplay();
};

// UClient::ResetDisplay: forgets what the player has set for the picture. The name is invented.
void CClientDisplay::ResetDisplay()
{
    ResetConfig(GetClass(), L"Resolution", 1);
    ResetConfig(GetClass(), L"Brightness", 1);
    ResetConfig(GetClass(), L"Contrast", 1);
}
