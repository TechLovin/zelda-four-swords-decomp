// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80319870 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x23C - 0x19C];
    /* 0x23C */ s32 unk_0x23C; /* the low two bits select the sprite file */
    /* 0x240 */ u8 pad_0x240[0x25C - 0x240];
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 pad_0x260[0x26C - 0x260];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270;
} UnkActor_80319870;

const char lbl_80471638[] = "enemy_both_sob.bin";
const char lbl_8047164C[] = "enemy_both2_sob.bin";
const char lbl_80471660[] = "enemy_gc_sob.bin";
extern const f32 lbl_80541900;

void fn_801F06F0(UnkActor_80319870* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_80307AC8(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void fn_80319870(UnkActor_80319870* self) {
    if (self->unk_0x270) {
        switch (self->unk_0x23C & 3) {
        case 1:
            fn_801F06F0(self, "enemy_both_sob.bin", self->unk_0x26C + self->unk_0x25C, lbl_80541900, lbl_80541900, NULL, 7);
            fn_80307AC8(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x26C + self->unk_0x25C, 0, 0, -1);
            break;
        case 2:
            fn_801F06F0(self, "enemy_both2_sob.bin", self->unk_0x26C + self->unk_0x25C, lbl_80541900, lbl_80541900, NULL, 7);
            fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x26C + self->unk_0x25C, 0, 2, -1, 0, 0, 0);
            break;
        case 3:
            fn_801F06F0(self, "enemy_gc_sob.bin", self->unk_0x26C + self->unk_0x25C, lbl_80541900, lbl_80541900, NULL, 7);
            break;
        }
    }
}
