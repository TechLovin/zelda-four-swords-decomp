// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkScene UnkScene;
typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ f32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
} UnkActor;

extern const f32 lbl_80540C7C;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);
void fn_802D6C10(UnkScene* scene, Vec2f pos, u32 id);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

void fn_802C1DFC(UnkActor* self) {
    s32 layer = self->mLayer;
    Vec2f pos;
    u32 id;

    if (layer >= 8) {
        fn_801F9484(fn_801F856C(), 'KMRI', layer, &self->mPos, 0, -1, -1);
    } else {
        fn_8013CC50(layer, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_80540C7C);
    }
    pos.x = self->unk_0x230;
    pos.y = self->unk_0x234;
    id = self->unk_0x238;
    fn_802D6C10(fn_802D6A9C(), pos, id);
    self->unk_0x11C = 0;
}
