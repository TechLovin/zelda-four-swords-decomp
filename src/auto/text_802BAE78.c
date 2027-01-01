// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f;

typedef struct UnkEmitter {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4; // flags
} UnkEmitter;

typedef struct UnkActor_802BAE78 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x98 - 0x18];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x9C[0x110 - 0x9C];
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ u8 unk_0x114[0x11C - 0x114];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ UnkEmitter* unk_0x230;
    /* 0x234 */ UnkEmitter* unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x248 - 0x23C];
    /* 0x248 */ UnkVec3f unk_0x248;
    /* 0x254 */ u8 unk_0x254[0x260 - 0x254];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x26C - 0x268];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 unk_0x274[0x291 - 0x274];
    /* 0x291 */ u8 unk_0x291;
} UnkActor_802BAE78;

extern const f32 lbl_80540B50; // 8.0f
extern const f32 lbl_80540B60;
extern const f32 lbl_80540B64;
extern const f32 lbl_80540B68;

u32 fn_80067334(f64 value); /* __cvt_fp2unsigned */
void* fn_8013CC50(s32 layer, const UnkVec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                  f32 scale);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const UnkVec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_802BACE4(UnkActor_802BAE78* self);

static inline void UnkVec3f_copy(UnkVec3f* dst, const UnkVec3f* src) {
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = z;
}

static inline void UnkActor_finish(UnkActor_802BAE78* self) {
    if (self->mLayer < 8) {
        self->unk_0x11C = 0;
    } else {
        self->unk_0x238 = 4;
        self->unk_0x26C = 0;
        self->unk_0x270 = 0;
    }
}
