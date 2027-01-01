// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x230 - 0x8];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPlayer;
    /* 0x238 */ s32 mFrame;
    /* 0x23C */ s32 mTimer;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241[4]; // per player
} UnkActor;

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

extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AF80;
extern const f32 lbl_80543524; // 1.0f
extern const f32 lbl_80543528;
extern const f32 lbl_8054352C;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80230FD0(s32 index, s32 arg1);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);

#pragma cplusplus on
static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    const __vec2x32float__& srcXY = reinterpret_cast<const __vec2x32float__&>(src->x);

    reinterpret_cast<__vec2x32float__&>(dst->x) = srcXY;
    dst->z = src->z;
}
#pragma cplusplus reset

static inline void requestCameraPlayer(s32 player) {
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;

    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = player;
        camera->unk_0x7F6 = 0;
    }
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7F6 = 0;
    }
}

void fn_803D6730(UnkActor* self) {
    s32 i;

    self->mTimer--;
    requestUnk7F8(lbl_8053AB10->unk_0x24, self->mPlayer);
    if (self->mTimer <= 0) {
        self->mFrame++;
        self->mTimer = 2;
        for (i = 0; i < 4; i++) {
            if (self->unk_0x241[i] != 0 && (i == self->mPlayer || self->mPlayer == fn_8022F3DC(i))) {
                fn_80230498(i, fn_8023E724(i), self->mFrame + 0xDB, 0xFF, -0x80, -0x80, 1);
                if (self->mFrame == 1) {
                    fn_80230FD0(self->mPlayer, 0x10001);
                } else if (self->mFrame == 13) {
                    Vec3f pos;
                    Vec3f pos1;
                    Vec3f pos2;

                    Vec3f_copy(&pos, fn_8023E724(i));
                    Vec3f_set(&pos1, pos.x + lbl_80543528, pos.y - lbl_8054352C, pos.z);
                    fn_8013CC50(self->mLayer, &pos1, 0xCB, 1, 0, NULL, NULL, 1, lbl_80543524);
                    Vec3f_set(&pos2, pos.x + lbl_80543528, pos.y - lbl_8054352C, pos.z);
                    fn_8013CC50(self->mLayer, &pos2, 0xCC, 1, 0, NULL, NULL, 1, lbl_80543524);
                    fn_80230FD0(self->mPlayer, 0x2000E);
                }
            }
        }
        if (self->mFrame == 13) {
            self->mTimer = 130;
            self->mState = 5;
            switch (self->mPlayer) {
            case 0:
                self->unk_0x240 = 0;
                break;
            case 1:
                self->unk_0x240 = 1;
                break;
            case 2:
                self->unk_0x240 = 2;
                break;
            case 3:
                self->unk_0x240 = 3;
                break;
            }
            fn_80458880(lbl_8053AF80, 42, -1);
            fn_80458FF0(lbl_8053AF80, 0x01000027, 1, 0);
        }
    }
}
