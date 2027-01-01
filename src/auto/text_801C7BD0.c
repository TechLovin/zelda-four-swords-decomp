// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* An index that steps through [0, count) and wraps at both ends. */
typedef struct RingIndex {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 reversed;
    /* 0x2 */ u8 count;
    /* 0x3 */ u8 index;
} RingIndex;

typedef struct UnkRoute {
    /* 0x000 */ u8 unk_0x0[0x190];
    /* 0x190 */ u8 current;
} UnkRoute;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 flags;
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ s32 unk_0x2A8; // points left in unk_0x2AC
    /* 0x2AC */ Vec2f unk_0x2AC[2];
    /* 0x2BC */ u8 unk_0x2BC[0x32C - 0x2BC];
    /* 0x32C */ Vec3f unk_0x32C; // position the actor moves to
    /* 0x338 */ u8 unk_0x338[0x358 - 0x338];
    /* 0x358 */ UnkRoute route;
} UnkActor;

extern const f32 lbl_8053EDF0; /* 1.0f */
extern const f32 lbl_8053EEF0; /* 0.001f */
extern const f32 lbl_8053EEF4; /* 0.0f */
extern const f32 lbl_8053EEF8; /* 10.0f */

u8 fn_800FD548(RingIndex* index, u8 idx);
u8 fn_800FD594(RingIndex* index, u8 idx);
/* Steps the index by delta. */
void fn_800FD818(RingIndex* index, s8 delta);
/* Layer of entry idx (0xFF: the current one). */
s32 fn_800FE25C(RingIndex* index, u8 idx);
/* Position of entry idx (0xFF: the current one). */
void fn_800FE294(Vec3f* dst, RingIndex* index, u8 idx);
void fn_801C8B50(UnkActor* self);
void fn_801C8C84(UnkActor* self, u8 arg1, u8 arg2);
u8 fn_801CC9F8(const Vec3f* pos, s32 layer);
u8 fn_801CCB1C(const Vec3f* pos, s32 layer);
RingIndex* fn_80214244(UnkRoute* route);
u16 fn_8022461C(const Vec3f* pos, s32 layer);
UnkScene* fn_802D6A9C(void);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_assign(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline s32 UnkActor_getCurrentPoint(const UnkActor* self) {
    s32 index = 1;

    if (self->unk_0x2A8 <= 1) {
        index = 0;
    }
    return index;
}

static inline void Vec3f_copyTo(const Vec3f* src, Vec3f* dst) {
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = z;
}

static inline s32 getPointIndex(s32 count) {
    s32 index = 1;

    if (count <= 1) {
        index = 0;
    }
    return index;
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return square(x) + square(y);
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline s32 UnkActor_getLayer(const UnkActor* self) {
    return self->mLayer;
}

static inline s32 UnkActor_getPointIndex(const UnkActor* self) {
    return self->unk_0x2A8 <= 1 ? 0 : 1;
}

static inline void UnkActor_stepRoute(UnkActor* self) {
    s8 delta = 1;

    if (fn_80214244(&self->route)->reversed) {
        delta = -1;
    }
    fn_800FD818(fn_80214244(&self->route), delta);
}

u8 fn_801C7BD0(UnkActor* self) {
    u8 result = FALSE;

    if (self->unk_0x2A8 == 2) {
        if (square(self->unk_0x32C.x - self->mPos.x) + square(self->unk_0x32C.y - self->mPos.y) <=
            square(lbl_8053EEF0 + lbl_8053EDF0)) {
            Vec3f_set(&self->unk_0x32C, self->unk_0x2AC[UnkActor_getCurrentPoint(self)].x,
                      self->unk_0x2AC[UnkActor_getCurrentPoint(self)].y, lbl_8053EEF4);
            self->unk_0x2A8 = 0;
            self->flags &= ~0x1000;
        }
    } else {
        f32 x = self->unk_0x32C.x;
        f32 y = self->unk_0x32C.y;
        f32 range = lbl_8053EEF8;
        u8 isBlocked = FALSE;
        s32 layer = self->mLayer;

        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
            Vec3f pos;
            Vec3f entryPos;

            range = lbl_8053EEF0 + lbl_8053EDF0;
            fn_800FE294(&entryPos, fn_80214244(&self->route), 0xFF);
            Vec3f_assign(&pos, &entryPos);
            if (!fn_801CCB1C(&pos, self->mLayer)) {
                x = pos.x;
                y = pos.y;
            } else {
                isBlocked = TRUE;
            }
            if (UnkActor_getLayer(self) == fn_800FE25C(fn_80214244(&self->route), 0xFF) &&
                !fn_800FD548(fn_80214244(&self->route), 0xFF)) {
                Vec3f nextEntryPos;
                Vec3f nextPos;

                fn_800FE294(&nextEntryPos, fn_80214244(&self->route), 0xFF);
                Vec3f_assign(&nextPos, &nextEntryPos);
                if (fn_801CC9F8(&self->mPos, self->mLayer) && fn_8022461C(&nextPos, self->mLayer) == 0) {
                    self->unk_0x32C.x = nextPos.x;
                    self->unk_0x32C.y = nextPos.y;
                    self->unk_0x32C.z = nextPos.z;
                } else {
                    Vec3f_set(&self->unk_0x32C, nextPos.x, self->mPos.y, nextPos.z);
                }
            }
        }

        if (square(x - self->mPos.x) + square(y - self->mPos.y) <= square(range)) {
            if (isBlocked) {
                fn_801C8B50(self);
            } else {
                if (fn_800FD594(fn_80214244(&self->route), 0xFF)) {
                    self->flags |= 0x20000;
                } else {
                    self->flags &= ~0x20000;
                }
                UnkActor_stepRoute(self);
                fn_801C8C84(self, 0, 0);
            }
            result = TRUE;
        }
    }
    return result;
}
