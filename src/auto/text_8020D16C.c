// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
} UnkActor;

extern const f32 lbl_8053FA08;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u16 fn_8022461C(Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_80224B88(Vec3f* pos, s32 layer);
u8 fn_80224E88(Vec3f* pos, s32 layer);
u8 fn_8022517C(Vec3f* pos, s32 layer);

/* Plays the sound (and effects) for the tile the actor is on. */
#pragma cplusplus on
extern "C" void fn_8020D16C(UnkActor* self) {
    if (fn_8022461C(&self->mPos, self->mLayer) == 0x39) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x15B, 0, 1, NULL, NULL, 1, lbl_8053FA08);
        fn_8013CC50(self->mLayer, &self->mPos, 0x15C, -1, 0, NULL, NULL, 1, lbl_8053FA08);
        fn_801F0E34(self, 0x400E0, 0);
    } else if (fn_80224B88(&self->mPos, self->mLayer)) {
        fn_801F0E34(self, 0x400E1, 0);
    } else if (fn_8022517C(&self->mPos, self->mLayer)) {
        fn_801F0E34(self, 0x400DF, 0);
    } else if (fn_80224E88(&self->mPos, self->mLayer)) {
        fn_801F0E34(self, 0x50071, 0);
    } else {
        fn_801F0E34(self, 0x4004F, 0);
    }
}
