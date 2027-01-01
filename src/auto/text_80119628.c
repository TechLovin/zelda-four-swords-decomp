// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_80119628 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 unk_0x02;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 mAlpha;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
} UnkStruct_80119628;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053C798;
extern const f32 lbl_8053C7A0;
extern const f32 lbl_8053C7B0;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

// Same code as fn_80119958
static inline void reset(UnkStruct_80119628* self) {
    self->unk_0x00 = 0;
    self->unk_0x01 = 0;
    self->unk_0x02 = 0;
    self->unk_0x04 = 0;
    self->unk_0x08 = 0;
    self->unk_0x0C = 0;
    self->mAlpha = lbl_8053C798;
    self->unk_0x18 = lbl_8053C798;
    self->unk_0x1C = 0;
    self->unk_0x20 = 0;
    self->unk_0x24 = 0;
    self->unk_0x28 = 0;
    self->unk_0x10 = 0;
}

void fn_80119628(UnkStruct_80119628* self) {
    Vec3f pos;

    switch (lbl_8053AAF8->unk_0x4C) {
        case 9:
        case 0x16:
            return;
    }

    if (self->unk_0x00 == 0) {
        return;
    }

    if (self->unk_0x01 != 0) {
        if (self->unk_0x02 != 0) {
            self->unk_0x10--;
            if (self->unk_0x10 <= 0) {
                self->unk_0x01 = 0;
            }
        }
        return;
    }

    self->unk_0x04++;
    switch (self->unk_0x1C) {
        case 0:
            if (self->unk_0x02 != 0 && self->unk_0x10 > 0) {
                self->unk_0x01 = 1;
            }
            self->mAlpha -= self->unk_0x18;
            break;
        case 1:
            self->mAlpha += self->unk_0x18;
            break;
        case 2:
            if (self->unk_0x24 == 2 && self->unk_0x04 == self->unk_0x08 / 2) {
                pos.x = lbl_8053C798;
                pos.y = lbl_8053C798;
                pos.z = lbl_8053C798;
                fn_8013CC50(0, &pos, 0x3EC, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
                fn_8013CC50(0, &pos, 0x3ED, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
                fn_8013CC50(0, &pos, 0x3EE, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
                fn_8013CC50(0, &pos, 0x3EF, 0, 0, NULL, NULL, 1, lbl_8053C7A0);
            }
            if (self->unk_0x04 >= self->unk_0x08 / 2 + 1) {
                if (self->unk_0x02 != 0 && self->unk_0x10 > 0) {
                    self->unk_0x01 = 1;
                } else {
                    self->mAlpha -= self->unk_0x18;
                }
            } else {
                self->mAlpha += self->unk_0x18;
            }
            break;
    }

    if (self->mAlpha >= lbl_8053C7B0) {
        self->mAlpha = lbl_8053C7B0;
    } else if (self->mAlpha <= lbl_8053C798) {
        self->mAlpha = lbl_8053C798;
    }

    if (self->unk_0x04 > self->unk_0x08) {
        if (self->unk_0x02 != 0) {
            if (self->unk_0x10 <= 0) {
                reset(self);
            } else {
                self->unk_0x01 = 1;
            }
        } else {
            reset(self);
        }
    }
}
