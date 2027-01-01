// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x240 - 0x18];
    /* 0x240 */ s32 unk_0x240; // picks the sound
    /* 0x244 */ s32 unk_0x244; // picks the effects
    /* 0x248 */ u8 unk_0x248[0x24C - 0x248];
    /* 0x24C */ u8 unk_0x24C;
} UnkActor;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x40];
    /* 0x40 */ s32 unk_0x40;
} UnkScene;

extern const s32 lbl_8046D808[4]; /* params of 'KMRI' by unk_0x244 */
extern const f32 lbl_80540D58;    /* 8.0f */
extern const f32 lbl_80540D5C;
extern const f32 lbl_80540D60;
extern const f32 lbl_80540D64;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0D20(UnkActor* actor, u32 soundId);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_802C86A8(UnkActor* self, u8 playSound) {
    if (!self->unk_0x24C) {
        return;
    }

    if (self->mLayer >= 8) {
        Vec3f pos;
        s32 params;

        pos.x = lbl_80540D58 + self->mPos.x;
        pos.y = lbl_80540D58 + self->mPos.y;
        pos.z = lbl_80540D5C;
        params = lbl_8046D808[self->unk_0x244];
        fn_801F9484(fn_801F856C(), 'KMRI', self->mLayer, &pos, params, -1, -1);
    } else if (self->unk_0x244 == 0) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x564, 0, 0, NULL, NULL, 1, lbl_80540D60);
        fn_8013CC50(self->mLayer, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_80540D64);
    } else if (self->unk_0x244 == 1) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x59, 1, 0, NULL, NULL, 1, lbl_80540D64);
        fn_8013CC50(self->mLayer, &self->mPos, 0x5A, 1, 0, NULL, NULL, 1, lbl_80540D64);
        fn_8013CC50(self->mLayer, &self->mPos, 0x5B, 1, 0, NULL, NULL, 1, lbl_80540D64);
    } else if (self->unk_0x244 == 2) {
        if (fn_802D6A9C()->unk_0x40 == 0x11) {
            fn_8013CC50(self->mLayer, &self->mPos, 0xAD, 1, 0, NULL, NULL, 1, lbl_80540D64);
            fn_8013CC50(self->mLayer, &self->mPos, 0xB1, 1, 0, NULL, NULL, 1, lbl_80540D64);
            fn_8013CC50(self->mLayer, &self->mPos, 0xB2, 1, 0, NULL, NULL, 1, lbl_80540D64);
        } else {
            fn_8013CC50(self->mLayer, &self->mPos, 0xAD, 1, 0, NULL, NULL, 1, lbl_80540D64);
            fn_8013CC50(self->mLayer, &self->mPos, 0xAF, 1, 0, NULL, NULL, 1, lbl_80540D64);
            fn_8013CC50(self->mLayer, &self->mPos, 0xB0, 1, 0, NULL, NULL, 1, lbl_80540D64);
        }
    } else if (self->unk_0x244 == 3) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x99, 1, 0, NULL, NULL, 1, lbl_80540D64);
        fn_8013CC50(self->mLayer, &self->mPos, 0x9A, 1, 0, NULL, NULL, 1, lbl_80540D64);
    }

    if (playSound == TRUE) {
        if (self->unk_0x240 == 0) {
            fn_801F0E34(self, 0x30003, 0);
        }
        if (self->unk_0x240 == 2) {
            fn_801F0D20(self, 0x42);
        }
        if (self->unk_0x240 == 3) {
            fn_801F0D20(self, 3);
        }
    }
}
