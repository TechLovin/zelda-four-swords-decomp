// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkEffect UnkEffect;

typedef struct UnkScene {
    /* 0x000 */ u8 unk_0x000[0x171];
    /* 0x171 */ u8 unk_0x171;
} UnkScene;

typedef struct UnkActor_802CCAB4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ UnkEffect* unk_0x230;
    /* 0x234 */ UnkEffect* unk_0x234;
    /* 0x238 */ UnkEffect* unk_0x238;
    /* 0x23C */ UnkEffect* unk_0x23C;
    /* 0x240 */ s32 mState;
    /* 0x244 */ s32 mTimer;
} UnkActor_802CCAB4;

extern void* lbl_8053AC98;
extern const f32 lbl_80540DD4; /* 8.0f */
extern const f32 lbl_80540DD8; /* 1.0f */
extern const f32 lbl_80540DDC; /* -8.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 layer, u16 tile);
UnkScene* fn_802D6A9C(void);

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_802CCAB4(UnkActor_802CCAB4* self) {
    self->unk_0x230 = NULL;
    self->unk_0x234 = NULL;
    self->unk_0x238 = NULL;
    self->unk_0x23C = NULL;
    UnkRect_set(&self->unk_0x060, -8.0f, -8.0f, 8.0f, 8.0f);

    if (fn_802D6A9C()->unk_0x171 == 0) {
        fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0xAF);
        self->mState = 2;
        {
            Vec3f pos;

            setVec3f(&pos, 8.0f + self->mPos.x, 8.0f + self->mPos.y, self->mPos.z);
            self->unk_0x230 = fn_8013CC50(self->mLayer, &pos, 0x426, 1, 0, NULL, NULL, 1, 1.0f);
        }
        {
            Vec3f pos;

            setVec3f(&pos, 8.0f + self->mPos.x, 8.0f + self->mPos.y, self->mPos.z);
            self->unk_0x234 = fn_8013CC50(self->mLayer, &pos, 0x427, 1, 0, NULL, NULL, 1, 1.0f);
        }
    } else {
        self->mState = 0;
        {
            Vec3f pos;

            setVec3f(&pos, 8.0f + self->mPos.x, 8.0f + self->mPos.y, self->mPos.z);
            self->unk_0x238 = fn_8013CC50(self->mLayer, &pos, 0x42D, 1, 0, NULL, NULL, 1, 1.0f);
        }
        {
            Vec3f pos;

            setVec3f(&pos, 8.0f + self->mPos.x, 8.0f + self->mPos.y, self->mPos.z);
            self->unk_0x23C = fn_8013CC50(self->mLayer, &pos, 0x42E, 1, 0, NULL, NULL, 1, 1.0f);
        }
    }
    self->mTimer = 15;
}
