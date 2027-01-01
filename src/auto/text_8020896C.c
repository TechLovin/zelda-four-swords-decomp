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

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

/* one of the four actors spawned in a row */
typedef struct UnkChild_8020896C {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u8 unk_0x04[0x24 - 0x4];
} UnkChild_8020896C; // size 0x24

typedef struct UnkActor_8020896C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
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
    /* 0x10C */ u8 unk_0x10C[0x198 - 0x10C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2AC - 0x25C];
    /* 0x2AC */ s32 unk_0x2AC; /* 0: children along x, 1: along y */
    /* 0x2B0 */ UnkChild_8020896C unk_0x2B0[4];
    /* 0x340 */ s32 unk_0x340; /* kind, 0-3 */
    /* 0x344 */ u8 unk_0x344;
} UnkActor_8020896C;

/* the spawned 'FOSL' actor */
typedef struct UnkFosl {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ Vec3f unk_0x24;
    /* 0x30 */ u8 unk_0x30[0x94 - 0x30];
    /* 0x94 */ s16 unk_0x94; /* index in the row */
} UnkFosl;

extern const f32 lbl_8053F8E0; /* 0.0f */
extern const f32 lbl_8053F8E4; /* 16.0f */
extern const f32 lbl_8053F8E8; /* 24.0f */
extern const f32 lbl_8053F8F8; /* 1.0f */
extern const f32 lbl_8053F910; /* -1.0f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_8020896C* self);
void fn_801F3604(UnkActor_8020896C* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline UnkFosl* UnkActor_spawnChild(UnkActor_8020896C* self, s32 index, const Vec3f* pos) {
    s32 params = self->unk_0x198;
    const Vec3f* spawnPos;

    if (self->unk_0x340 == 3) {
        spawnPos = &self->mPos;
    } else {
        spawnPos = pos;
    }
    self->unk_0x2B0[index].mId = fn_801F9484(fn_801F856C(), 'FOSL', self->mLayer, spawnPos, params, -1, -1);
    return fn_801F666C(fn_801F856C(), self->unk_0x2B0[index].mId);
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_8020896C(UnkActor_8020896C* self) {
    s32 kind;

    fn_801D0ED0(self);
    self->unk_0x2AC = self->unk_0x90 & 3;
    if (self->unk_0x2AC >= 2 || self->unk_0x2AC < 0) {
        self->unk_0x2AC = fn_801CD664(2);
    }
    kind = (self->unk_0x90 >> 4) & 3;
    if (kind > 3) {
        kind = 3;
    } else if (kind < 0) {
        kind = 0;
    }
    self->unk_0x340 = kind;
    self->unk_0x344 = self->unk_0x90 >> 8;
    UnkRect_set(&self->unk_0x60, lbl_8053F8F8, lbl_8053F8F8, lbl_8053F910, lbl_8053F910);
    self->unk_0x70.left = self->unk_0x60.left;
    self->unk_0x70.top = self->unk_0x60.top;
    self->unk_0x70.right = self->unk_0x60.right;
    self->unk_0x70.bottom = self->unk_0x60.bottom;
    UnkRect_set(&self->unk_0x80, lbl_8053F8F8, lbl_8053F8F8, lbl_8053F910, lbl_8053F910);
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    if (self->unk_0x340 == 0) {
        Vec3f pos;
        f32 stepX;
        f32 stepY;
        s32 i;

        self->unk_0x248 = 2;
        self->unk_0x250 = fn_801CD664(121) + 60;
        fn_801F3604(self);
        Vec3f_copy(&pos, &self->mPos);
        stepX = lbl_8053F8E0;
        stepY = stepX;
        switch (self->unk_0x2AC) {
        case 0:
            pos.x -= lbl_8053F8E8;
            stepX = lbl_8053F8E4;
            break;
        case 1:
            pos.y -= lbl_8053F8E8;
            stepY = lbl_8053F8E4;
            break;
        }
        for (i = 0; i < 4; i++) {
            s32 params = self->unk_0x198;
            const Vec3f* spawnPos;
            UnkFosl* fosl;

            if (self->unk_0x340 == 3) {
                spawnPos = &self->mPos;
            } else {
                spawnPos = &pos;
            }
            self->unk_0x2B0[i].mId = fn_801F9484(fn_801F856C(), 'FOSL', self->mLayer, spawnPos, params, -1, -1);
            fosl = fn_801F666C(fn_801F856C(), self->unk_0x2B0[i].mId);
            if (fosl != NULL) {
                fosl->unk_0x94 = i;
                if (self->unk_0x340 == 3) {
                    Vec3f_copy(&fosl->unk_0x24, &pos);
                }
            }
            pos.x += stepX;
            pos.y += stepY;
        }
    } else {
        self->unk_0x248 = 0;
        self->unk_0x250 = -1;
    }
    self->unk_0x24C = 0;
    self->unk_0x254 = lbl_8053F8E0;
    self->unk_0x258 = lbl_8053F8E0;
}
