/* ABI-preserving forwarders to already matched Campaign routines. */
#include "sound_list.h"
#include "sound_resource.h"

struct Mutex;
struct ObjectHeader;

void __fastcall destroy_mutex(struct Mutex *mutex);
unsigned __fastcall read_word_4cd230(const unsigned char *self);
void __fastcall set_methods_730db0(struct ObjectHeader *object);
void __fastcall list_clear_nodes_r7614a0(SndCallBackList *list);
int __cdecl decode_sound_sample(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *res,
                                unsigned long internal_base, unsigned long external_base);
unsigned long __cdecl resource_requirement(const tdstBlockResourceMem *res);
void __stdcall SND_fn_vDesInitStreamAsyncSnd(void);

void __fastcall Alias_10d8b2e0(struct Mutex *mutex)
{
    destroy_mutex(mutex);
}

unsigned __fastcall Alias_10d9cf30(const unsigned char *self)
{
    return read_word_4cd230(self);
}

void __fastcall Alias_110294a0(struct ObjectHeader *object)
{
    set_methods_730db0(object);
}

void __fastcall Alias_110617d0(SndCallBackList *list)
{
    list_clear_nodes_r7614a0(list);
}

int __cdecl Alias_1104f610(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *res,
                           unsigned long internal_base, unsigned long external_base)
{
    return decode_sound_sample(disk, res, internal_base, external_base);
}

unsigned long __cdecl Alias_1104fe30(const tdstBlockResourceMem *res)
{
    return resource_requirement(res);
}

void __stdcall Alias_1106ee40(void)
{
    SND_fn_vDesInitStreamAsyncSnd();
}
