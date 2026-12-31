// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor_80101DF0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x234 - 0xB4];
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 mAnimTimer;
    /* 0x246 */ u8 mAnimFrame;
} UnkActor_80101DF0;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053C140;

void fn_80100D28(UnkActor_80101DF0* self);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F3668(UnkActor_80101DF0* self);
void fn_801F3D94(UnkActor_80101DF0* self, s32 arg1);
u8 fn_8030C210(void* self, Vec3f* pos);

void fn_80101DF0(UnkActor_80101DF0* self) {
    if (self->unk_0x090 & 0x10000) {
        self->mAnimTimer++;
        if (self->mAnimTimer == 8) {
            self->mAnimFrame++;
            if (self->mAnimFrame == 2) {
                self->mAnimFrame = 0;
            }
            self->mAnimTimer = 0;
        }
        fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
        self->mTimer++;
        if (self->mTimer < 40) {
            if ((self->mTimer & 3) == 0) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x1DA, 0, 1, NULL, NULL, 1, lbl_8053C140);
            }
        } else {
            self->unk_0x240 = 1;
            self->unk_0x0B0 = 0x1100;
            if (self->mTimer == 160) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x1DA, 0, 1, NULL, NULL, 1, lbl_8053C140);
                fn_801F3668(self);
            }
            fn_801F3D94(self, 1);
        }
    } else {
        fn_80100D28(self);
    }
}
