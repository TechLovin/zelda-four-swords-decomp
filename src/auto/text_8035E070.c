// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8035E070 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x21C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
} UnkActor_8035E070;

extern const f32 lbl_80542990; /* 1234.0f */
extern const f32 lbl_80542994; /* 0.31f, move speed */
extern const f32 lbl_80542998; /* 1810.0f */
extern const f32 lbl_8054299C; /* 1260.0f */

u8 fn_8035C15C(UnkActor_8035E070* self, s32 sequence);
void fn_8035C1C4(UnkActor_8035E070* self, s32 sequence, s32 arg2);

void fn_8035E070(UnkActor_8035E070* self) {
    if (self->unk_0x234 != 0) {
        if (self->unk_0x234 == 1 && self->unk_0x238 == 0) {
            fn_8035C1C4(self, 5, 0x9B);
        }
    } else if (self->unk_0x238 == 0) {
        if (fn_8035C15C(self, 5) == TRUE) {
            fn_8035C1C4(self, 5, 0x9B);
        }
        if (self->mPosX >= lbl_80542990) {
            self->mPosX -= lbl_80542994;
        } else {
            self->mPosX = lbl_80542990;
            fn_8035C1C4(self, 6, 0x9B);
            self->unk_0x238++;
            self->unk_0x234 = 0x10;
        }
    } else if (self->unk_0x238 == 1) {
        if (fn_8035C15C(self, 6) == TRUE) {
            fn_8035C1C4(self, 6, 0x9B);
        }
        if (self->mPosY < lbl_80542998) {
            self->mPosY += lbl_80542994;
        } else {
            self->mPosY = lbl_80542998;
            fn_8035C1C4(self, 4, 0x9B);
            self->unk_0x238++;
            self->unk_0x234 = 0x10;
        }
    } else {
        if (fn_8035C15C(self, 4) == TRUE) {
            fn_8035C1C4(self, 4, 0x9B);
        }
        if (self->mPosX < lbl_8054299C) {
            self->mPosX += lbl_80542994;
        } else {
            self->mPosY = lbl_80542998;
            fn_8035C1C4(self, 4, 0x9B);
            self->unk_0x238 = 0;
            self->unk_0x230++;
            self->unk_0x234 = 0x16F;
        }
    }
}
