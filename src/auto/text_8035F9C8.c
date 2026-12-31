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
} SinCosEntry; // size 0x8

typedef struct SequenceStep {
    /* 0x0 */ s32 value; /* negative = end of the sequence */
    /* 0x4 */ s32 timer;
} SequenceStep; // size 0x8

typedef struct UnkEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} UnkEmitter;

typedef struct UnkClass_8035F9C8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x234 - 0x11D];
    /* 0x234 */ s32 mStepTimer;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 mStepValue;
    /* 0x240 */ s32 mStepIndex;
    /* 0x244 */ u8 unk_0x244[0x254 - 0x244];
    /* 0x254 */ s16 mAngle;
    /* 0x256 */ u8 unk_0x256[0x264 - 0x256];
    /* 0x264 */ s32 unk_0x264; /* angle turned so far */
    /* 0x268 */ u8 unk_0x268[0x26C - 0x268];
    /* 0x26C */ f32 mRadius;
    /* 0x270 */ u8 unk_0x270[0x2B4 - 0x270];
    /* 0x2B4 */ UnkEmitter* unk_0x2B4;
    /* 0x2B8 */ UnkEmitter* unk_0x2B8;
} UnkClass_8035F9C8;

extern const SequenceStep lbl_804742A8[];
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const f32 lbl_80542A18; /* 3.0f */
extern const f32 lbl_80542A1C; /* 0.2f */
extern const f32 lbl_80542A20; /* 6.28318f, 2 * pi */
extern const f32 lbl_80542A24; /* 65536.0f */
extern const f32 lbl_80542A28; /* 1.3f */
extern const f32 lbl_80542A2C; /* -0.2f */

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void deleteEmitter(UnkEmitter** emitter) {
    UnkEmitter* e = *emitter;
    if (e != NULL) {
        e->mFlags |= 1;
        e->unk_0x24 = 1;
        *emitter = NULL;
    }
}
