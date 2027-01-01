// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkEffect UnkEffect;

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

/* same actor as in text_8012E5A0.c, built by fn_8012E780; it melts next to a fire */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ UnkRect unk_0x060; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x11D - 0x70];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x198 - 0x11E];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState; /* 0: whole, 1: melting, 2: gone */
    /* 0x234 */ s32 mFireTimer;
    /* 0x238 */ f32 mSize; /* 1 when built */
    /* 0x23C */ void* mTimg;
    /* 0x240 */ UnkEffect* unk_0x240;
    /* 0x244 */ UnkEffect* unk_0x244;
} UnkActor;

extern const f32 lbl_8053CC38; /* 16.0f */
extern const f32 lbl_8053CC3C; /* 1.0f */
extern const f32 lbl_8053CC40; /* 0.5f */
extern const f32 lbl_8053CC44; /* -0.005f */
extern const f32 lbl_8053CC48; /* 0.1f */
extern const f32 lbl_8053CC4C; /* -0.05f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_801CD950(f32* value, f32 target, f32 step); /* 0 once the value is at the target */
void fn_801EE434(void* arg0);
void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F2718(UnkActor* self, u32 type); /* id of a touching actor of that type */
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
BOOL fn_801F2DB4(UnkActor* self, u32 id, u32 excludeId, u32* excludeIds);
void fn_801F3668(UnkActor* self);
void fn_801F5930(UnkActor* self);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
u8 fn_802379E4(s32 player, const Vec2f* pos);
void fn_80239914(UnkRect* rect, s32 layer, s32 id);
s32 fn_802BA9F8(void* actor); /* the 'FIRE' actor's state */

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline u8 isTouchingFire(UnkActor* self) {
    void* fire;
    s32 id = fn_801F2718(self, 'FIRE');

    if (id <= 0) {
        return FALSE;
    }
    fire = fn_801F666C(fn_801F856C(), id);
    if (fire == NULL) {
        return FALSE;
    }
    if (fn_802BA9F8(fire) == 1) {
        return TRUE;
    }
    return FALSE;
}

/* shrinks slowly to half its size, then fast; TRUE once melted */
static inline u8 melt(UnkActor* self) {
    if (self->mSize >= lbl_8053CC40 && fn_801CD950(&self->mSize, lbl_8053CC40, lbl_8053CC44)) {
        return FALSE;
    }
    if (fn_801CD950(&self->mSize, lbl_8053CC48, lbl_8053CC4C) == 0) {
        return TRUE;
    }
    return FALSE;
}

void fn_8012E230(UnkActor* self) {
    UnkRect rect;
    Vec3f effectPos;
    Vec2f hitPos;
    s32 player;

    fn_801F5930(self);
    rect.left = self->unk_0x060.left;
    rect.top = self->unk_0x060.top;
    rect.right = self->unk_0x060.right;
    rect.bottom = self->unk_0x060.bottom;
    rect.left += self->mPos.x;
    rect.top += self->mPos.y;
    rect.right += self->mPos.x;
    rect.bottom += self->mPos.y;
    fn_80239914(&rect, self->mLayer, self->mId);

    switch (self->mState) {
        case 2:
            break;
        case 0:
            fn_801F0E34(self, 0x50069, 0);
            fn_801F2DB4(self, 'NULL', 'NULL', NULL);
            player = fn_801F285C(self, NULL, NULL, 1, -1);
            if (player >= 0) {
                fn_801F0E34(self, 0x400D1, 0);
                Vec2f_set(&hitPos, self->mPos.x, self->mPos.y);
                fn_802379E4(player, &hitPos);
            }
            if (!isTouchingFire(self)) {
                self->mFireTimer = 0;
                break;
            }
            if (self->mFireTimer == 0) {
                Vec3f_copy(&effectPos, &self->mPos);
                effectPos.y += lbl_8053CC38;
                fn_8013CC50(self->mLayer, &effectPos, 0x28D, 0, 0, NULL, NULL, 1, self->mSize);
                fn_8013CC50(self->mLayer, &effectPos, 0x28E, 0, 0, NULL, NULL, 1, self->mSize);
                fn_801F0E34(self, 0x30061, 0);
            }
            self->mFireTimer++;
            if (self->mFireTimer >= 60) {
                self->mState = 1;
                fn_801EE434(self->unk_0x240);
                fn_801EE434(self->unk_0x244);
                fn_8013CC50(self->mLayer, &self->mPos, 0x44F, 0, 0, NULL, NULL, 1, lbl_8053CC3C);
                fn_8013CC50(self->mLayer, &self->mPos, 0x450, 0, 0, NULL, NULL, 1, lbl_8053CC3C);
                fn_8013CC50(self->mLayer, &self->mPos, 0x451, 0, 0, NULL, NULL, 1, lbl_8053CC3C);
                fn_801F0E34(self, 0x5006A, 0);
            }
            break;
        case 1:
            self->unk_0x11D = 0;
            if (melt(self)) {
                self->mState = 2;
                fn_801F0D20(self, 3);
                fn_801F3668(self);
            }
            break;
    }

    self->mScale.x = self->mSize;
    self->mScale.y = self->mSize;
    self->mScale.z = self->mSize;
}
