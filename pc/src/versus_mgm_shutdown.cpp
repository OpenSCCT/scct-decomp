// versus_mgm_shutdown.cpp -- destroys two of the interfaces the game gives the MGM library

// An interface object the library owns and deletes through its first virtual function.
class MgmHostObject {
public:
    virtual ~MgmHostObject();
};

// Not identified further: the setters at 0x29ef70 and 0x2a1880 store what the game created.
extern MgmHostObject *GMgmSoundHost;
extern MgmHostObject *GMgmHost_c75ea4;

// MagmaShutdownD
void MagmaShutdownD()
{
    delete GMgmSoundHost;
}

// MagmaShutdownA
void MagmaShutdownA()
{
    delete GMgmHost_c75ea4;
    GMgmHost_c75ea4 = 0;
}
