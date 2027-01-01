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
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mTimer;
} UnkActor;

extern const f32 lbl_80540F18; /* 0.0f */
extern const f32 lbl_80540F1C; /* 1.0f */

u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_802D2B28(UnkActor* self) {
    s32 type = fn_8022461C(&self->mPos, self->mLayer);

    if (type == 0xD || type == 0x3B || type == 0x39) {
        self->mPos.z = lbl_80540F18;
        Vec3f_set(&self->mVelocity, lbl_80540F18, lbl_80540F18, lbl_80540F18);
        fn_801F0E34(self, 0x30047, 0);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4F3, -1, 1, NULL, NULL, 1, lbl_80540F1C);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4F4, 0, 0, NULL, NULL, 1, lbl_80540F1C);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4F5, 0, 0, NULL, NULL, 1, lbl_80540F1C);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4F6, 0, 0, NULL, NULL, 1, lbl_80540F1C);
        self->unk_0x11C = 0;
    } else {
        if (self->mTimer < 0x50) {
            if (self->mLayer >= 8) {
                Vec3f pos;

                Vec3f_copy(&pos, &self->mPos);
                pos.z = lbl_80540F18;
                fn_801F9484(fn_801F856C(), 'KMRI', self->mLayer, &pos, 0, -1, -1);
            } else {
                fn_8013CC50(self->mLayer, &self->mPos, 0x8A, 1, 0, NULL, NULL, 1, lbl_80540F1C);
                fn_8013CC50(self->mLayer, &self->mPos, 0x8B, 1, 0, NULL, NULL, 1, lbl_80540F1C);
            }
        }
        fn_801F0E34(self, 0x30003, 0);
        self->unk_0x11C = 0;
    }
}
