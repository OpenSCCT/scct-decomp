/* async_reads.c -- reads behind the streams. */

#include "async_reads.h"
#include "../../../sound_memory.h"

/* Creates and destroys asynchronous read requests */

/* sound_alloc_stream_request: a request with its mutex and a buffer of the given size */
AsyncRequest *__cdecl sound_alloc_stream_request(unsigned long bytes)
{
    AsyncRequest *request = SND_fn_pvMallocSnd(sizeof(AsyncRequest));
    if (!request)
        goto failed;
    request->mutex = CreateMutexA(0, 0, 0);
    if (!request->mutex)
        goto free_request;
    request->buffer = SND_fn_pvMallocSnd(bytes);
    if (!request->buffer)
        goto close_mutex;
    return request;

close_mutex:
    CloseHandle(request->mutex);
free_request:
    SND_fn_vFreeSnd(request);
failed:
    return 0;
}

/* sound_dispose_stream_request */
void __cdecl sound_dispose_stream_request(AsyncRequest *request)
{
    SND_fn_vFreeSnd(request->buffer);
    request->buffer = 0;
    CloseHandle(request->mutex);
    SND_fn_vFreeSnd(request);
}

/* The files kept open between asynchronous reads */

/* sound_reset_file_cache: marks every entry free */
void __cdecl sound_reset_file_cache(void)
{
    long i;
    EnterCriticalSection(&cache_lock);
    for (i = 0; i < 4; ++i) {
        cache_entries[i].handle = INVALID_HANDLE_VALUE;
        SND_fn_vMemsetSnd(cache_entries[i].path, 0, sizeof(cache_entries[i].path));
    }
    LeaveCriticalSection(&cache_lock);
}

typedef struct RequestLink {
    void *request;
    struct RequestLink *next;
} RequestLink;

void __stdcall SND_fn_vFreeSnd(void *allocation);

void __cdecl sound_unlink_file_requests(RequestLink **head, const void *request)
{
    RequestLink *current = *head;
    RequestLink *previous = 0;
    while (current) {
        if (current->request == request) {
            RequestLink *removed = current;
            current = current->next;
            SND_fn_vFreeSnd(removed);
            if (previous)
                previous->next = current;
            else
                *head = current;
        } else {
            previous = current;
            current = current->next;
        }
    }
}
