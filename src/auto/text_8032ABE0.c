// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size: 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size: 0x10

typedef struct UnkScene {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkScene;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

/* same actor as in text_8032B0A4.c */
typedef struct UnkActor_8032B0A4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Box2f mBox; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x94 - 0x70];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x24C - 0x23C];
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x264 - 0x250];
    /* 0x264 */ s32 mPlayer; /* who picked it up */
    /* 0x268 */ s32 mKind;   /* index into lbl_804719D8 */
    /* 0x26C */ u8 unk_0x26C[0x274 - 0x26C];
    /* 0x274 */ s32 unk_0x274;
} UnkActor_8032B0A4;

extern const s32 lbl_804719D8[]; /* amounts by kind */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8053AED0* lbl_8053AED0;
extern const f32 lbl_80541D8C; /* 6.0f */
extern const f32 lbl_80541D90; /* 1.0f */
extern const f32 lbl_80541D94;

void fn_801F3668(void* actor);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_8022B7C4(s32 player);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
u8 fn_80230188(s32 player);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_802308E0(s32 player);
void fn_80230FD0(s32 index, s32 arg1);
u8 fn_80233DA4(s32 player);
u8 fn_80233E40(s32 player);
u8 fn_80234C5C(s32 player);
u8 fn_80234ECC(s32 player);
void fn_802362C4(s32 player, s32 amount);
u8 fn_80236B50(s32 player);
u8 fn_8023B0F4(s32 player, const Box2f* box, s32 layer, f32 z, u8 arg4);
u8 fn_8023B848(s32 player, const Box2f* box, s32 layer, Vec2f* outPos);
u8 fn_8023B9CC(s32 player, const Box2f* box, s32 layer, Vec2f* outPos, s32 arg4);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023EA28(s32 player);
u8 fn_8023EBB8(s32 player);
u8 fn_8023ED8C(s32 player);
UnkScene* fn_802D6A9C(void);
u8 fn_802D7F40(void* self, s32 arg1);
void fn_802D7F84(void* self, s32 flag, u8 set);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 messageIndex, s32 player, s32 arg3);
void fn_8043D874(UnkClass_8053AED0* self, s32 player, s32 amount, u8 arg3);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Box2f_move(Box2f* box, f32 x, f32 y) {
    box->minX += x;
    box->minY += y;
    box->maxX += x;
    box->maxY += y;
}

static inline void Box2f_setMoved(Box2f* box, const Box2f* src, f32 x, f32 y) {
    box->minX = src->minX;
    box->minY = src->minY;
    box->maxX = src->maxX;
    box->maxY = src->maxY;
    Box2f_move(box, x, y);
}

static inline void UnkActor_spawnPickup(const UnkActor_8032B0A4* self, s32 player, const Vec3f* pos) {
    void* manager = fn_801F856C();
    s32 params = player << 26;

    params = (player << 24) + params;
    params += 0xA00000;
    params = self->mKind + params;
    fn_801F9484(manager, 'IMUP', self->mLayer, pos, params, -1, -1);
}

static inline void UnkActor_setPickedUp(UnkActor_8032B0A4* self, s32 player) {
    self->unk_0x094 = 1;
    self->mPlayer = player;
    self->mState = 3;
    self->unk_0x274 = 0;
    self->unk_0x0B0 = 0;
}

void fn_8032ABE0(UnkActor_8032B0A4* self) {
    s32 player;
    s32 i;
    s32 leader;
    Box2f box;
    Vec3f playerPos;
    Vec3f pos;
    Vec2f center;

    if (self->mState == 0 || self->mState == 6 || self->mState == 1 || self->mState == 2 || self->mState == 9 ||
        self->mState == 13) {
        if (self->unk_0x094 == 2 || (lbl_8053AAF8->unk_0x7E == 1 && self->mTimer <= 0x3D4) ||
            (lbl_8053AAF8->unk_0x7E == 0 && self->mTimer <= 0x320)) {
            player = -1;
            Vec2f_set(&center, self->mPos.x, self->mPos.y);
            Box2f_setMoved(&box, &self->mBox, self->mPos.x, self->mPos.y);

            for (i = 0; i < 4; i++) {
                if (fn_8023B0F4(i, &box, self->mLayer, self->mPos.z, 0) == TRUE &&
                    (!(self->mPos.z > lbl_80541D8C) || self->unk_0x094 == 2) && fn_80230188(i) != TRUE &&
                    fn_80234ECC(i) != TRUE && fn_8023EA28(i) != TRUE) {
                    player = i;
                    break;
                }
            }

            if (player < 0 && (self->mPos.z < lbl_80541D8C || self->unk_0x094 == 2)) {
                for (i = 0; i < 4; i++) {
                    if (!fn_80230188(i) && !fn_8023EA28(i) && !fn_80236B50(i) &&
                        (fn_8023B9CC(i, &box, self->mLayer, &center, 1) == TRUE ||
                         fn_8023B848(i, &box, self->mLayer, &center) == TRUE)) {
                        player = i;
                        break;
                    }
                }
            }

            if (player >= 0 && !fn_80234C5C(player) &&
                ((self->unk_0x094 != 0x23 && !fn_8022B7C4(player)) ||
                 (self->unk_0x094 == 0x23 && fn_8022B7C4(player) == TRUE))) {
                self->unk_0x238 = lbl_80541D90;
                leader = player;
                if (fn_8022F514(player) == TRUE) {
                    leader = fn_8022F3DC(player);
                }

                if (fn_802D6A9C()->unk_0x4 == 0 && fn_802D6A9C()->unk_0x8 == 0 && !fn_802D7F40(fn_802D6A9C(), 0)) {
                    fn_8043D67C(lbl_8053AED0, 0x13F, leader, 0);
                    fn_802D7F84(fn_802D6A9C(), 0, TRUE);
                }

                if (self->mKind >= 4) {
                    if (!fn_8023ED8C(player) && !fn_8023EBB8(player) && !fn_80233DA4(player)) {
                        if (fn_802308E0(player) == TRUE) {
                            Vec3f_copy(&playerPos, fn_8023E724(player));
                            Vec3f_set(&pos, playerPos.x, playerPos.y - lbl_80541D94, playerPos.z);
                            if (fn_80233E40(player)) {
                                fn_80230498(player, &playerPos, 0x336, 0xFF, -0x80, -0x80, 1);
                            } else {
                                fn_80230498(player, &playerPos, 0xED, 0xFF, -0x80, -0x80, 1);
                            }
                            fn_801F9484(fn_801F856C(), 'IMUP', self->mLayer, &pos,
                                        UnkActor_getSpawnParams(self, player), -1, -1);
                            fn_801F3668(self);
                        }
                    } else {
                        fn_8043D874(lbl_8053AED0, player, lbl_804719D8[self->mKind], 0);
                        UnkActor_setPickedUp(self, player);
                    }
                } else {
                    fn_80230FD0(leader, 0x20011);
                    fn_802362C4(player, lbl_804719D8[self->mKind]);
                    UnkActor_setPickedUp(self, player);
                }
            }
        }
    }
}
