// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ void (*unk_0x30)(UnkActor* self, s32 arg1, s32 arg2);
} UnkActorVtable;

struct UnkActor {
    /* 0x000 */ UnkActorVtable* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x114];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x117];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x4];
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241[0x3];
    /* 0x244 */ u32 unk_0x244;
};

typedef struct UnkScene {
    /* 0x0000 */ u8 unk_0x0000[0x6748];
    /* 0x6748 */ u32 unk_0x6748[8];
} UnkScene;

typedef struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ u32 unk_0x58;
} UnkStruct_8053AF80;

extern void* lbl_8053AAF8;
extern UnkStruct_8053AF80* lbl_8053AF80;

UnkScene* fn_802D6A9C(void);
void fn_80138B7C(void* arg0);
