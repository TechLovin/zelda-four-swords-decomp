// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11C - 0x10C];
    /* 0x11C */ u8 unk_0x11C; // cleared when the actor isn't needed
    /* 0x11D */ u8 unk_0x11D[0x11F - 0x11D];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x1A0 - 0x120];
    /* 0x1A0 */ u32 mType; // four character code
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245[0x248 - 0x245];
    /* 0x248 */ s32 mPlayer;
    /* 0x24C */ u8 unk_0x24C; // no other player is left
    /* 0x24D */ u8 unk_0x24D[0x250 - 0x24D];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ struct UnkActor* unk_0x254; // the 'FGAL' actor
} UnkActor;

typedef struct UnkActorList {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorList;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

extern const f32 lbl_8054075C;

void fn_801F0D20(UnkActor* self, u32 soundId);
UnkActorList* fn_801F856C(void);
s32 fn_8022CAF8(s32 player);
void fn_8022CF08(s32 player);
u8 fn_8022F514(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 getLayerFlag(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

static inline UnkActor* UnkActorList_getActor(UnkActorList* self, s32 index) {
    return self->mActors[index];
}

static inline void findFgal(UnkActor* self) {
    s32 i;
    s32 count;

    self->unk_0x254 = NULL;
    count = fn_801F856C()->mCount;
    for (i = 0; i < count; i++) {
        UnkActor* actor = UnkActorList_getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mType == 'FGAL' && actor->unk_0x11C == 1) {
            self->unk_0x254 = actor;
        }
    }
}

void fn_8029CFF8(UnkActor* self) {
    s32 i;
    s32 count;
    s32 others;

    if (fn_8022F514(self->mParams & 3)) {
        self->unk_0x11C = 0;
        return;
    }
    fn_8022CF08(self->mParams & 3);
    Vec3f_copy(&self->mPos, fn_8023E724(self->mParams & 3));
    self->mPos.z += lbl_8054075C;
    self->unk_0x108 = 0;
    self->unk_0x234 = 1;
    self->unk_0x238 = 0;
    self->unk_0x240 = self->unk_0x23C = fn_8022CAF8(self->mParams & 3);
    self->unk_0x244 = 1;
    self->unk_0x11F = 1;
    fn_801F0D20(self, 0x45);
    self->mPlayer = self->mParams & 3;

    others = 3;
    for (i = 0; i < 4; i++) {
        if (fn_8022F514(i)) {
            others--;
        }
    }
    if (others == 0) {
        self->unk_0x24C = 1;
        if (getLayerFlag(self->mLayer)) {
            self->unk_0x230 = 0x3F;
        } else {
            self->unk_0x230 = 0x3D;
        }
        if (self->unk_0x23C == 5) {
            self->unk_0x23C = 3;
        }
    } else {
        self->unk_0x24C = 0;
        if (getLayerFlag(self->mLayer)) {
            self->unk_0x230 = 0x44;
        } else {
            self->unk_0x230 = 0x43;
        }
        if (self->unk_0x23C == 5) {
            self->unk_0x23C = 0;
        }
    }
    self->unk_0x250 = 0;
    self->unk_0x254 = NULL;

    count = fn_801F856C()->mCount;
    for (i = 0; i < count; i++) {
        UnkActor* actor = UnkActorList_getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mType == 'FGAL' && actor->unk_0x11C == 1) {
            self->unk_0x254 = actor;
        }
    }
}
