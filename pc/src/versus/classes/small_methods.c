#include "../../record_deletion.h"

extern void __fastcall destroy_005b50(struct Record *self);
extern void __fastcall destroy_0690f0(struct Record *self);
extern void __fastcall destroy_117080(struct Record *self);
extern void __fastcall destroy_1526c0(struct Record *self);
extern void __fastcall destroy_1798c0(struct Record *self);
extern void __fastcall destroy_17d890(struct Record *self);
extern void __fastcall destroy_17d930(struct Record *self);
extern void __fastcall destroy_17d970(struct Record *self);
extern void __fastcall destroy_17d9b0(struct Record *self);
extern void __stdcall destroy_0052b0(struct Record *self);
extern void __stdcall destroy_005470(struct Record *self);
extern void __stdcall destroy_0055d0(struct Record *self);
extern void __stdcall destroy_005940(struct Record *self);
extern void __stdcall destroy_005ed0(struct Record *self);
extern void __stdcall destroy_005f90(struct Record *self);
extern void __stdcall destroy_006000(struct Record *self);
extern void __stdcall destroy_0062d0(struct Record *self);
extern void __stdcall destroy_006340(struct Record *self);
extern void __stdcall destroy_0065e0(struct Record *self);
extern void __stdcall destroy_006a80(struct Record *self);
extern void __stdcall destroy_006ce0(struct Record *self);
extern void __stdcall destroy_007130(struct Record *self);
extern void __stdcall destroy_0099e0(struct Record *self);
extern void __stdcall destroy_009d00(struct Record *self);
extern void __stdcall destroy_009f50(struct Record *self);
extern void __stdcall destroy_010480(struct Record *self);
extern void __stdcall destroy_06a810(struct Record *self);
extern void __stdcall destroy_0b47c0(struct Record *self);
extern void __stdcall destroy_0dffa0(struct Record *self);
extern void __stdcall destroy_0fc660(struct Record *self);
extern void __stdcall destroy_21ea60(struct Record *self);
extern void __stdcall destroy_21ed30(struct Record *self);
extern void __stdcall destroy_21f170(struct Record *self);
extern void __stdcall release_record(struct Record *object);

DELETE_RECORD(delete_record_005420, destroy_0052b0, free_on_heap)
DELETE_RECORD(delete_record_005570, destroy_005470, free_on_heap)
DELETE_RECORD(delete_record_005a00, destroy_005940, free_on_heap)
DELETE_RECORD(delete_record_005bc0, destroy_005b50, free_on_heap)
DELETE_RECORD(delete_record_005ea0, destroy_005ed0, free_on_heap)
DELETE_RECORD(delete_record_005f60, destroy_005f90, free_on_heap)
DELETE_RECORD(delete_record_006110, destroy_006000, free_on_heap)
DELETE_RECORD(delete_record_0061d0, destroy_0062d0, free_on_heap)
DELETE_RECORD(delete_record_006480, destroy_006340, free_on_heap)
DELETE_RECORD(delete_record_006880, destroy_0065e0, free_on_heap)
DELETE_RECORD(delete_record_006c90, destroy_006a80, free_on_heap)
DELETE_RECORD(delete_record_0073b0, destroy_007130, free_on_heap)
DELETE_RECORD(delete_record_0690c0, destroy_0690f0, free_on_heap)
DELETE_RECORD(delete_record_06a7e0, destroy_06a810, free_on_heap)
DELETE_RECORD(delete_record_0dfff0, destroy_0dffa0, free_on_heap)
DELETE_RECORD(delete_record_115500, destroy_117080, free_on_heap)
DELETE_RECORD(delete_record_152690, destroy_1526c0, free_on_heap)
DELETE_RECORD(delete_record_179890, destroy_1798c0, free_on_heap)
DELETE_RECORD(delete_record_17d8a0, destroy_17d890, free_on_heap)
DELETE_RECORD(delete_record_17d900, destroy_17d930, free_on_heap)
DELETE_RECORD(delete_record_17d940, destroy_17d970, free_on_heap)
DELETE_RECORD(delete_record_17d980, destroy_17d9b0, free_on_heap)
DELETE_RECORD(delete_record_21ea30, destroy_21ea60, free_on_heap)
DELETE_RECORD(delete_record_21f140, destroy_21f170, free_on_heap)
