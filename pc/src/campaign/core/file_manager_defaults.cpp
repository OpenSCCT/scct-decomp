// file_manager_defaults.cpp -- functions at file offsets 0x1a10 to 0x1a30.

// File offset 0x1a10, VA 0x10901a10: it returns 0 and pops the 4 bytes of its one argument. The
// class, method and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10901a10
{
public:
    int UnkReturnZero(int First);
};

// UnkType_10901a10::UnkReturnZero
int UnkType_10901a10::UnkReturnZero(int First)
{
    return 0;
}

// File offset 0x1a20, VA 0x10901a20: it returns 0 and pops the 8 bytes of its two arguments. The
// class, method and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10901a20
{
public:
    int UnkReturnZero(int First, int Second);
};

// UnkType_10901a20::UnkReturnZero
int UnkType_10901a20::UnkReturnZero(int First, int Second)
{
    return 0;
}

// File offset 0x1a30, VA 0x10901a30: it returns 0 and pops the 24 bytes of its six arguments. The
// class, method and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10901a30
{
public:
    int UnkReturnZero(int First, int Second, int Third, int Fourth, int Fifth, int Sixth);
};

// UnkType_10901a30::UnkReturnZero
int UnkType_10901a30::UnkReturnZero(int First, int Second, int Third, int Fourth, int Fifth,
                                    int Sixth)
{
    return 0;
}
