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
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x228];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkActor;

typedef struct UnkEffect UnkEffect;

extern const u16 lbl_80472820[17]; /* effect ids */
extern const f32 lbl_805429BC;     /* 0.0f */
extern const f32 lbl_805429C0;
extern const f32 lbl_805429C4;
extern const f32 lbl_805429C8;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline void createEffects(UnkActor* self, const Vec3f* pos) {
    s32 i;

    for (i = 0; i < 17; i++) {
        fn_8013CC50(self->mLayer, pos, lbl_80472820[i], 1, 1, NULL, NULL, 1, lbl_805429C8);
    }
}

void fn_8035EC98(UnkActor* self) {
    if (self->unk_0x234 == 0) {
        Vec3f pos;
        int i;

        pos.x = lbl_805429C0;
        pos.y = lbl_805429C4;
        pos.z = lbl_805429BC;

        for (i = 0; i < 17; i++) {
            fn_8013CC50(self->mLayer, &pos, getEffectId(i), 1, 1, NULL, NULL, 1, lbl_805429C8);
        }

        fn_801F0E34(self, 0x30087, 0);
        self->unk_0x234 = 20;
        self->unk_0x230++;
    }
}
