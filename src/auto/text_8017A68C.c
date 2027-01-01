// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

// Same actor as in text_8017AE18.c (init) and text_8017A4AC.c (draw)
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x11C - 0x9C];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState; // 0: appearing, 1: flying, 2: stopped
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 mFrameTimer;
    /* 0x240 */ s32 mMoveTimer;
    /* 0x244 */ s32 mLifeTimer;
    /* 0x248 */ s32 mFrame;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ s32 unk_0x254; // animation frame drawn
    /* 0x258 */ s32 mPlayer;
    /* 0x25C */ s32 unk_0x25C;
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern s32 lbl_804A10A0[];         // animation frames while appearing, 3 per direction
extern s32 lbl_804A1100[];         // animation frames afterwards, 3 per direction
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AC98;
extern const f32 lbl_8053DC78; // 1.0f
extern const f32 lbl_8053DC7C; // 8.0f
extern const f32 lbl_8053DC80; // 5.0f
extern const f32 lbl_8053DC84; // 0.0f
extern const f32 lbl_8053DC88; // -5.0f

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_801F2A10(UnkActor* self, s32 player, s32 arg2, u8 arg3, u8 arg4);
u8 fn_801F2B20(UnkActor* self, s32 arg1);
u16 fn_801F6874(s32 direction); // direction to angle
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_802A20F0(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 arg4, s32 arg5);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

// Hit effect on the map, or a 'HTMK' actor on layers 8 and up
static inline void UnkActor_createHitMark(UnkActor* self) {
    s32 layer = self->mLayer;

    if (layer < 8) {
        fn_8013CC50(layer, &self->mPos, 0x339, 0, 1, NULL, NULL, 1, lbl_8053DC78);
    } else {
        fn_801F9484(fn_801F856C(), 'HTMK', layer, &self->mPos, 0, -1, -1);
    }
}
