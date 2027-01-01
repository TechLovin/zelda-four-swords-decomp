// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x80];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x258 - 0x90];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x268 - 0x25C];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x290 - 0x26C];
    /* 0x290 */ f32 unk_0x290;
} UnkActor;

extern UnkBox lbl_8050ADF8[4];
extern UnkBox lbl_8050AE38[5][2];
extern const f32 lbl_80542604;

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);

u8 fn_803502CC(UnkActor* self) {
    f32 left = self->unk_0x080.left;
    f32 top = self->unk_0x080.top;
    f32 right = self->unk_0x080.right;
    f32 bottom = self->unk_0x080.bottom;

    if (self->unk_0x258 == 4) {
        s32 i;

        for (i = 0; i < 4; i++) {
            const UnkBox* box = &lbl_8050ADF8[i];

            self->unk_0x080.left = box->left;
            self->unk_0x080.top = box->top;
            self->unk_0x080.right = box->right;
            self->unk_0x080.bottom = box->bottom;
            if (self->unk_0x268 == 0 || self->unk_0x268 == 1) {
                self->unk_0x080.bottom -= lbl_80542604;
            } else {
                self->unk_0x080.top += self->unk_0x290;
                self->unk_0x080.bottom += self->unk_0x290;
            }
            if (fn_801F2618(self, NULL, 0) == TRUE) {
                self->unk_0x080.left = left;
                self->unk_0x080.top = top;
                self->unk_0x080.right = right;
                self->unk_0x080.bottom = bottom;
                return TRUE;
            }
        }
    } else if (self->unk_0x258 >= 0x10 && self->unk_0x258 <= 0x14) {
        s32 i;

        for (i = 0; i < 2; i++) {
            const UnkBox* box = &lbl_8050AE38[self->unk_0x258 - 0x10][i];

            self->unk_0x080.left = box->left;
            self->unk_0x080.top = box->top;
            self->unk_0x080.right = box->right;
            self->unk_0x080.bottom = box->bottom;
            if (self->unk_0x268 == 0 || self->unk_0x268 == 1) {
                self->unk_0x080.bottom -= lbl_80542604;
            } else {
                self->unk_0x080.top += self->unk_0x290;
                self->unk_0x080.bottom += self->unk_0x290;
            }
            if (fn_801F2618(self, NULL, 0) == TRUE) {
                self->unk_0x080.left = left;
                self->unk_0x080.top = top;
                self->unk_0x080.right = right;
                self->unk_0x080.bottom = bottom;
                return TRUE;
            }
        }
    } else {
        return fn_801F2618(self, NULL, 0);
    }

    self->unk_0x080.left = left;
    self->unk_0x080.top = top;
    self->unk_0x080.right = right;
    self->unk_0x080.bottom = bottom;
    return FALSE;
}
