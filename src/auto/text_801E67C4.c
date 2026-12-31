// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} AnimPlayer;

typedef struct UnkStruct_801E6A84 {
    /* 0x00 */ s32 mState;
    /* 0x04 */ s32 mTimer;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ u8 unk_0xC[4]; /* per player */
    /* 0x10 */ AnimPlayer mAnim;
} UnkStruct_801E6A84;

extern void* lbl_8053AAF8;
extern void* lbl_8053AF80;
extern const f32 lbl_8053F5B0;
extern const f32 lbl_8053F5B4;
extern const f32 lbl_8053F5B8;

void fn_80136798(void* self, s32 arg1, s32 arg2);
s32 fn_80138A30(void* self);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
s32 fn_8022F3DC(s32 player);
u8 fn_8022F514(s32 player);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80230FD0(s32 index, s32 arg1);
u8 fn_802349EC(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
void* fn_802D6A9C(void);
void fn_802D9FF4(void* self, s32 arg1, s32 arg2);
void fn_80458F04(void* self, u32 arg1);
void fn_80458F9C(void* self, u32 fadeCount);

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_801E67C4(UnkStruct_801E6A84* self, s32 state) {
    switch (state) {
        case 1: {
            s32 j;

            self->unk_0xC[0] = 0;
            self->unk_0xC[1] = 0;
            self->unk_0xC[2] = 0;
            self->unk_0xC[3] = 0;
            s32 count = fn_80138A30(lbl_8053AAF8);
            for (s32 i = 0; i < count; i++) {
                if (fn_8023F264(i) && !fn_8022F514(i)) {
                    self->unk_0xC[i] = 1;
                }
                for (j = i + 1; j < 4; j++) {
                    if (fn_8023F264(j) && fn_8022F514(j) && i == fn_8022F3DC(j) && !fn_802349EC(j)) {
                        self->unk_0xC[j] = 1;
                    }
                }
            }
            for (s32 i = 0; i < 4; i++) {
                if (self->unk_0xC[i]) {
                    fn_80230498(i, fn_8023E724(i), 0x3E, 0xFF, -0x80, -0x80, 1);
                }
            }
            fn_80458F9C(lbl_8053AF80, 0);
            fn_80458F04(lbl_8053AF80, 0x01000001);
            break;
        }
        case 2:
            fn_801D22DC(&self->mAnim, 0, 0, 0);
            for (s32 i = 0; i < 4; i++) {
                if (self->unk_0xC[i]) {
                    fn_80230FD0(i, 0x10001);
                }
            }
            break;
        case 3:
            for (s32 i = 0; i < 4; i++) {
                if (self->unk_0xC[i]) {
                    Vec3f* playerPos = fn_8023E724(i);
                    Vec3f pos;

                    pos.x = playerPos->x;
                    pos.y = playerPos->y;
                    pos.z = playerPos->z;
                    pos.x += lbl_8053F5B0;
                    pos.y += lbl_8053F5B4;
                    fn_8013CC50(fn_8023DE58(i), &pos, 0xCB, 1, 0, 0, 0, 1, lbl_8053F5B8);
                    fn_8013CC50(fn_8023DE58(i), &pos, 0xCC, 1, 0, 0, 0, 1, lbl_8053F5B8);
                    fn_80230FD0(i, 0x2000E);
                }
            }
            break;
        case 4:
            if (self->unk_0x8 == 0) {
                fn_802D9FF4(fn_802D6A9C(), 9, 0);
                fn_80136798(lbl_8053AAF8, 13, 0);
            }
            break;
    }
    self->mTimer = 0;
    self->mState = state;
}
#pragma cplusplus reset
