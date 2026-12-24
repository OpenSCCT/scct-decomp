// temp_buffer.h -- a heap buffer that lives as long as its variable; the game uses it where libvorbis calls alloca.
#ifndef TEMP_BUFFER_H
#define TEMP_BUFFER_H

// The names of the class and of its members are invented.
class TempBuffer {
public:
    TempBuffer();
    ~TempBuffer();
    void *Alloc(int size);

private:
    void *data;
};

#endif
