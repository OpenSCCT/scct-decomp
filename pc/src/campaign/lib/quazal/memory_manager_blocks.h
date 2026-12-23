#ifndef CAMPAIGN_LIB_QUAZAL_MEMORY_MANAGER_BLOCKS_H
#define CAMPAIGN_LIB_QUAZAL_MEMORY_MANAGER_BLOCKS_H

struct Context;

#ifdef __cplusplus
extern "C" {
#endif
struct Context *__cdecl get_context(void);
void __cdecl release_block(struct Context *context, unsigned char *block, unsigned category);
#ifdef __cplusplus
}
#endif

#endif
