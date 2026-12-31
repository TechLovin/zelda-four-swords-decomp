// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801DAE24 UnkActor_801DAE24;

typedef struct UnkActorVtbl_801DAE24 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void (*unk_0x24)(UnkActor_801DAE24* self);
} UnkActorVtbl_801DAE24;

struct UnkActor_801DAE24 {
    /* 0x000 */ UnkActorVtbl_801DAE24* vtbl;
    /* 0x004 */ u8 unk_0x004[0x108];
    /* 0x10C */ s32 unk_0x10C;
};

typedef struct UnkActorList_801DAE24 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 mIds[30];
    /* 0x80 */ s32 mCount;
} UnkActorList_801DAE24;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

