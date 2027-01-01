// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x54];
    /* 0x54 */ u8 (*unk_0x54)(UnkActor* self);
} UnkActorVtable;

/* same actor as in text_802EBDCC.c (init) */
struct UnkActor {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual u8 unkVirtual_0x54();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Box2f mBox; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x11C - 0x70];
    /* 0x11C */ u8 mIsActive;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 mTileIndex;
    /* 0x240 */ s32 mTouchingPlayer; // -1 if none
    /* 0x244 */ s32 mPlayer;         // -1 if none
    /* 0x248 */ s32 mLeader;         // leader of mTouchingPlayer, or the player itself
    /* 0x24C */ s32 mSpawnedIds[4];  // by player
};

extern const f32 lbl_805413B0; // 1.0f
extern const f32 lbl_805413B4; // 12.0f
extern const f32 lbl_805413BC; // 0.0f
extern const f32 lbl_805413C0;
extern const f32 lbl_805413C4;
extern const f32 lbl_805413C8;
extern const f32 lbl_805413CC;
extern const f32 lbl_805413D0;
extern const f32 lbl_805413D4;
extern const f32 lbl_805413D8;
extern const f32 lbl_805413DC;
extern const f32 lbl_805413E0;
extern const f32 lbl_805413E4;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AD30;

extern "C" {
void* fn_801F856C(void); // actor manager
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8022EA0C(s32 player);
s32 fn_8022F3DC(s32 player); // leader of a player, -1 if none
u8 fn_8022F514(s32 player);
void fn_8022FEB8(Box2f* box, s32 layer, s32 id, u8 arg3, u8 arg4);
s32 fn_80230CFC(s32 player);                                     // the player's direction
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3); // index of the player in the box, or -1
s32 fn_8023DE58(s32 player);                                     // the player's layer
Vec3f* fn_8023E724(s32 player);                                  // the player's position
u8 fn_8023EFEC(s32 player);
UnkScene* fn_802D6A9C(void);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);
u32 fn_80309D6C(void* self, s32 port, u32 mask); // pressed
s32 fn_8030AAF4(s32 player);
void fn_802EB90C(UnkActor* self);
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline u8 UnkActor_unkVirtual_0x54(UnkActor* self) {
    return (*(UnkActorVtable**)self)->unk_0x54(self);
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

static inline void Box2f_set(Box2f* box, f32 minX, f32 minY, f32 maxX, f32 maxY) {
    box->minX = minX;
    box->minY = minY;
    box->maxX = maxX;
    box->maxY = maxY;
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

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 isSideView(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

static inline void UnkActor_updateLeader(UnkActor* self) {
    self->mLeader = self->mTouchingPlayer;
    if (fn_8022F514(self->mTouchingPlayer)) {
        self->mLeader = fn_8022F3DC(self->mTouchingPlayer);
    }
}


void fn_802EB90C(UnkActor* self) {
    s32 params;
    s32 layer;
    s32 i;
    u8 isFacing;
    Box2f box;
    Vec2f offset;

    Vec2f_set(&offset, self->mPos.x, self->mPos.y);
    if (isSideView(self->mLayer)) {
        Box2f_set(&self->mBox, lbl_805413C0, lbl_805413C4, lbl_805413C8, lbl_805413CC);
    } else {
        Box2f_set(&self->mBox, lbl_805413D0, lbl_805413BC, lbl_805413D4, lbl_805413CC);
    }
    Box2f_setMoved(&box, &self->mBox, offset.x, offset.y);
    self->mTouchingPlayer = fn_8023AF14(&box, self->mLayer, lbl_805413BC, 0);

    switch (self->mState) {
        case 0:
            if ((u16)fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, self->mTileIndex) == 0x30) {
                self->mState = 1;
            }
            break;
        case 1:
            isFacing = FALSE;
            if (self->mTouchingPlayer >= 0) {
                if (isSideView(self->mLayer)) {
                    if (fn_80230CFC(self->mTouchingPlayer) == 3 || fn_80230CFC(self->mTouchingPlayer) == 0 ||
                        fn_80230CFC(self->mTouchingPlayer) == 1) {
                        isFacing = TRUE;
                    }
                } else if (fn_80230CFC(self->mTouchingPlayer) == 3) {
                    isFacing = TRUE;
                }

                if (isFacing == TRUE) {
                    Box2f_set(&self->mBox, lbl_805413D8, lbl_805413DC, lbl_805413E0, lbl_805413E4);
                    Box2f_setMoved(&box, &self->mBox, offset.x, offset.y);
                    fn_8022FEB8(&box, self->mLayer, self->mId, 1, 1);
                }

                UnkActor_updateLeader(self);
                if (isFacing == TRUE && !fn_8023EFEC(self->mTouchingPlayer) &&
                    self->mTouchingPlayer == fn_8022EA0C(self->mTouchingPlayer) &&
                    fn_80309D6C(lbl_8053AD30, fn_8030AAF4(self->mLeader), 0x100) != 0 &&
                    UnkActor_unkVirtual_0x54(self)) {
                    self->mIsActive = FALSE;
                }
            }
            break;
        case 2:
            self->mTouchingPlayer = self->mPlayer;
            UnkActor_updateLeader(self);
            for (i = 0; i < 4; i++) {
                Vec3f playerPos;
                Vec3f pos;

                Vec3f_copy(&playerPos, fn_8023E724(i));
                Vec3f_copy(&pos, &playerPos);
                Vec3f_set(&pos, lbl_805413B0 + playerPos.x, playerPos.y - lbl_805413B4, playerPos.z);
                if (fn_8022F514(i) == TRUE) {
                    if (i == self->mPlayer) {
                        params = self->mType + (i << 24) + ((self->mPlayer << 26) + 0x80000000);
                        layer = fn_8023DE58(i);
                        self->mSpawnedIds[i] = fn_801F9484(fn_801F856C(), 'IMUP', layer, &pos, params, -1, -1);
                    }
                } else if (i == self->mPlayer) {
                    params = self->mType + (i << 24) + ((self->mPlayer << 26) + 0x80000000);
                    layer = fn_8023DE58(i);
                    self->mSpawnedIds[i] = fn_801F9484(fn_801F856C(), 'IMUP', layer, &pos, params, -1, -1);
                }
            }
            if (self->unk_0x238 != 1) {
                self->mIsActive = FALSE;
            } else {
                self->mState = 4;
            }
            break;
        case 3:
            self->mTouchingPlayer = self->mPlayer;
            UnkActor_updateLeader(self);
            if (UnkActor_unkVirtual_0x54(self)) {
                self->mIsActive = FALSE;
            }
            break;
        case 4:
            break;
    }
}
