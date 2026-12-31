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

/* Same entries as in text_80208834.c */
typedef struct UnkStruct_80208834 {
    /* 0x00 */ s32 unk_0x0; // actor id
    /* 0x04 */ u8 pad_0x4[0x20];
} UnkStruct_80208834; /* size 0x24 */

typedef struct UnkActor_80208EFC {
    /* 0x000 */ u8 pad_0x0[0x3C];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 pad_0x48[0x248 - 0x48];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_80208244
    /* 0x24C */ u8 pad_0x24C[0x2B0 - 0x24C];
    /* 0x2B0 */ UnkStruct_80208834 unk_0x2B0[4];
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ s32 unk_0x344;
    /* 0x348 */ u8 pad_0x348[0x4];
    /* 0x34C */ u8 unk_0x34C[0x24]; // path state, updated by fn_80209640
} UnkActor_80208EFC;

extern const f32 lbl_8053F918;
extern const f32 lbl_8053F91C;
extern const f32 lbl_8053F920;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80209640(void* self, Vec2f* outDelta);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}
