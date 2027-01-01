// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect UnkEffect;

typedef struct Actor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ s32 mState;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x24C - 0x244];
    /* 0x24C */ UnkEffect* unk_0x24C;
    /* 0x250 */ UnkEffect* unk_0x250;
} Actor; // size unknown

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ s32 unk_0x8; // frame
} UnkClass_8011921C; // size unknown

extern const f32 lbl_8053C7B8;

BOOL fn_801184F0(UnkClass_8011921C* self, u8 resetInstance);
UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_802D6A9C(void);
void fn_802D9FF4(void* self, s32 arg1, s32 arg2);
void fn_802DA8DC(void* self);

void fn_8011AAD0(Actor* self) {
    switch (self->mState) {
        case 2:
        case 4:
            break;
        case 3:
            if (fn_8011921C()->unk_0x8 >= 120) {
                fn_801184F0(fn_8011921C(), FALSE);
                fn_802D9FF4(fn_802D6A9C(), self->unk_0x238, self->unk_0x23C);
                fn_802DA8DC(fn_802D6A9C());
                self->mState = 4;
            }
            break;
        case 0:
            if (fn_8011921C()->unk_0x8 >= 1150) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x4D7, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x4D8, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x4D9, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x4DA, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x4DB, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x4DC, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x4DD, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                if (self->unk_0x24C == NULL) {
                    self->unk_0x24C = fn_8013CC50(self->mLayer, &self->mPos, 0x4DE, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                }
                if (self->unk_0x250 == NULL) {
                    self->unk_0x250 = fn_8013CC50(self->mLayer, &self->mPos, 0x4DF, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                }
                self->unk_0x240 = 180;
                self->mState = 1;
            }
            break;
        case 1:
            if (fn_8011921C()->unk_0x8 >= 1940) {
                self->unk_0x240 = 120;
                self->mState = 2;
            }
            break;
    }
}
