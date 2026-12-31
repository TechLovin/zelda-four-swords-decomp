// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_803D69AC {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPlayer; /* -1 if none */
    /* 0x238 */ u8 unk_0x238[0x4];
    /* 0x23C */ s32 mTimer;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241[4]; /* one per player */
} UnkStruct_803D69AC;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AF80;

void fn_801365C8(void* self, u8 arg1);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_80458F9C(void* self, u32 fadeCount);

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7F6 = 0;
    }
}

static inline void setState(UnkStruct_803D69AC* self, s32 state) {
    self->mState = state;
    fn_80458F9C(lbl_8053AF80, 60);
    fn_801365C8(lbl_8053AAF8, 0);
    self->mTimer = 1;
}

void fn_803D69AC(UnkStruct_803D69AC* self) {
    s32 i;

    self->mTimer--;
    requestUnk7F8(lbl_8053AB10->unk_0x24, -1);
    if (self->mTimer <= 0) {
        if (self->mPlayer == -1) {
            setState(self, 4);
        } else {
            for (i = 0; i < 4; i++) {
                if (self->unk_0x241[i] != 0 && (i == self->mPlayer || self->mPlayer == fn_8022F3DC(i))) {
                    fn_80230498(i, fn_8023E724(i), 0x3E, 0xFF, -0x80, -0x80, 1);
                }
            }
            setState(self, 3);
        }
    }
}
