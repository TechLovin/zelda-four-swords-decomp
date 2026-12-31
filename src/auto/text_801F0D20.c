// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkActor {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;

u8 fn_8022BB48(s32 id, const Vec3f* pos);
u8 fn_8022BC38(s32 index, s32 layer, const Vec3f* pos);
void fn_803037D4(s32 index, u32 value);
u8 fn_8030381C(s32 index);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_801F0D20(UnkActor* self, u32 soundId) {
    if (soundId == 3 || soundId == 0x42) {
        u8 played;
        s32 i;

        if (self->mLayer >= 8 && !fn_8022BB48(self->mLayer, &self->mPos)) {
            return;
        }

        played = FALSE;
        for (i = 0; i < 4; i++) {
            if ((lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) != 0 && self->mLayer >= 8 &&
                fn_8022BC38(i, self->mLayer, &self->mPos) && fn_8030381C(i)) {
                if (soundId == 3) {
                    fn_803037D4(i, 0xF);
                } else {
                    fn_803037D4(i, 0xE);
                }
                played = TRUE;
            }
        }
        if (played == TRUE) {
            return;
        }
    }
    fn_80458880(lbl_8053AF80, soundId, -1);
}
