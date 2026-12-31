// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkActor_8030F9E4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u8 unk_0x090[0xB8 - 0x90];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x110 - 0xBC];
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ u8 unk_0x114[0x1A4 - 0x114];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246;
    /* 0x247 */ u8 unk_0x247;
    /* 0x248 */ u8 unk_0x248;
    /* 0x249 */ u8 unk_0x249;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
} UnkActor_8030F9E4;

extern const Vec3f lbl_80471368[4]; /* half a unit in each direction */
extern const f32 lbl_8054173C;      /* 0.0f */
extern const f32 lbl_80541740;
extern const f32 lbl_8054174C;
extern const f32 lbl_80541760; /* -4.0f */
extern const f32 lbl_80541768;
extern const f32 lbl_8054176C;
extern const f32 lbl_80541770;
extern const f32 lbl_80541774;

u8 fn_801F2618(UnkActor_8030F9E4* actor, Vec3f* normal, s32 arg2);
s32 fn_80230CFC(s32 index);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_8030F9E4(UnkActor_8030F9E4* self) {
    s32 i;

    Vec3f_set(&self->unk_0x03C, lbl_8054173C, lbl_8054173C, lbl_8054173C);
    UnkRect_set(&self->unk_0x060, lbl_80541768, lbl_80541768, lbl_8054176C, lbl_8054176C);
    UnkRect_set(&self->unk_0x080, lbl_80541760, lbl_80541760, lbl_80541770, lbl_80541770);
    self->unk_0x1A4 = 0;
    self->unk_0x0B8 = 2;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x240 = -1;
    self->unk_0x245 = 0;
    self->unk_0x246 = 0;
    self->unk_0x247 = 0;
    self->unk_0x248 = 0;
    self->unk_0x249 = 0;
    self->unk_0x23C = -1;
    self->unk_0x244 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;

    /* push the actor out of the wall */
    i = 0;
    while (fn_801F2618(self, NULL, 0)) {
        const Vec3f* offset = &lbl_80471368[fn_80230CFC(self->unk_0x110) ^ 1];

        self->mPos.x += lbl_8054174C * offset->x;
        self->mPos.y += lbl_8054174C * offset->y;
        if (++i > 8) {
            break;
        }
    }
    UnkRect_set(&self->unk_0x080, lbl_80541774, lbl_80541774, lbl_80541740, lbl_80541740);
}
