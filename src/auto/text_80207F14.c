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

/* one of the four actors spawned in a row */
typedef struct UnkChild_80207F14 {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u8 unk_0x04[0x24 - 0x4];
} UnkChild_80207F14; // size 0x24

typedef struct UnkActor_80207F14 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ s32 unk_0x24C; /* frames in the state */
    /* 0x250 */ s32 unk_0x250; /* duration of state 2 */
    /* 0x254 */ u8 unk_0x254[0x2AC - 0x254];
    /* 0x2AC */ s32 unk_0x2AC; /* 0: children along x, 1: along y */
    /* 0x2B0 */ UnkChild_80207F14 mChildren[4];
    /* 0x340 */ s32 unk_0x340; /* what makes the children appear, 0-3 */
    /* 0x344 */ u8 unk_0x344; /* range in tiles */
    /* 0x345 */ u8 unk_0x345; /* players that have been in range, one bit each */
    /* 0x346 */ u16 unk_0x346; /* tile type at mPos */
    /* 0x348 */ u16 unk_0x348; /* tile at mPos */
    /* 0x34A */ u8 unk_0x34A; /* total of the random steps */
} UnkActor_80207F14;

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

u8 fn_801D08B4(UnkActor_80207F14* self, s32 player, const Vec3f* pos, f32 range); /* is the player in range */
u8 fn_801D0B44(UnkActor_80207F14* self, s32 player);
u8 fn_801D0D50(UnkActor_80207F14* self, s32 player, const Vec3f* pos, f32 radius);
void fn_801F3604(UnkActor_80207F14* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80207A60(UnkActor_80207F14* self);
void fn_80208244(UnkActor_80207F14* self, s32 state); /* state setter */
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* is it time for the children to appear */
static inline u8 UnkActor_shouldAppear(UnkActor_80207F14* self) {
    u8 appear = FALSE;
    f32 range = lbl_8053F8E4 * self->unk_0x344;

    switch (self->unk_0x340) {
    case 0:
        appear = TRUE;
        break;
    case 1: {
        s32 i;

        for (i = 0; i < 4; i++) {
            if (fn_801D08B4(self, i, &self->mPos, range)) {
                appear = TRUE;
                break;
            }
        }
        break;
    }
    case 2: {
        s32 i;

        for (i = 0; i < 4; i++) {
            s32 bit = 1 << i;

            if (self->unk_0x345 & bit) {
                if (fn_801D0B44(self, i) && !fn_801D0D50(self, i, &self->mPos, range)) {
                    appear = TRUE;
                    break;
                }
            } else if (fn_801D08B4(self, i, &self->mPos, range)) {
                self->unk_0x345 |= bit;
            }
        }
        break;
    }
    case 3:
        if (self->unk_0x346 != fn_8022461C(&self->mPos, self->mLayer) ||
            self->unk_0x348 != fn_80226850(&self->mPos, self->mLayer)) {
            appear = TRUE;
        }
        break;
    }
    return appear;
}

/* spawns the four children in a row along x or y */
static inline void UnkActor_spawnChildren(UnkActor_80207F14* self) {
    Vec3f pos;
    f32 stepY;
    f32 stepX;
    const Vec3f* spawnPos;
    s32 params;
    s32 i;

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
        UnkFosl* fosl;

        params = self->unk_0x198;
        if (self->unk_0x340 == 3) {
            spawnPos = &self->mPos;
        } else {
            spawnPos = &pos;
        }
        self->mChildren[i].mId = fn_801F9484(fn_801F856C(), 'FOSL', self->mLayer, spawnPos, params, -1, -1);
        fosl = fn_801F666C(fn_801F856C(), self->mChildren[i].mId);
        if (fosl != NULL) {
            fosl->unk_0x94 = i;
            if (self->unk_0x340 == 3) {
                Vec3f_copy(&fosl->unk_0x24, &pos);
            }
        }
        pos.x += stepX;
        pos.y += stepY;
    }
}

void fn_80207F14(UnkActor_80207F14* self) {
    u8 appear;
    f32 range;
    s32 i;

    fn_80207A60(self);
    switch (self->unk_0x248) {
    case 0:
        appear = FALSE;
        range = lbl_8053F8E4 * self->unk_0x344;
        switch (self->unk_0x340) {
        case 0:
            appear = TRUE;
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                if (fn_801D08B4(self, i, &self->mPos, range)) {
                    appear = TRUE;
                    break;
                }
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                s32 bit = 1 << i;

                if (self->unk_0x345 & bit) {
                    if (fn_801D0B44(self, i) && !fn_801D0D50(self, i, &self->mPos, range)) {
                        appear = TRUE;
                        break;
                    }
                } else if (fn_801D08B4(self, i, &self->mPos, range)) {
                    self->unk_0x345 |= bit;
                }
            }
            break;
        case 3:
            if (self->unk_0x346 != fn_8022461C(&self->mPos, self->mLayer) ||
                self->unk_0x348 != fn_80226850(&self->mPos, self->mLayer)) {
                appear = TRUE;
            }
            break;
        }
        if (appear) {
            fn_801F3604(self);
            UnkActor_spawnChildren(self);
            fn_80208244(self, 1);
        }
        break;
    case 1:
        break;
    case 2:
        if (self->unk_0x24C >= self->unk_0x250) {
            if (!(self->unk_0x230 & 0x2000) && self->unk_0x34A >= 5) {
                fn_80208244(self, 4);
            } else {
                fn_80208244(self, 3);
            }
        }
        break;
    }
}
