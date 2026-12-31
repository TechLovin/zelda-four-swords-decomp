// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
} UnkBox; // size 0x10

typedef struct UnkEffect UnkEffect;
typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

typedef struct UnkActor_802101C0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ f32 mScaleX;
    /* 0x058 */ f32 mScaleY;
    /* 0x05C */ u8 unk_0x05C[0x60 - 0x5C];
    /* 0x060 */ UnkBox unk_0x60;
    /* 0x070 */ UnkBox unk_0x70;
    /* 0x080 */ UnkBox unk_0x80;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection; /* 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2AC - 0x25C];
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0; /* id passed to fn_8043D67C */
    /* 0x2B4 */ UnkEffect* mEffect;
} UnkActor_802101C0;

extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_8053FAA4; /* 0.0f */
extern const f32 lbl_8053FAB0;
extern const f32 lbl_8053FAB4;

void fn_801D0ED0(UnkActor_802101C0* self);
void fn_80210990(UnkActor_802101C0* self, s32 direction, UnkBox* box);
f32 fn_80210AF8(s32 index); /* y offset */
f32 fn_80210B34(s32 index); /* x offset */
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 arg1, s32 arg2, s32 arg3);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_802101C0(UnkActor_802101C0* self) {
    Vec3f pos;

    fn_801D0ED0(self);
    self->mDirection = self->unk_0x90 & 3;
    self->unk_0x2AC = (self->unk_0x90 >> 2) & 0x1F;
    self->unk_0x2B0 = ((self->unk_0x90 >> 7) & 1) ? 0x1C1 : 0x1A8;
    fn_80210990(self, self->mDirection, &self->unk_0x60);
    UnkBox_set(&self->unk_0x80, lbl_8053FAB0, lbl_8053FAB0, lbl_8053FAB4, lbl_8053FAB4);
    self->unk_0xB0 = 0x40004;
    self->unk_0x230 |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053FAA4;
    self->unk_0x258 = lbl_8053FAA4;
    fn_8043D67C(lbl_8053AED0, self->unk_0x2B0, 0, 0);
    Vec3f_set(&pos, self->mPos.x + self->mScaleX * fn_80210B34(self->mDirection),
              self->mPos.y + self->mScaleY * fn_80210AF8(self->mDirection), lbl_8053FAA4);
    self->mEffect = fn_8013CC50(self->mLayer, &pos, 0x260, 0, 2, NULL, NULL, 1, lbl_8053FAB0);
}
