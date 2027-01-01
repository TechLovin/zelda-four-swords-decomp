// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkRect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} UnkRect; // size 0x10

typedef struct UnkVec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_802C2840 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x48[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x60; // relative to mPos
    /* 0x070 */ u8 unk_0x70[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x254 - 0x19C];
    /* 0x254 */ Vec3f unk_0x254; // last position of the actor it stands on
    /* 0x260 */ u8 unk_0x260[0x280 - 0x260];
    /* 0x280 */ s32 mState;
    /* 0x284 */ u8 unk_0x284[0x298 - 0x284];
    /* 0x298 */ s32 unk_0x298; // id of the actor it stands on, -1 if none
} UnkActor_802C2840;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkActor_802C2840* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00[0xCC];
    /* 0x000CC */ UnkRect unk_0xCC; // layers 0-7
    /* 0x000DC */ UnkRect unk_0xDC; // layers 8 and up
    /* 0x000EC */ u8 unk_0xEC[0x131DF - 0xEC];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

extern const f32 lbl_80540C74; /* 0.0f */
extern const f32 lbl_80540C80; /* 4.0f */
extern const f32 lbl_80540C84; /* 6.0f */
extern const f32 lbl_80540C88; /* 8.0f */
extern const f32 lbl_80540C8C; /* -2.0f */
extern const f32 lbl_80540C94; /* 3.0f */
extern const f32 lbl_80540C98; /* 2.0f */
extern const f32 lbl_80540C9C; /* -3.0f */
extern const f32 lbl_80540CA0; /* -4.0f */
extern const f32 lbl_80540CA4; /* -6.0f */
extern const f32 lbl_80540CA8; /* -8.0f */

UnkActorManager* fn_801F856C(void);
u8 fn_802C2684(void* self, UnkActor_802C2840* other, const UnkRect* area);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline const UnkRect* UnkScene_getRect(const UnkScene* scene, s32 layer) {
    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline u8 isLayerUnk131DF(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

static inline const UnkRect* getLayerRect(s32 layer) {
    return UnkScene_getRect(fn_802D6A9C(), layer);
}

static inline UnkActor_802C2840* UnkActorManager_getActor(UnkActorManager* self, s32 id) {
    return self->mActors[id];
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_sub(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline void UnkRect_set(UnkRect* rect, f32 x1, f32 y1, f32 x2, f32 y2) {
    rect->x1 = x1;
    rect->y1 = y1;
    rect->x2 = x2;
    rect->y2 = y2;
}

static inline void UnkRect_move(UnkRect* rect, f32 x, f32 y) {
    rect->x1 += x;
    rect->y1 += y;
    rect->x2 += x;
    rect->y2 += y;
}

static inline void UnkRect_toScreen(UnkRect* rect, const UnkRect* sceneRect) {
    UnkVec2f offset;

    offset.x = -sceneRect->x1;
    offset.y = -sceneRect->y1;
    UnkRect_move(rect, offset.x, offset.y);
}

void fn_802C2840(UnkActor_802C2840* self) {
    UnkRect rect;
    s32 i;
    s32 count;
    s32 layer = self->mLayer;

    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 || self->mPos.z > 2.0f || self->mVelocity.z > 0.0f) {
        self->unk_0x298 = -1;
        return;
    }

    // the feet, to look for an actor to stand on
    if (self->mState == 0) {
        UnkRect_set(&self->unk_0x60, -2.0f, -3.0f, 2.0f, 3.0f);
    } else if (self->mState == 1 || self->mState >= 6) {
        UnkRect_set(&self->unk_0x60, -3.0f, -3.0f, 3.0f, 3.0f);
    } else {
        UnkRect_set(&self->unk_0x60, -4.0f, -4.0f, 4.0f, 4.0f);
    }
    rect.x1 = self->unk_0x60.x1;
    rect.y1 = self->unk_0x60.y1;
    rect.x2 = self->unk_0x60.x2;
    rect.y2 = self->unk_0x60.y2;

    // back to the normal rect
    if (self->mState == 0) {
        UnkRect_set(&self->unk_0x60, -4.0f, -6.0f, 4.0f, 6.0f);
    } else if (self->mState == 1 || self->mState >= 6) {
        UnkRect_set(&self->unk_0x60, -6.0f, -6.0f, 6.0f, 6.0f);
    } else {
        UnkRect_set(&self->unk_0x60, -8.0f, -8.0f, 8.0f, 8.0f);
    }

    UnkRect_move(&rect, self->mPos.x, self->mPos.y);
    layer = self->mLayer;
    UnkRect_toScreen(&rect, UnkScene_getRect(fn_802D6A9C(), layer));

    if (self->unk_0x298 != -1) {
        UnkActor_802C2840* other = UnkActorManager_getActor(fn_801F856C(), self->unk_0x298);

        if (fn_802C2684(self, other, &rect)) {
            Vec3f delta;

            self->mPos.z = 0.0f;
            Vec3f_copy(&delta, &other->mPos);
            Vec3f_sub(&delta, &self->unk_0x254);
            Vec3f_add(&self->mPos, &delta);
            Vec3f_copy(&self->unk_0x254, &other->mPos);
            return;
        }
    }

    self->unk_0x298 = -1;
    count = fn_801F856C()->mCount;
    for (i = 0; i < count; i++) {
        if (i != self->mId) {
            UnkActor_802C2840* other = UnkActorManager_getActor(fn_801F856C(), i);

            if (fn_802C2684(self, other, &rect)) {
                self->unk_0x298 = i;
                self->mPos.z = 0.0f;
                Vec3f_copy(&self->unk_0x254, &other->mPos);
            }
        }
    }
}
