// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} UnkRect;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_802E7DB8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ void* mEmitters[5];
    /* 0x244 */ s32 mState;
    /* 0x248 */ u8 unk_0x248[0x24C - 0x248];
    /* 0x24C */ s32 unk_0x24C; // timer
} UnkActor_802E7DB8;

// 'KEY0' actor
typedef struct UnkKeyActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x11C - 0x70];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x280 - 0x11D];
    /* 0x280 */ s32 unk_0x280;
} UnkKeyActor;

extern const f32 lbl_80541260; // -20.0f
extern const f32 lbl_80541264;
extern const f32 lbl_80541268;
extern const f32 lbl_8054126C;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801EE434(void* emitter);
void fn_801F0E34(UnkActor_802E7DB8* actor, u32 soundId, s32 arg2);
void fn_801F34DC(UnkActor_802E7DB8* actor);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
void* fn_801F856C(void); /* actor manager */
void fn_802C5284(UnkKeyActor* self);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z;
    __vec2x32float__ xy;

    xy = *(const __vec2x32float__*)&src->x;
    z = src->z;
    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkRect_set(UnkRect* rect, f32 x1, f32 y1, f32 x2, f32 y2) {
    rect->x1 = x1;
    rect->y1 = y1;
    rect->x2 = x2;
    rect->y2 = y2;
}

static inline void UnkRect_setMoved(UnkRect* rect, const UnkRect* src, f32 x, f32 y) {
    rect->x1 = src->x1;
    rect->y1 = src->y1;
    rect->x2 = src->x2;
    rect->y2 = src->y2;
    rect->x1 += x;
    rect->y1 += y;
    rect->x2 += x;
    rect->y2 += y;
}

static inline void UnkRect_setAt(UnkRect* rect, const UnkRect* src, const Vec3f* pos) {
    rect->x1 = src->x1;
    rect->y1 = src->y1;
    rect->x2 = src->x2;
    rect->y2 = src->y2;
    rect->x1 += pos->x;
    rect->y1 += pos->y;
    rect->x2 += pos->x;
    rect->y2 += pos->y;
}

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
    u8 result;
    f32 y2;
    f32 x2;
    f32 y1;
    f32 x1;

    x1 = a->x1;
    y1 = a->y1;
    x2 = a->x2;
    y2 = a->y2;

    if (x1 <= b->x1) {
        x1 = b->x1;
    }
    if (y1 <= b->y1) {
        y1 = b->y1;
    }
    if (x2 >= b->x2) {
        x2 = b->x2;
    }
    if (y2 >= b->y2) {
        y2 = b->y2;
    }
    result = FALSE;
    if (x2 >= x1 && y2 >= y1) {
        result = TRUE;
    }
    return result;
}

/* sets the actor's rect and gives it moved to x, y */
static inline void initRect(UnkActor_802E7DB8* self, UnkRect* rect, f32 x, f32 y) {
    UnkRect_set(&self->unk_0x060, lbl_80541260, lbl_80541260, lbl_80541264, lbl_80541264);
    UnkRect_setMoved(rect, &self->unk_0x060, x, y);
}

/* steps id to the next actor with that name, FALSE if there is none */
static inline BOOL nextActorId(u32 name, s32* id) {
    s32 nextId = fn_801F78F4(fn_801F856C(), name, *id);
    *id = nextId;
    return nextId >= 0;
}

static inline void deleteEmitters(UnkActor_802E7DB8* self) {
    if (self->mEmitters[0] != NULL) {
        fn_801EE434(self->mEmitters[0]);
    }
    if (self->mEmitters[1] != NULL) {
        fn_801EE434(self->mEmitters[1]);
    }
    if (self->mEmitters[2] != NULL) {
        fn_801EE434(self->mEmitters[2]);
    }
    if (self->mEmitters[3] != NULL) {
        fn_801EE434(self->mEmitters[3]);
    }
    if (self->mEmitters[4] != NULL) {
        fn_801EE434(self->mEmitters[4]);
    }
    self->mEmitters[0] = NULL;
    self->mEmitters[1] = NULL;
    self->mEmitters[2] = NULL;
    self->mEmitters[3] = NULL;
    self->mEmitters[4] = NULL;
}

static inline void startUnlock(UnkActor_802E7DB8* self, const Vec3f* keyPos) {
    Vec3f pos;

    self->mState = 1;
    self->unk_0x24C = 20;
    Vec3f_copy(&pos, keyPos);
    deleteEmitters(self);
    fn_8013CC50(self->mLayer, &pos, 0x85, 0, 0, NULL, NULL, 1, lbl_8054126C);
    fn_8013CC50(self->mLayer, &pos, 0x86, 0, 0, NULL, NULL, 1, lbl_8054126C);
    fn_8013CC50(self->mLayer, &pos, 0x87, 0, 0, NULL, NULL, 1, lbl_8054126C);
    fn_801F0E34(self, 0x30069, 0);
}

BOOL fn_802E7DB8(UnkActor_802E7DB8* self) {
    UnkKeyActor* key;
    UnkRect rect;
    s32 id = -1;
    f32 x = self->mPos.x;
    f32 y = self->mPos.y;

    UnkRect_set(&self->unk_0x060, lbl_80541260, lbl_80541260, lbl_80541264, lbl_80541264);
    UnkRect_setMoved(&rect, &self->unk_0x060, x, y);

    while (TRUE) {
        if (!nextActorId('KEY0', &id)) {
            return FALSE;
        }
        key = fn_801F666C(fn_801F856C(), id);
        if (key != NULL && key->unk_0x280 == 6) {
            Vec3f keyPos;

            Vec3f_copy(&keyPos, &key->mPos);
            if (keyPos.z == lbl_80541268) {
                UnkRect keyRect;

                UnkRect_setAt(&keyRect, &key->unk_0x060, &keyPos);
                if (UnkRect_intersects(&keyRect, &rect)) {
                    startUnlock(self, &keyPos);
                    fn_802C5284(key);
                    key->unk_0x11C = 0;
                    fn_801F34DC(self);
                    return TRUE;
                }
            }
        }
    }
}
