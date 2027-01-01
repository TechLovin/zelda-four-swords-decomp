// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x98];
    /* 0x98 */ Vec3f mGlobalScl;
    /* 0xA4 */ u8 unk_0xA4[0xC];
    /* 0xB0 */ Vec2f mGlobalPScl;
} JPABaseEmitter;

typedef struct UnkActor_801D7E6C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ Vec2f unk_0x60;
    /* 0x068 */ Vec2f unk_0x68;
    /* 0x070 */ Vec2f unk_0x70;
    /* 0x078 */ Vec2f unk_0x78;
    /* 0x080 */ Vec2f unk_0x80;
    /* 0x088 */ Vec2f unk_0x88;
    /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x114 - 0xB4];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x194 - 0x118];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x270 - 0x234];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ JPABaseEmitter* unk_0x2A8;
    /* 0x2AC */ JPABaseEmitter* unk_0x2AC;
} UnkActor_801D7E6C;

extern const AnimFrame* lbl_8053A140[1];
extern const f32 lbl_8053F1A4; /* -3.0f */
extern const f32 lbl_8053F1A8; /* 3.0f */
extern const f32 lbl_8053F1AC; /* -6.0f */
extern const f32 lbl_8053F1B0; /* 6.0f */
extern const f32 lbl_8053F1B4; /* 1.0f */
extern const f32 lbl_8053F1B8; /* -1.0f */
extern const f32 lbl_8053F1BC; /* 0.0f */
extern const f32 lbl_8053F1C0; /* -0.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801CD2F8(s32 layer);
void fn_801D0ED0(UnkActor_801D7E6C* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

static inline void Vec2f_set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void Vec3f_set(Vec3f* vec, const Vec3f* src) {
    vec->x = src->x;
    vec->y = src->y;
    vec->z = src->z;
}

static inline void JPABaseEmitter_setGlobalScale(JPABaseEmitter* emitter, const Vec3f* scale) {
    Vec3f_set(&emitter->mGlobalScl, scale);
    Vec2f_set(&emitter->mGlobalPScl, scale->x, scale->y);
}

static inline void scaleEmitters(UnkActor_801D7E6C* self) {
    if (self->unk_0x2A8 != NULL) {
        JPABaseEmitter_setGlobalScale(self->unk_0x2A8, &self->mScale);
    }
    if (self->unk_0x2AC != NULL) {
        JPABaseEmitter_setGlobalScale(self->unk_0x2AC, &self->mScale);
    }
}

