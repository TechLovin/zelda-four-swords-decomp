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

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef enum UnkState {
    UNK_STATE_7 = 7,
    UNK_STATE_8 = 8,
    UNK_STATE_9 = 9,
    UNK_STATE_10 = 10,
    UNK_STATE_11 = 11,
    UNK_STATE_12 = 12,
    UNK_STATE_22 = 22
} UnkState;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ UnkState unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x7F - 0x50];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkSoundObject UnkSoundObject;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x454 - 0x3B8];
    /* 0x0454 */ u8 unk_0x0454;
    /* 0x0455 */ u8 unk_0x0455[0xBFC - 0x455];
    /* 0x0BFC */ s32 unk_0x0BFC;
    /* 0x0C00 */ u8 unk_0x0C00;
    /* 0x0C01 */ u8 unk_0x0C01[0xD60 - 0xC01];
    /* 0x0D60 */ s32 unk_0x0D60; // another player's index, < 0 if none
    /* 0x0D64 */ u8 unk_0x0D64[0x11EC - 0xD64];
    /* 0x11EC */ s32 unk_0x11EC; // controller index
    /* 0x11F0 */ u8 unk_0x11F0[0x1250 - 0x11F0];
    /* 0x1250 */ UnkSoundObject* unk_0x1250;
    /* 0x1254 */ UnkSoundObject* unk_0x1254;
    /* 0x1258 */ Vec3f unk_0x1258; // position of the sounds
    /* 0x1264 */ s32 unk_0x1264;   // frames since the last sound
    /* 0x1268 */ Vec3f unk_0x1268; // mPos moved into the box of layers 0-7
} UnkPlayer;

#pragma cplusplus on

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

s32 fn_80237774(s32 player);
u8 fn_80270A8C(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
void fn_803037D4(s32 index, s32 arg1);
u8 fn_8030381C(s32 index);
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
void fn_80456154(UnkSoundObject* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline u8 isSoundState(const UnkStruct_8053AAF8* self) {
    u8 result = FALSE;

    if (self->unk_0x4C == UNK_STATE_7 || self->unk_0x4C == UNK_STATE_8 || self->unk_0x4C == UNK_STATE_9 ||
        self->unk_0x4C == UNK_STATE_22 || self->unk_0x4C == UNK_STATE_10 || self->unk_0x4C == UNK_STATE_11) {
        result = TRUE;
    }
    return result;
}

static inline u8 isSoundStateOrC(const UnkStruct_8053AAF8* self) {
    u8 result = FALSE;

    if (self->unk_0x4C == UNK_STATE_7 || self->unk_0x4C == UNK_STATE_8 || self->unk_0x4C == UNK_STATE_9 ||
        self->unk_0x4C == UNK_STATE_22 || self->unk_0x4C == UNK_STATE_10 || self->unk_0x4C == UNK_STATE_11 ||
        self->unk_0x4C == UNK_STATE_12) {
        result = TRUE;
    }
    return result;
}

static inline bool isSoundEnabled(const UnkStruct_8053AAF8* self) {
    if (self->unk_0x7F) {
        return isSoundState(self);
    }
    return isSoundStateOrC(self);
}

/* same body as fn_8024189C */
static inline s32 UnkPlayer_getUnkBFC(UnkPlayer* player) {
    if (player->unk_0x0D60 >= 0) {
        return fn_80237774(player->unk_0x0D60);
    }
    if (player->unk_0x0C00) {
        return 0;
    }
    return player->unk_0x0BFC;
}

/* same body as fn_8024EFF8 */
static inline void UnkPlayer_playSound(UnkPlayer* player, u32 arg1) {
    if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(player->unk_0x11EC)) && fn_8030381C(player->mIndex)) {
        if (arg1 == 4) {
            fn_803037D4(player->mIndex, 4);
            return;
        }
        if (arg1 == 9) {
            fn_803037D4(player->mIndex, 5);
            return;
        }
        if (arg1 == 5) {
            fn_803037D4(player->mIndex, 6);
            return;
        }
    }
    if (player->mLayer >= 8 && fn_8030381C(player->mIndex) && arg1 == 3) {
        fn_803037D4(player->mIndex, 0xF);
    } else {
        fn_80458880(lbl_8053AF80, arg1, player->mIndex);
    }
}

/* same body as fn_8024C378 */
static inline Vec3f* UnkPlayer_getMainPos(UnkPlayer* self) {
    if (self->mLayer == 8) {
        f32 toTop;
        f32 toLeft;
        f32 fromLeft;
        f32 fromTop;
        const UnkBox* box;
        s32 layer;
        UnkScene* scene = fn_802D6A9C();

        toLeft = scene->unk_0xCC.left;
        toTop = scene->unk_0xCC.top;
        layer = self->mLayer;
        scene = fn_802D6A9C();
        if (layer < 8) {
            box = &scene->unk_0xCC;
        } else {
            box = &scene->unk_0xDC;
        }
        fromLeft = box->left;
        fromTop = box->top;
        Vec3f_set(&self->unk_0x1268, &self->mPos);
        self->unk_0x1268.x += toLeft - fromLeft;
        self->unk_0x1268.y += toTop - fromTop;
        return &self->unk_0x1268;
    }
    return &self->mPos;
}

extern "C" void fn_8024E0A0(UnkPlayer* self) {
    self->unk_0x1264++;
    if (self->unk_0x1264 >= 60) {
        self->unk_0x1264 = 0;
        if (isSoundEnabled(lbl_8053AAF8) && !fn_80270A8C(self) && !self->unk_0x0454 &&
            UnkPlayer_getUnkBFC(self) <= 4 && self->unk_0x0D60 < 0) {
            UnkPlayer_playSound(self, 5);
        }
    }
    if (self->mLayer < 8) {
        Vec3f_copy(&self->unk_0x1258, &self->mPos);
    } else {
        Vec3f_copy(&self->unk_0x1258, UnkPlayer_getMainPos(self));
    }
    fn_80456154(self->unk_0x1250);
    fn_80456154(self->unk_0x1254);
}
