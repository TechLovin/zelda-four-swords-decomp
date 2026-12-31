// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; /* per layer */
} UnkScene;

typedef struct UnkTarget_802828A8 UnkTarget_802828A8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x374];
    /* 0x374 */ Vec3f unk_0x374;
    /* 0x380 */ u8 unk_0x380[0x3B4 - 0x380];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0xD8C - 0x3B8];
    /* 0xD8C */ s32 unk_0xD8C; /* actor id, -1 when unset */
    /* 0xD90 */ u8 unk_0xD90;
} UnkActor;

extern const f32 lbl_80540360; /* 0.0f */

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
UnkScene* fn_802D6A9C(void);
f32 fn_801080B8(UnkTarget_802828A8* self);
void fn_802828A8(UnkActor* self) {
    s32 layer;
    UnkTarget_802828A8* target = fn_801F666C(fn_801F856C(), self->unk_0xD8C);

    if (target != NULL) {
        layer = self->mLayer;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
            Vec3f_set(&self->unk_0x374, lbl_80540360, -fn_801080B8(target), lbl_80540360);
        } else {
            Vec3f_set(&self->unk_0x374, lbl_80540360, lbl_80540360, fn_801080B8(target));
        }
    }
    self->unk_0xD8C = -1;
    self->unk_0xD90 = 0;
}
