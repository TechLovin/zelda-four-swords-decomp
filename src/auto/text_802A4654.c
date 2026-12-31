// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x21C];
    /* 0x234 */ s32 unk_0x234;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern const s32 lbl_8046C658[7][4]; /* x offsets */
extern const s32 lbl_8046C6C8[7][4]; /* y offsets */
extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_8030C210(void* self, Vec3f* pos);

void fn_802A4654(UnkActor* self) {
    f32 x = self->mPos.x;
    f32 y = self->mPos.y;
    f32 z = self->mPos.z;
    int i;

    for (i = 0; i < 4; i++) {
        self->mPos.x = x + lbl_8046C658[self->unk_0x234][i];
        self->mPos.y = y + lbl_8046C6C8[self->unk_0x234][i];
        fn_801F0E34(self, 0x30084, 0);
        fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
    }
    self->mPos.x = x;
    self->mPos.y = y;
    self->mPos.z = z;
}
