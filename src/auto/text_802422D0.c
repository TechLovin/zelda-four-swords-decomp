// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define TRAIL_LENGTH 49

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x0[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
} UnkScene;

typedef struct UnkKey {
    /* 0x000 */ u8 unk_0x0[0x1A0];
    /* 0x1A0 */ u32 mName;
} UnkKey;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x38 - 0x14];
    /* 0x0038 */ Vec3f mTrail[TRAIL_LENGTH];  // trail of positions
    /* 0x0284 */ u8 unk_0x284[TRAIL_LENGTH];  // whether each trail position has z > 0
    /* 0x02B5 */ u8 unk_0x2B5[0x2C4 - 0x2B5];
    /* 0x02C4 */ Vec3f unk_0x2C4;
    /* 0x02D0 */ u8 unk_0x2D0[0x344 - 0x2D0];
    /* 0x0344 */ Vec3f mVelocity;
    /* 0x0350 */ u8 unk_0x350[0x368 - 0x350];
    /* 0x0368 */ Vec3f unk_0x368;
    /* 0x0374 */ u8 unk_0x374[0x3B4 - 0x374];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x454 - 0x3B8];
    /* 0x0454 */ u8 unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0xCB0 - 0x455];
    /* 0x0CB0 */ Vec3f unk_0xCB0;
    /* 0x0CBC */ u8 unk_0xCBC[0xD1C - 0xCBC];
    /* 0x0D1C */ Vec3f unk_0xD1C;
    /* 0x0D28 */ u8 unk_0xD28[0xD54 - 0xD28];
    /* 0x0D54 */ s32 unk_0xD54;
    /* 0x0D58 */ u8 unk_0xD58[0xD68 - 0xD58];
    /* 0x0D68 */ s32 mActorId;
    /* 0x0D6C */ u32 mActorName;
    /* 0x0D70 */ u8 unk_0xD70[0xD88 - 0xD70];
    /* 0x0D88 */ s32 unk_0xD88; // actor ID, negative for none
    /* 0x0D8C */ u8 unk_0xD8C[0x1216 - 0xD8C];
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x122C - 0x1217];
    /* 0x122C */ s32 unk_0x122C;
} UnkPlayer;

#pragma cplusplus on

extern "C" {
extern s32 lbl_8053A190;       // player index
extern const f32 lbl_80540034; // 0.0f

void* fn_801F856C(void); // actor manager
void* fn_801F666C(void* manager, s32 id);
Vec3f* fn_8023E724(s32 player); // the player's position
void fn_802422D0(UnkPlayer* self);
void fn_8024B2E0(UnkPlayer* player);
bool fn_8025F448(UnkPlayer* player);
bool fn_8025F500(UnkPlayer* player);
void fn_80270948(UnkPlayer* player, const Vec3f* pos);
bool fn_80270A8C(UnkPlayer* player);
void fn_802C1D30(UnkKey* key, const Vec3f* pos, s32 layer);
UnkScene* fn_802D6A9C(void);
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline bool UnkBox_contains(const UnkBox* box, const Vec3f* pos) {
    return pos->x >= box->x0 && pos->y >= box->y0 && pos->x < box->x1 && pos->y < box->y1;
}

/* same code as fn_80248604 */
static inline void resetTrail(UnkPlayer* player) {
    s32 i;

    if (player->unk_0x1216 != 0) {
        return;
    }
    if (player->unk_0x454 != 0) {
        fn_8024B2E0(player);
        return;
    }
    for (i = 0; i < TRAIL_LENGTH; i++) {
        player->mTrail[i].x = player->mPos.x;
        player->mTrail[i].y = player->mPos.y;
        player->mTrail[i].z = player->mPos.z;
        if (player->mPos.z > lbl_80540034) {
            player->unk_0x284[i] = 1;
        } else {
            player->unk_0x284[i] = 0;
        }
    }
}

static inline UnkKey* getKey(s32 id) {
    return (UnkKey*)fn_801F666C(fn_801F856C(), id);
}

static inline void dropKey(UnkKey* key, UnkPlayer* player) {
    Vec3f pos;

    Vec3f_copy(&pos, &player->mPos);
    fn_802C1D30(key, &pos, player->mLayer);
}

void fn_802422D0(UnkPlayer* self) {
    if (fn_80270A8C(self) && !fn_8025F448(self)) {
        fn_80270948(self, fn_8023E724(lbl_8053A190));
    } else {
        UnkBox box = fn_802D6A9C()->unk_0xCC;

        if (self->mLayer >= 8 || !UnkBox_contains(&box, &self->mPos)) {
            self->mPos.x = fn_8023E724(lbl_8053A190)->x;
            self->mPos.y = fn_8023E724(lbl_8053A190)->y;
            self->mLayer = 0;
        }
    }

    Vec3f_copy(&self->unk_0x2C4, &self->mPos);
    Vec3f_copy(&self->unk_0xCB0, &self->unk_0x2C4);
    Vec3f_copy(&self->unk_0xD1C, &self->unk_0xCB0);
    Vec3f_set(&self->mVelocity, lbl_80540034, lbl_80540034, lbl_80540034);
    Vec3f_set(&self->unk_0x368, lbl_80540034, lbl_80540034, lbl_80540034);
    self->unk_0xD54 = 10;

    if (!self->unk_0x1216) {
        if (self->unk_0x454) {
            fn_8024B2E0(self);
        } else {
            s32 i;

            for (i = 0; i < TRAIL_LENGTH; i++) {
                self->mTrail[i].x = self->mPos.x;
                self->mTrail[i].y = self->mPos.y;
                self->mTrail[i].z = self->mPos.z;
                if (self->mPos.z > lbl_80540034) {
                    self->unk_0x284[i] = TRUE;
                } else {
                    self->unk_0x284[i] = FALSE;
                }
            }
        }
    }

    if (fn_8025F500(self) && self->mActorName == 'KEY0') {
        UnkKey* key = getKey(self->mActorId);
        if (key != NULL) {
            dropKey(key, self);
        }
    } else {
        s32 id = self->unk_0xD88;
        if (id >= 0) {
            UnkKey* key = getKey(id);
            if (key != NULL && key->mName == 'KEY0') {
                dropKey(key, self);
            }
        }
    }
    self->unk_0x122C = 5;
}
