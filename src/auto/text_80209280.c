// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; // area of layers 0-7
} UnkScene;

/* one of the four actors spawned in a row */
typedef struct UnkChild_80209280 {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u8 unk_0x04[0x24 - 0x4];
} UnkChild_80209280; // size 0x24

/* flight across the scene, from one side to the other */
typedef struct UnkPath_80209280 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ Vec2f mStart;
    /* 0x0C */ s32 mSide; // 0: starts at the left, 1: at the right
    /* 0x10 */ s16 unk_0x10;
    /* 0x12 */ s16 unk_0x12;
    /* 0x14 */ Vec2f unk_0x14;
    /* 0x1C */ Vec2f unk_0x1C;
} UnkPath_80209280; // size 0x24

/* same class as in text_80209014.c, built by fn_802095C4 */
typedef struct UnkActor_80209280 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x24 - 0x8];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x60 - 0x30];
    /* 0x060 */ UnkRect unk_0x60;
    /* 0x070 */ UnkRect unk_0x70;
    /* 0x080 */ UnkRect unk_0x80;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x194 - 0x10C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x198 - 0x195];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2AC - 0x25C];
    /* 0x2AC */ s32 unk_0x2AC; /* 0: children along x, 1: along y */
    /* 0x2B0 */ UnkChild_80209280 mChildren[4];
    /* 0x340 */ s32 unk_0x340; /* side it comes from */
    /* 0x344 */ s32 unk_0x344; /* keeps its y if set */
    /* 0x348 */ s32 unk_0x348;
    /* 0x34C */ UnkPath_80209280 mPath;
} UnkActor_80209280;

/* the spawned 'FOBR' actor */
typedef struct UnkFobr {
    /* 0x00 */ u8 unk_0x00[0x94];
    /* 0x94 */ s16 unk_0x94; /* index in the row */
} UnkFobr;

extern const f32 lbl_8053F918; /* 0.0f */
extern const f32 lbl_8053F928; /* 1.0f */
extern const f32 lbl_8053F92C; /* -1.0f */
extern const f32 lbl_8053F930; /* 0.5f */
extern const f32 lbl_8053F934; /* 48.0f */
extern const f32 lbl_8053F938; /* 125.0f */
extern const f32 lbl_8053F93C; /* 100.0f */
extern const f32 lbl_8053F940; /* 24.0f */
extern const f32 lbl_8053F944; /* 16.0f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_80209280* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void UnkPath_init(UnkPath_80209280* self, s32 side) {
    const UnkRect* area = &fn_802D6A9C()->unk_0xCC;
    f32 centerY = 0.5f * (area->top + area->bottom);
    f32 centerX = 0.5f * (area->left + area->right);

    self->unk_0x00 = 0;
    switch (side) {
    case 0:
        self->mStart.x = area->left - 48.0f;
        break;
    case 1:
        self->mStart.x = 48.0f + area->right;
        break;
    }
    self->mStart.y = centerY - 125.0f;
    self->mSide = side;
    self->unk_0x10 = -0x8000;
    self->unk_0x12 = 100;
    if (side == 0) {
        self->unk_0x12 = -self->unk_0x12;
    }
    Vec2f_set(&self->unk_0x14, centerX - 100.0f, centerY);
    Vec2f_set(&self->unk_0x1C, 100.0f + centerX, centerY);
}

static inline void UnkActor_initPath(UnkActor_80209280* self) {
    s32 side = self->unk_0x340 != 0;

    UnkPath_init(&self->mPath, side);
}

static inline void UnkPath_getStart(const UnkPath_80209280* self, Vec2f* pos) {
    if (pos != NULL) {
        pos->x = self->mStart.x;
        pos->y = self->mStart.y;
    }
}

/* spawns the four children in a row along x or y */
static inline void UnkActor_spawnChildren(UnkActor_80209280* self) {
    Vec3f pos;
    f32 stepY;
    f32 stepX;
    s32 i;

    Vec3f_copy(&pos, &self->unk_0x24);
    stepX = lbl_8053F918;
    stepY = stepX;
    switch (self->unk_0x2AC) {
    case 0:
        pos.x -= lbl_8053F940;
        stepX = lbl_8053F944;
        break;
    case 1:
        pos.y -= lbl_8053F940;
        stepY = lbl_8053F944;
        break;
    }
    for (i = 0; i < 4; i++) {
        UnkFobr* child;

        self->mChildren[i].mId = fn_801F9484(fn_801F856C(), 'FOBR', self->mLayer, &pos, self->unk_0x198, -1, -1);
        child = fn_801F666C(fn_801F856C(), self->mChildren[i].mId);
        if (child != NULL) {
            child->unk_0x94 = i;
        }
        pos.x += stepX;
        pos.y += stepY;
    }
}

/* places the actor at the start of its path and spawns the children there */
static inline void UnkActor_start(UnkActor_80209280* self) {
    Vec2f start;
    s32 side = self->unk_0x340 != 0;

    UnkPath_init(&self->mPath, side);
    UnkPath_getStart(&self->mPath, &start);
    self->unk_0x24.x = start.x;
    if (self->unk_0x344 == 0) {
        self->unk_0x24.y = start.y;
    }
    self->unk_0x24.z = lbl_8053F940;
    UnkActor_spawnChildren(self);
}

void fn_80209280(UnkActor_80209280* self) {
    Vec2f start;

    fn_801D0ED0(self);
    self->unk_0x2AC = self->unk_0x90 & 3;
    if (self->unk_0x2AC >= 2 || self->unk_0x2AC < 0) {
        self->unk_0x2AC = fn_801CD664(2);
    }
    self->unk_0x340 = (self->unk_0x90 >> 4) & 3;
    if (self->unk_0x340 >= 2 || self->unk_0x340 < 0) {
        self->unk_0x340 = fn_801CD664(2);
    }
    self->unk_0x344 = (self->unk_0x90 >> 8) & 1;
    self->unk_0x348 = self->unk_0x90 >> 27;
    UnkRect_set(&self->unk_0x60, lbl_8053F928, lbl_8053F928, lbl_8053F92C, lbl_8053F92C);
    self->unk_0x70.left = self->unk_0x60.left;
    self->unk_0x70.top = self->unk_0x60.top;
    self->unk_0x70.right = self->unk_0x60.right;
    self->unk_0x70.bottom = self->unk_0x60.bottom;
    UnkRect_set(&self->unk_0x80, lbl_8053F928, lbl_8053F928, lbl_8053F92C, lbl_8053F92C);
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x194 = 1;
    self->mState = 0;
    self->mTimer = 0;
    self->unk_0x250 = fn_801CD664(1201) + 600;
    self->unk_0x254 = lbl_8053F918;
    self->unk_0x258 = lbl_8053F918;
    UnkPath_init(&self->mPath, self->unk_0x340 != 0);
    UnkPath_getStart(&self->mPath, &start);
    self->unk_0x24.x = start.x;
    if (self->unk_0x344 == 0) {
        self->unk_0x24.y = start.y;
    }
    self->unk_0x24.z = lbl_8053F940;
    UnkActor_spawnChildren(self);
}
