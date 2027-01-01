// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x4C];
    /* 0x4C */ s32 unk_0x4C; /* mode */
    /* 0x50 */ u8 unk_0x50[0x7E - 0x50];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x82 - 0x80];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8; // size unknown here

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ Vec3f unk_0x14;
    /* 0x0020 */ u8 unk_0x20[0x3B4 - 0x20];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x464 - 0x3B8];
    /* 0x0464 */ s32 unk_0x464;
    /* 0x0468 */ u8 unk_0x468[0x494 - 0x468];
    /* 0x0494 */ s32 unk_0x494; /* countdown */
    /* 0x0498 */ u8 unk_0x498[0xBF8 - 0x498];
    /* 0x0BF8 */ s32 unk_0xBF8; /* upper limit of unk_0xBFC */
    /* 0x0BFC */ s32 unk_0xBFC;
    /* 0x0C00 */ u8 unk_0xC00[0xCFC - 0xC00];
    /* 0x0CFC */ u8 unk_0xCFC;
    /* 0x0CFD */ u8 unk_0xCFD;
    /* 0x0CFE */ u8 unk_0xCFE[0xD10 - 0xCFE];
    /* 0x0D10 */ Vec3f unk_0xD10;
    /* 0x0D1C */ u8 unk_0xD1C[0xD2C - 0xD1C];
    /* 0x0D2C */ u8 unk_0xD2C; /* 0xD10 is set */
    /* 0x0D2D */ u8 unk_0xD2D;
    /* 0x0D2E */ u8 unk_0xD2E[0xD34 - 0xD2E];
    /* 0x0D34 */ u8 unk_0xD34;
    /* 0x0D35 */ u8 unk_0xD35;
    /* 0x0D36 */ u8 unk_0xD36[0x1240 - 0xD36];
    /* 0x1240 */ s32 unk_0x1240; /* state */
    /* 0x1244 */ s32 unk_0x1244; /* requested state */
    /* 0x1248 */ u8 unk_0x1248[0x124D - 0x1248];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer; // size unknown here

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8054028C; /* 0.0f */

void* fn_801F856C(void);
s32 fn_801F7A08(void* manager, u32 type); /* first actor id with that name, -1 if none */
u8 fn_8022E438(s32 index, s32 otherIndex);
void fn_80236350(s32 index);
void fn_802363DC(s32 index);
u8 fn_80236890(void);
u8 fn_80236AB4(s32 index);
u8 fn_80236B50(s32 index);
s32 fn_802376D8(s32 index);
u8 fn_80239D38(void);
s32 fn_80240644(UnkPlayer* player); /* leader of a player */
u8 fn_80240808(UnkPlayer* player);  /* has a leader */
s32 fn_802417CC(UnkPlayer* player);
u8 fn_80243194(UnkPlayer* player, s32 otherIndex);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state */
u8 fn_8025F448(UnkPlayer* player);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u8 isState33Or34(UnkPlayer* self) {
    if (self->unk_0x1244 == 0x33 || self->unk_0x1240 == 0x33 || self->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

static inline void addHealth(UnkPlayer* self, s32 amount) {
    s32 old;

    if (!lbl_8053AAF8->unk_0x7F && (lbl_8053AAF8->unk_0x82 & (u8)(1 << self->mIndex)) &&
        (self->unk_0xBFC <= 0 || isState33Or34(self))) {
        return;
    }
    old = self->unk_0xBFC;
    self->unk_0xBFC++;
    if (self->unk_0xBFC == old) {
        while (TRUE) {
        }
    }
    self->unk_0xBFC = old;
    if (fn_80240808(self)) {
        self->unk_0xBFC = fn_802376D8(fn_80240644(self));
    } else {
        self->unk_0xBFC += amount;
    }
    if (self->unk_0xBFC > self->unk_0xBF8) {
        self->unk_0xBFC = self->unk_0xBF8;
    }
    self->unk_0xD35 = 0;
}

static inline u8 isMode7(UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == 7;
}

void fn_8027057C(UnkPlayer* self) {
    s32 i;
    s32 amount;
    s32 old;

    if (!lbl_8053AAF8->unk_0x7F && (lbl_8053AAF8->unk_0x82 & (u8)(1 << self->mIndex))) {
        return;
    }
    if (lbl_8053AAF8->unk_0x7E && fn_80236890()) {
        return;
    }
    if (self->unk_0xD2D == 1) {
        return;
    }

    if (self->unk_0xD2C == 1) {
        self->unk_0x124D = 0;
        if (!fn_80251AEC(self, 0)) {
            return;
        }
        amount = fn_802417CC(self) - 4;
        if (self->unk_0xD35 == 0) {
            if (lbl_8053AAF8->unk_0x7F || !(lbl_8053AAF8->unk_0x82 & (u8)(1 << self->mIndex)) ||
                (self->unk_0xBFC > 0 && !isState33Or34(self))) {
                old = self->unk_0xBFC;
                self->unk_0xBFC++;
                if (self->unk_0xBFC == old) {
                    while (TRUE) {
                    }
                }
                self->unk_0xBFC = old;
                if (fn_80240808(self)) {
                    self->unk_0xBFC = fn_802376D8(fn_80240644(self));
                } else {
                    self->unk_0xBFC += amount;
                }
                if (self->unk_0xBFC > self->unk_0xBF8) {
                    self->unk_0xBFC = self->unk_0xBF8;
                }
            }
        }
        self->unk_0xD35 = 0;
        self->unk_0x464 = 180;
        self->unk_0xD2C = 0;
        Vec3f_copy(&self->mPos, &self->unk_0xD10);
        self->mLayer = 0;
        self->unk_0xCFC = 0;
        return;
    }

    if (self->unk_0xCFD == 1 && self->mPos.z <= lbl_8054028C && self->unk_0x14.z > lbl_8054028C &&
        lbl_8053AAF8->unk_0x7E) {
        for (i = 0; i < 4; i++) {
            if (fn_80243194(self, i)) {
                fn_802363DC(i);
            }
        }
        return;
    }

    if (self->unk_0xD35 == 1) {
        self->unk_0x124D = 0;
        if (fn_80251AEC(self, 0x34)) {
            self->unk_0xCFC = 0;
            self->unk_0xD34 = 1;
        }
        return;
    }

    if (isMode7(lbl_8053AAF8) && lbl_8053AAF8->unk_0x7F && lbl_8053AAF8->unk_0x7E && !fn_8025F448(self) &&
        !fn_80239D38() && self->unk_0x494 > 0) {
        self->unk_0x494--;
        if (self->unk_0x494 == 0) {
            if (fn_801F7A08(fn_801F856C(), 'TNGL') >= 0) {
                self->unk_0x494 = 1;
                return;
            }
            self->unk_0xCFC = 0;
            for (i = 0; i < 4; i++) {
                if (fn_8022E438(self->mIndex, i) && fn_80236B50(i) && !fn_80236AB4(i)) {
                    fn_80236350(i);
                }
            }
        }
    }
}
