// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* Same object as in text_8021FAB8.c. */
typedef struct UnkStruct_8021F924 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ Vec3f unk_0x08;
    /* 0x14 */ Vec3f unk_0x14;
    /* 0x20 */ Vec3f unk_0x20;
    /* 0x2C */ f32 unk_0x2C;
    /* 0x30 */ f32 unk_0x30; /* emitter scale */
    /* 0x34 */ JPABaseEmitter* unk_0x34[3];
} UnkStruct_8021F924;

extern const u16 lbl_8053FDD0[3]; /* effect ids: 0x3CC, 0x3CD, 0x3CE */
extern const f32 lbl_8053FDE8;
extern const f32 lbl_8053FDEC;
extern const f32 lbl_8053FDF0;
extern const f32 lbl_8053FDF4;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_8021F9AC(UnkStruct_8021F924* __restrict self, const Vec3f* __restrict pos) {
    s32 i;

    self->unk_0x08.x = pos->x;
    self->unk_0x08.y = pos->y;
    self->unk_0x08.z = pos->z;
    Vec3f_set(&self->unk_0x14, self->unk_0x08.x, self->unk_0x08.y, lbl_8053FDE8 + self->unk_0x08.z);
    Vec3f_set(&self->unk_0x20, self->unk_0x08.x, lbl_8053FDF0 + self->unk_0x08.y, lbl_8053FDEC + self->unk_0x08.z);
    self->unk_0x2C = lbl_8053FDF4 + self->unk_0x08.z;
    self->unk_0x04 = 0;
    self->unk_0x00 = 1;
    for (i = 0; i < 3; i++) {
        self->unk_0x34[i] = fn_8013CC50(0, &self->unk_0x08, lbl_8053FDD0[i], 0, 0, NULL, NULL, 1, self->unk_0x30);
    }
}
