// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} UnkRect;

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkStruct_802BAA0C {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x48];
    /* 0x060 */ UnkRect unk_0x60;
    /* 0x070 */ u8 unk_0x70[0x10];
    /* 0x080 */ UnkRect unk_0x80;
    /* 0x090 */ u8 unk_0x90[0x8];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x1CC];
    /* 0x268 */ s32 unk_0x268;
} UnkStruct_802BAA0C;

extern const f32 lbl_80540B54;
extern const f32 lbl_80540B58;
extern const f32 lbl_80540B5C;

UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void UnkVec3f_set(UnkVec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline f32 UnkRect_getCenterX(const UnkRect* self) {
    return (self->x1 - self->x2) * lbl_80540B54 + self->x2;
}

static inline f32 UnkRect_getCenterY(const UnkRect* self) {
    return (self->y1 - self->y2) * lbl_80540B54 + self->y2;
}

static inline void UnkRect_set(UnkRect* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    self->x1 = x1;
    self->y1 = y1;
    self->x2 = x2;
    self->y2 = y2;
}

static inline void UnkRect_move(UnkRect* self, f32 x, f32 y) {
    self->x1 += x;
    self->y1 += y;
    self->x2 += x;
    self->y2 += y;
}

void fn_802BAA0C(UnkStruct_802BAA0C* __restrict self, UnkRect* __restrict rect) {
    f32 x = (rect->x1 - rect->x2) * lbl_80540B54 + rect->x2;
    f32 y = (rect->y1 - rect->y2) * lbl_80540B54 + rect->y2;
    f32 dx;
    f32 dy;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;

    UnkVec3f_set(&self->mPos, x, y, lbl_80540B58);

    dx = -x;
    dy = -y;
    x1 = rect->x1;
    y1 = rect->y1;
    x2 = rect->x2;
    y2 = rect->y2;
    UnkRect_set(&self->unk_0x60, x1, y1, x2, y2);
    UnkRect_move(&self->unk_0x60, dx, dy);
    UnkRect_set(&self->unk_0x80, x1, y1, x2, y2);
    UnkRect_move(&self->unk_0x80, dx, dy);

    if (self->unk_0x268 == 1 || self->unk_0x268 == 2) {
        s32 layer = self->mLayer;

        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
            if (self->unk_0x98 < 2) {
                self->unk_0x80.y1 += lbl_80540B5C;
                self->unk_0x80.y2 -= lbl_80540B5C;
            } else {
                self->unk_0x80.x1 += lbl_80540B5C;
                self->unk_0x80.x2 -= lbl_80540B5C;
            }
        }
    }
}
