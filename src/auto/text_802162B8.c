// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other;
        z = other.z;
        *(__vec2x32float__*)this = xy;
    }
}; // size 0xC
typedef struct Vec3f Vec3f;
#pragma cplusplus reset

typedef struct UnkAnim_8021BFA8 {
    /* 0x0 */ s32 mFrame;
    /* 0x4 */ u32 mIndex;
    /* 0x8 */ s32 mTimer;
} UnkAnim_8021BFA8; // size 0xC

/* moves a player's sprite to the corner of the screen */
typedef struct UnkStruct_802162B8 {
    /* 0x0 */ u8 mActive;
    /* 0x1 */ u8 mRequested;
    /* 0x2 */ u8 mTimer;
    /* 0x4 */ UnkAnim_8021BFA8 mAnim;
} UnkStruct_802162B8;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ f32 mLeft;
    /* 0xD0 */ f32 mTop;
} UnkScene;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053FBD8; // 16.0f
extern const f32 lbl_8053FBDC; // 17.5f
extern const f32 lbl_8053FBE0; // 32.0f
extern const f32 lbl_8053FBE4; // 1.0f
extern const f32 lbl_8053FBE8; // 0.0f

s32 fn_8021BFA8(UnkAnim_8021BFA8* self);
u8 fn_8022E438(s32 index, s32 otherIndex);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_802308E0(s32 player);
u16 fn_8023CBC0(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);

#pragma cplusplus on
/* moves value to target in `remaining` equal steps */
static inline void approach(f32* value, f32 target, f32 remaining) {
    if (remaining < lbl_80539D44[0]) {
        *value = target;
    } else {
        *value += lbl_8053FBE4 / remaining * (target - *value);
    }
}

/* sprite of a player, or of its leader if it follows one */
static inline u16 getPlayerSprite(s32 player) {
    if (fn_8022F514(player)) {
        player = fn_8022F3DC(player);
    }
    return fn_8023CBC0(player);
}

static inline void UnkStruct_802162B8_draw(UnkStruct_802162B8* self, s32 player, s32 row) {
    s32 i;
    u16 sprite = getPlayerSprite(player);
    f32 offsetY = lbl_8053FBD8 * (lbl_8053FBDC + row);

    for (i = 0; i < 4; i++) {
        if (fn_8022E438(i, player)) {
            Vec3f pos(*fn_8023E724(player));

            if (row < 0) {
                fn_80230498(i, &pos, sprite, 0xFF, -0x80, -0x80, 1);
            } else if (self->mTimer == 30) {
                fn_80230498(i, &pos, sprite, 0xFF, -0x80, -0x80, 1);
            } else {
                UnkScene* scene = fn_802D6A9C();
                f32 y = scene->mTop + offsetY;
                f32 remaining = self->mTimer;
                f32 x = lbl_8053FBE0 + scene->mLeft;

                approach(&pos.x, x, remaining);
                approach(&pos.y, y, remaining);
                approach(&pos.z, lbl_8053FBE8, remaining);
                fn_80230498(i, &pos, self->mAnim.mFrame + 0x33A, 0xFF, -0x80, -0x80, 1);
            }
        }
    }
}

static inline void UnkStruct_802162B8_update(UnkStruct_802162B8* self, s32 player, s32 row) {
    if (self->mActive) {
        if (self->mTimer) {
            fn_8021BFA8(&self->mAnim);
            self->mTimer--;
            if (self->mTimer) {
                UnkStruct_802162B8_draw(self, player, row);
            }
        }
    } else if (self->mRequested && fn_802308E0(player)) {
        self->mActive = TRUE;
        self->mRequested = FALSE;
        self->mTimer = 30;
        UnkStruct_802162B8_draw(self, player, row);
    }
}

extern "C" void fn_802162B8(UnkStruct_802162B8* self, s32 player, s32 row) {
    if (self->mActive) {
        if (self->mTimer) {
            fn_8021BFA8(&self->mAnim);
            self->mTimer--;
            if (self->mTimer) {
                s32 leader = player;
                if (fn_8022F514(player)) {
                    leader = fn_8022F3DC(player);
                }
                u16 sprite = fn_8023CBC0(leader);
                f32 offsetY = lbl_8053FBD8 * (lbl_8053FBDC + row);
                for (s32 i = 0; i < 4; i++) {
                    if (fn_8022E438(i, player)) {
                        Vec3f pos(*fn_8023E724(player));

                        if (row < 0) {
                            fn_80230498(i, &pos, sprite, 0xFF, -0x80, -0x80, 1);
                        } else if (self->mTimer == 30) {
                            fn_80230498(i, &pos, sprite, 0xFF, -0x80, -0x80, 1);
                        } else {
                            UnkScene* scene = fn_802D6A9C();
                            f32 y = scene->mTop + offsetY;
                            f32 remaining = self->mTimer;
                            f32 x = lbl_8053FBE0 + scene->mLeft;

                            if (remaining < lbl_80539D44[0]) {
                                pos.x = x;
                            } else {
                                pos.x += lbl_8053FBE4 / remaining * (x - pos.x);
                            }
                            if (remaining < lbl_80539D44[0]) {
                                pos.y = y;
                            } else {
                                pos.y += lbl_8053FBE4 / remaining * (y - pos.y);
                            }
                            if (remaining < lbl_80539D44[0]) {
                                pos.z = lbl_8053FBE8;
                            } else {
                                pos.z += lbl_8053FBE4 / remaining * (lbl_8053FBE8 - pos.z);
                            }
                            fn_80230498(i, &pos, self->mAnim.mFrame + 0x33A, 0xFF, -0x80, -0x80, 1);
                        }
                    }
                }
            }
        }
    } else if (self->mRequested && fn_802308E0(player)) {
        self->mActive = TRUE;
        self->mRequested = FALSE;
        self->mTimer = 30;
    }
}
