// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8034AFE8 {
    /* 0x000 */ u8 unk_0x0[0x238];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 unk_0x244;
} UnkActor_8034AFE8;

typedef struct UnkData_804720E8 {
    /* 0x00 */ s32 unk_0x00[4];
    /* 0x10 */ s32 unk_0x10[4][4];
    /* 0x50 */ s32 unk_0x50[4][2];
    /* 0x70 */ s32 unk_0x70[3];
    /* 0x7C */ char unk_0x7C[0x14]; // "enemy_both2_sob.bin"
    /* 0x90 */ char unk_0x90[0x14]; // "enemy_gc_sob.bin"
} UnkData_804720E8;

extern const UnkData_804720E8 lbl_804720E8;
extern const f32 lbl_80542518; // 1.0f

void fn_801F06F0(UnkActor_8034AFE8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

