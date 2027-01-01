// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

#pragma cplusplus on
typedef struct JPABaseEmitter {
    enum {
        STATUS_STOP_EMIT = 0x01
    };

    void setStatus(u32 status) { mStatus |= status; }
    void becomeInvalidEmitter() {
        setStatus(STATUS_STOP_EMIT);
        mMaxFrame = 1;
    }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;
#pragma cplusplus reset

typedef struct UnkTarget {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C; // cleared when the actor isn't needed
} UnkTarget;

// same actor as in text_8029B2EC.c
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x27C - 0x94];
    /* 0x27C */ s32 unk_0x27C[8]; // actor ids
    /* 0x29C */ s32 unk_0x29C[2];
    /* 0x2A4 */ s32 unk_0x2A4; // used entries of unk_0x27C
    /* 0x2A8 */ u8 unk_0x2A8[0x2BB - 0x2A8];
    /* 0x2BB */ u8 unk_0x2BB;
    /* 0x2BC */ u8 unk_0x2BC[4]; // by player
    /* 0x2C0 */ u8 unk_0x2C0[0x2FC - 0x2C0];
    /* 0x2FC */ JPABaseEmitter* mEmitters[4];
} UnkActor;

extern const f32 lbl_80540688; /* 1.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
UnkTarget* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
u8 fn_8022F514(s32 player);
u8 fn_802317F0(s32 player, s32 layer, const Vec3f* playerPos, const Vec3f* pos, s32 type);
s32 fn_8023DE58(s32 player);          /* the player's layer */
const Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
void* fn_802D6A9C(void);              /* scene */
const char* fn_802D9C4C(void* scene); /* the scene's name */

static inline s32 getParamsLayer(const UnkActor* self) {
    s32 layer = (self->mParams >> 7) & 0x1F;

    return layer == 0 ? 0 : layer + 7;
}

static inline u8 movePlayer(s32 player, s32 layer, const Vec3f* pos, s32 type) {
    return fn_802317F0(player, layer, fn_8023E724(player), pos, type);
}

static inline void becomeInvalidEmitter(JPABaseEmitter* emitter) {
    emitter->mStatus |= 1;
    emitter->mMaxFrame = 1;
}

static inline void releaseEmitter(JPABaseEmitter** emitter) {
    if (*emitter != NULL) {
        becomeInvalidEmitter(*emitter);
        *emitter = NULL;
    }
}

static inline void clearTarget(s32 id) {
    UnkTarget* target = fn_801F666C(fn_801F856C(), id);

    if (target != NULL) {
        target->unk_0x11C = FALSE;
    }
}

void fn_80295C40(UnkActor* self) {
    const char* sceneName;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i) && !fn_8022F514(i) && getParamsLayer(self) == fn_8023DE58(i)) {
            if (movePlayer(i, self->mLayer, &self->mPos, 0x1F)) {
                self->unk_0x2BC[i] = TRUE;
            } else {
                self->unk_0x2BC[i] = movePlayer(i, self->mLayer, &self->mPos, 0x21);
            }
        }
    }

    sceneName = fn_802D9C4C(fn_802D6A9C());
    fn_8013CC50(self->mLayer, &self->mPos, 0x82, 1, 0, NULL, NULL, 1, lbl_80540688);
    fn_8013CC50(self->mLayer, &self->mPos, 0x83, 1, 0, NULL, NULL, 1, lbl_80540688);
    fn_8013CC50(self->mLayer, &self->mPos, 0x84, 1, 0, NULL, NULL, 1, lbl_80540688);
    if (sceneName[0] == 'r' || sceneName[0] == 's') {
        fn_8013CC50(self->mLayer, &self->mPos, 0x80, 1, 0, NULL, NULL, 1, lbl_80540688);
    } else {
        fn_8013CC50(self->mLayer, &self->mPos, 0x81, 1, 0, NULL, NULL, 1, lbl_80540688);
    }
    fn_801F0E34(self, 0x30092, 0);

    for (i = 0; i < 4; i++) {
        releaseEmitter(&self->mEmitters[i]);
    }
    for (i = 0; i < self->unk_0x2A4; i++) {
        clearTarget(self->unk_0x27C[i]);
    }
    self->unk_0x2BB = TRUE;
}
