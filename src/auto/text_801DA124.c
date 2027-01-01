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

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; /* layers 0-7 */
    /* 0xDC */ UnkBox unk_0xDC; /* layers 8 and up */
} UnkScene;

/* See text_801DA7C0.c */
typedef struct UnkAnim_801DA7C0 {
    /* 0x00 */ s32 pattern;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 step;
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 flags;
} UnkAnim_801DA7C0;

typedef struct UnkList_801DAEAC UnkList_801DAEAC; /* see text_801DAEAC.c */

#pragma cplusplus on

/* See text_801DA504.c */
struct UnkClass_801DA504 {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos); /* is the position blocked? */

    Vec2f& getPoint(u32 index) { return unk_0x2D4[index]; }

    /* 0x000 vtable */
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x60 - 0x30];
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
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x196 - 0x118];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197;
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2A8 - 0x25C];
    /* 0x2A8 */ UnkAnim_801DA7C0 mAnim;
    /* 0x2C0 */ u8 unk_0x2C0[0x2D0 - 0x2C0];
    /* 0x2D0 */ f32 unk_0x2D0;       /* y of the floor below the actor */
    /* 0x2D4 */ Vec2f unk_0x2D4[12]; /* points to move to: 3 rows of 4 */
};

#pragma cplusplus on

extern "C" {
extern const f32 lbl_8053F1CC; /* 0.0f */
extern const f32 lbl_8053F1D8; /* 1.0f */
extern const f32 lbl_8053F1DC; /* -1.0f */
extern const f32 lbl_8053F1E4; /* 32.0f */
extern const f32 lbl_8053F1E8; /* 0.5f */
extern const f32 lbl_8053F1F4; /* 80.0f */
extern const f32 lbl_8053F1F8; /* 16.0f */
extern const f32 lbl_8053F228; /* -24.0f */
extern const f32 lbl_8053F22C; /* 120.0f */
extern const f32 lbl_8053F230; /* 48.0f */

void fn_801CCCC4(Vec2f* pos); /* moves pos to the center of its tile */
void fn_801D0ED0(UnkClass_801DA504* self);
void fn_801DA9E8(UnkAnim_801DA7C0* self, s32 pattern, s32 mode); /* starts the pattern */
UnkList_801DAEAC* fn_801DAC6C(void);
void fn_801DAF44(UnkList_801DAEAC* self, s32 value);
void fn_801E63D8(UnkClass_801DA504* self);
UnkScene* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void fn_801DA124(UnkClass_801DA504* self);
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

/* Sets a row of 4 points, from left to right */
static inline void setPointRow(UnkClass_801DA504* self, s32 first, f32 x, f32 y) {
    s32 column;

    for (column = 0; column < 4; column++) {
        Vec2f_set(&self->unk_0x2D4[first + column], x, y);
        x += lbl_8053F1F4;
    }
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();
    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

void fn_801DA124(UnkClass_801DA504* self) {
    Vec2f pos;
    Vec3f point;
    const UnkBox* box;
    f32 left;
    f32 y;
    f32 stepY;
    s32 row;
    s32 column;

    fn_801D0ED0(self);
    self->unk_0x60.x = lbl_8053F1D8;
    self->unk_0x60.y = lbl_8053F1D8;
    self->unk_0x68.x = lbl_8053F1DC;
    self->unk_0x68.y = lbl_8053F1DC;
    self->unk_0x70.x = self->unk_0x60.x;
    self->unk_0x70.y = self->unk_0x60.y;
    self->unk_0x78.x = self->unk_0x68.x;
    self->unk_0x78.y = self->unk_0x68.y;
    self->unk_0x80.x = lbl_8053F1D8;
    self->unk_0x80.y = lbl_8053F1D8;
    self->unk_0x88.x = lbl_8053F1DC;
    self->unk_0x88.y = lbl_8053F1DC;
    self->unk_0xB0 = 0x40004;
    self->unk_0x98 = 2;
    self->mFlags |= 0x2A0;
    self->unk_0x108 = 140;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x114 = 0;
    self->unk_0x196 = 1;

    /* Finds the floor */
    box = getLayerBox(self->mLayer);
    Vec2f_set(&pos, self->mPos.x, self->mPos.y);
    while (pos.y < box->bottom) {
        Vec3f_set(&point, pos.x, pos.y, lbl_8053F1CC);
        if (self->unkVirtual_0x4C(self->mLayer, &point)) {
            fn_801CCCC4(&pos);
            pos.y += lbl_8053F228;
            break;
        }
        pos.y += lbl_8053F1F8;
    }
    self->unk_0x2D0 = pos.y;

    left = self->unk_0x24.x - lbl_8053F22C;
    y = lbl_8053F1E4 + self->unk_0x24.y;
    stepY = lbl_8053F1E8 * (self->unk_0x2D0 - lbl_8053F230 - y);
    for (row = 0; row < 3; row++) {
        f32 x = left;

        for (column = 0; column < 4; column++) {
            Vec2f_set(&self->getPoint(row * 4 + column), x, y);
            x += lbl_8053F1F4;
        }
        y += stepY;
    }

    self->mState = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F1CC;
    self->unk_0x258 = lbl_8053F1CC;
    fn_801DA9E8(&self->mAnim, 0, 2);
    fn_801E63D8(self);
    fn_801DAF44(fn_801DAC6C(), self->unk_0x198);
    fn_802D7440(fn_802D6A9C(), 0);
}
