// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkRect {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;
} UnkRect; // size: 0x10

struct UnkActor_80376BAC;

typedef struct UnkActorVtbl_80376BAC {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u8 (*unk_0x34)(struct UnkActor_80376BAC* self);
} UnkActorVtbl_80376BAC;

typedef struct UnkActor_80376BAC {
    /* 0x000 */ UnkActorVtbl_80376BAC* vtbl;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x4C];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x128];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x94];
    /* 0x230 */ s32 unk_0x230;
} UnkActor_80376BAC;

void fn_80239914(UnkRect* rect, s32 arg1, s32 arg2);

