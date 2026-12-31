// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2f;

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f;

typedef struct UnkRect {
    /* 0x0 */ UnkVec2f min;
    /* 0x8 */ UnkVec2f max;
} UnkRect;

typedef struct UnkStruct_8012A8C0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x60 - 0x8];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x25C - 0x19C];
    /* 0x25C */ UnkVec3f unk_0x25C[6];
} UnkStruct_8012A8C0;

void fn_80239914(UnkRect* rect, s32 arg1, s32 arg2);

static inline void UnkRect_set(UnkRect* rect, const UnkVec2f* min, UnkVec2f max) {
    rect->min = *min;
    rect->max = max;
}

#pragma use_lmw_stmw on
void fn_8012A8C0(UnkStruct_8012A8C0* self) {
    UnkRect rect;
    UnkRect base;
    s32 i;

    rect.min.x = base.min.x = self->unk_0x060.min.x;
    rect.min.y = base.min.y = self->unk_0x060.min.y;
    rect.max.x = base.max.x = self->unk_0x060.max.x;
    rect.max.y = base.max.y = self->unk_0x060.max.y;
    for (i = 0; i < 6; i++) {
        rect.min.x += self->unk_0x25C[i].x;
        rect.min.y += self->unk_0x25C[i].y;
        rect.max.x += self->unk_0x25C[i].x;
        rect.max.y += self->unk_0x25C[i].y;
        fn_80239914(&rect, self->unk_0x004, self->unk_0x198);
        UnkRect_set(&rect, &base.min, base.max);
    }
}
