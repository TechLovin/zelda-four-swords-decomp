// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80333078 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C5 */ u8 unk_0x0C5[0x11C - 0xC5];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C; /* shared by linked actors, -1 if none */
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 unk_0x198;
} UnkActor_80333078;

extern const f32 lbl_80541EEC; /* 16.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
u8 fn_801F6758(const Vec3f* pos, s32 layer, f32 margin); /* outside the layer's box */

static inline u8 isOutsideLayerBox(const UnkActor_80333078* actor, f32 margin) {
    return fn_801F6758(&actor->mPos, actor->mLayer, margin);
}

static inline u8 isPosOutsideLayerBox(const Vec3f* pos, s32 layer, f32 margin) {
    return fn_801F6758(pos, layer, margin);
}

static inline const Vec3f* getPos(const UnkActor_80333078* actor) {
    return &actor->mPos;
}

static inline s32 getLayer(const UnkActor_80333078* actor) {
    return actor->mLayer;
}

/* steps id to the next actor with that name, FALSE if there is none */
static inline BOOL nextActorId(u32 name, s32* id) {
    s32 nextId = fn_801F78F4(fn_801F856C(), name, *id);
    *id = nextId;
    return nextId >= 0;
}

void fn_80333078(UnkActor_80333078* self) {
    s32 id = -1;

    if (self->unk_0x16C == -1) {
        return;
    }
    while (TRUE) {
        UnkActor_80333078* other;

        if (!nextActorId('NIWA', &id)) {
            break;
        }
        other = fn_801F666C(fn_801F856C(), id);
        if (other != NULL && other->unk_0x198 != self->unk_0x198 && other->unk_0x16C == self->unk_0x16C) {
            if (!isPosOutsideLayerBox(&other->mPos, other->mLayer, lbl_80541EEC) || other->unk_0x0C4 == 1) {
                self->unk_0x11C = 0;
                break;
            }
        }
    }
}
