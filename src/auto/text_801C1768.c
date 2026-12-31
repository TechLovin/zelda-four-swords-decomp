// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x60];
    /* 0x2B0 */ void* unk_0x2B0;
    /* 0x2B4 */ u8 unk_0x2B4[0xC];
    /* 0x2C0 */ void* unk_0x2C0[5];
} UnkActor;

extern const u16 lbl_80469424[5]; /* effect ids 0x3FC-0x400 */
extern const u16 lbl_8053EDB8[4]; /* effect ids 0x401-0x404 */
extern f32 lbl_8053EDC0;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801EE434(void* arg0);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_801C1768(UnkActor* self) {
    s32 i;

    for (i = 0; i < 5; i++) {
        self->unk_0x2C0[i] = fn_8013CC50(self->mLayer, &self->mPos, lbl_80469424[i], 0, 0, NULL, NULL, 1, lbl_8053EDC0);
    }
    for (i = 0; i < 4; i++) {
        fn_8013CC50(self->mLayer, &self->mPos, lbl_8053EDB8[i], 0, 0, NULL, NULL, 1, lbl_8053EDC0);
    }
    fn_801EE434(self->unk_0x2B0);
    self->unk_0x2B0 = NULL;
    fn_801F0E34(self, 0x50049, 0);
    self->unk_0x24C = 0;
    self->unk_0x248 = 4;
}
