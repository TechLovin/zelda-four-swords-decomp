// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_8034A710 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 unk_0x234;
} UnkActor_8034A710;

extern const char lbl_804720D0[]; // "enemy_both2_sob.bin"
extern const f32 lbl_80542508;    // 1.0f

void fn_801F06F0(UnkActor_8034A710* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

void fn_8034A710(UnkActor_8034A710* self) {
    fn_801F06F0(self, lbl_804720D0, self->unk_0x234 + 0x2DD, lbl_80542508, lbl_80542508, NULL, -1);
    fn_803075AC(self->unk_0x198, self->unk_0x4, &self->mPos, self->unk_0x234 + 0x2DD, 0, 2, -1, 0, 0, 0);
}
