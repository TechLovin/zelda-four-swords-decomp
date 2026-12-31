// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ void (*unk_0x30)(UnkActor* self, s32 arg1, s32 arg2);
} UnkActorVtable;

struct UnkActor {
    /* 0x000 */ UnkActorVtable* vtable;
    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mFlagCount;
};

extern const u32 lbl_8046CB40[4]; /* masks of the flag numbers in unk_0x90 */
extern const u32 lbl_8046CB50[4]; /* and their shifts */

void* fn_802D6A9C(void);
u8 fn_802D800C(void* scene, s32 bit);
