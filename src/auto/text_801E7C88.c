// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkEntry_804CA358 {
    /* 0x00 */ u8 unk_0x0[0x78];
} UnkEntry_804CA358; /* size 0x78 */

typedef struct UnkStruct_804CA358 {
    /* 0x00 */ UnkEntry_804CA358 mEntries[2];
    /* 0xF0 */ u8 mCurrent;
} UnkStruct_804CA358;

typedef struct UnkActor_801E7C88 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f unk_0x18;
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x60 - 0x30];
    /* 0x060 */ UnkBox unk_0x60;
    /* 0x070 */ UnkBox unk_0x70;
    /* 0x080 */ UnkBox unk_0x80;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x11C - 0xB4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ u32 unk_0x230; /* flags */
} UnkActor_801E7C88;

extern const f32 lbl_8053F5F0;
extern const f32 lbl_8053F5F4;

void fn_801D0ED0(UnkActor_801E7C88* self);
UnkStruct_804CA358* fn_801E9AFC(void);
void fn_801EA75C(UnkEntry_804CA358* entry, u32 id, u8 arg2, u8 arg3, s32 layer, const Vec3f* pos);
f32 fn_80210AF8(s32 index); /* y offset */
f32 fn_80210B34(s32 index); /* x offset */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)src;

    *(__vec2x32float__*)dst = xy;
    dst->z = z;
}

static inline void UnkStruct_804CA358_add(UnkStruct_804CA358* self, u32 id, u8 arg2, u8 arg3, s32 layer,
                                          const Vec3f* pos) {
    fn_801EA75C(&self->mEntries[self->mCurrent], id, arg2, arg3, layer, pos);
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_801E7C88(UnkActor_801E7C88* self) {
    u8 arg3;
    u32 id;
    s32 arg2;
    s32 layer;
    UnkStruct_804CA358* table;

    fn_801D0ED0(self);
    if ((self->unk_0x90 >> 23) & 1) {
        s32 direction = (self->unk_0x90 >> 21) & 3;

        self->unk_0x24.x += fn_80210B34(direction);
        self->unk_0x24.y += fn_80210AF8(direction);
        Vec3f_copy(&self->mPos, &self->unk_0x24);
        Vec3f_copy(&self->unk_0x18, &self->unk_0x24);
    }
    UnkBox_set(&self->unk_0x60, lbl_8053F5F0, lbl_8053F5F0, lbl_8053F5F4, lbl_8053F5F4);
    self->unk_0x70.left = self->unk_0x60.left;
    self->unk_0x70.top = self->unk_0x60.top;
    self->unk_0x70.right = self->unk_0x60.right;
    self->unk_0x70.bottom = self->unk_0x60.bottom;
    UnkBox_set(&self->unk_0x80, lbl_8053F5F0, lbl_8053F5F0, lbl_8053F5F4, lbl_8053F5F4);
    self->unk_0xB0 = 0;
    self->unk_0x230 |= 0x100;

    arg3 = self->unk_0x90;
    id = self->unk_0x90 >> 24;
    if (arg3 == 0) {
        arg2 = (self->unk_0x90 >> 16) & 0x1F;
    } else {
        arg2 = 0;
    }
    layer = self->mLayer;
    table = fn_801E9AFC();
    fn_801EA75C(&table->mEntries[table->mCurrent], id, arg2, arg3, layer, &self->mPos);
    self->unk_0x11C = 0;
}
