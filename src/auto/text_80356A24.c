// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80356A24 {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x018[0x180];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 pad_0x234[0x4];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 pad_0x23C[0xC];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 pad_0x24C[0x4];
    /* 0x250 */ s32 unk_0x250;
} UnkActor_80356A24;

// Sprite indices of an enemy type.
typedef struct UnkSpriteTables_80472390 {
    /* 0x0 */ const s32 (*unk_0x0)[4];
    /* 0x4 */ const s32 (*unk_0x4)[4];
    /* 0x8 */ const s32 (*unk_0x8)[4];
    /* 0xC */ const s32 (*unk_0xC)[4];
} UnkSpriteTables_80472390;

typedef struct UnkSpriteFile_80472390 {
    /* 0x0 */ s32 isBothFile;
    /* 0x4 */ s32 baseIndex;
} UnkSpriteFile_80472390;

typedef struct UnkRodata_80472390 {
    /* 0x000 */ UnkSpriteTables_80472390 tables[11];
    /* 0x0B0 */ UnkSpriteFile_80472390 files[11];
    /* 0x108 */ char bothFileName[0x14]; // "enemy_both_sob.bin"
    /* 0x11C */ char gcFileName[0x14];   // "enemy_gc_sob.bin"
} UnkRodata_80472390;

extern const UnkRodata_80472390 lbl_80472390;
extern const f32 lbl_805427E4;

void fn_801F06F0(UnkActor_80356A24* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
void fn_80307AC8(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
