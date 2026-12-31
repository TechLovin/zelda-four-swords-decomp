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

/* Frame sequence, see text_8021C848.c */
typedef struct UnkStruct_8021CBA0 {
    /* 0x00 */ s32 unk_0x00; /* sequence type, 0-2 */
    /* 0x04 */ s32 unk_0x04; /* current value from the sequence */
    /* 0x08 */ s32 unk_0x08; /* frame index */
    /* 0x0C */ s32 unk_0x0C; /* time spent on this frame */
    /* 0x10 */ s32 unk_0x10; /* variant, 0-3 */
    /* 0x14 */ u8 unk_0x14;  /* finished */
} UnkStruct_8021CBA0;

/* One per player, filled in by fn_8021C468 */
typedef struct UnkEntry_8021C468 {
    /* 0x00 */ u8 unk_0x00; /* active */
    /* 0x01 */ u8 unk_0x01; /* finished */
    /* 0x04 */ s32 mPlayer;
    /* 0x08 */ Vec2f unk_0x08; /* start position */
    /* 0x10 */ Vec2f unk_0x10; /* target position */
    /* 0x18 */ Vec3f unk_0x18; /* current position */
    /* 0x24 */ Vec3f unk_0x24; /* velocity */
    /* 0x30 */ UnkStruct_8021CBA0 mAnim;
} UnkEntry_8021C468; // size 0x48

extern const f32 lbl_8053FCF8;
extern const f32 lbl_8053FCFC; /* 0.0f */
extern const f32 lbl_8053FD00;
extern const f32 lbl_8053FD04;
extern const f32 lbl_8053FD08;

u8 fn_8021C848(UnkStruct_8021CBA0* self);
void fn_8021CA70(UnkStruct_8021CBA0* self, s32 type);
s32 fn_8021CB18(const UnkStruct_8021CBA0* self);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
