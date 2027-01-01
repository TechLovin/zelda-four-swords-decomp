// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x278 - 0x250];
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C[0x2AC - 0x27C];
    /* 0x2AC */ s32 unk_0x2AC; /* id of a rupee accepted by fn_801CC910, or -1 */
    /* 0x2B0 */ s32 unk_0x2B0; /* id of a rupee accepted by fn_801CC960, or -1 */
    /* 0x2B4 */ s32 unk_0x2B4; /* id of a rupee accepted by fn_801CC9B0, or -1 */
    /* 0x2B8 */ s32 unk_0x2B8; /* id left out of the search */
    /* 0x2BC */ s32 mChildId;
    /* 0x2C0 */ u8 unk_0x2C0[0x2CC - 0x2C0];
    /* 0x2CC */ u16 unk_0x2CC;
} UnkActor;

extern const f32 lbl_8053F4B4; /* 500.0f */

u8 fn_801CC910(void* actor);
u8 fn_801CC960(void* actor);
u8 fn_801CC9B0(void* actor);
void fn_801E1594(UnkActor* self, s32 state);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F732C(void* manager, s32 layer, const Vec3f* center, const Vec3f* pos, f32 radius, s32 excludeId);
s32 fn_801F7464(void* manager, s32 layer, s32 excludeId);
s32 fn_801F750C(void* manager, s32 layer, s32 excludeId);
void* fn_801F856C(void); /* actor manager */

static inline BOOL isFlag(const UnkActor* self, u32 flag) {
    return self->mFlags & flag;
}

static inline void* getActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

static inline void searchTarget(UnkActor* self) {
    self->unk_0x2AC = fn_801F750C(fn_801F856C(), self->mLayer, self->unk_0x2B8);
    if (self->unk_0x2AC >= 0) {
        self->unk_0x2B0 = -1;
        self->unk_0x2B4 = -1;
    } else {
        self->unk_0x2B0 = fn_801F7464(fn_801F856C(), self->mLayer, -1);
        if (self->unk_0x2B0 >= 0) {
            self->unk_0x2B4 = -1;
        } else {
            self->unk_0x2B4 =
                fn_801F732C(fn_801F856C(), self->mLayer, &self->mPos, &self->mPos, self->unk_0x2B8, lbl_8053F4B4);
        }
    }
}

static inline u8 isUnk278InRange(const UnkActor* self) {
    u8 result = FALSE;

    switch (self->unk_0x278) {
        case 0:
        case 1:
        case 2:
        case 13:
        case 14:
        case 15:
        case 16:
            result = TRUE;
            break;
    }
    return result;
}

static inline u8 canEnterState7(const UnkActor* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 0:
        case 7:
        case 15:
        case 16:
        case 17:
        case 18:
            break;
        default:
            if (!isFlag(self, 0x4000) && self->unk_0x2CC == 0 && isUnk278InRange(self)) {
                if (isFlag(self, 0x20000)) {
                    if (isFlag(self, 0x100000)) {
                        result = TRUE;
                    }
                } else if (self->mChildId < 0) {
                    result = TRUE;
                }
            }
            break;
    }
    return result;
}

void fn_801E1300(UnkActor* self) {
    u8 isLost = FALSE;

    if (self->unk_0x2AC >= 0) {
        void* target = getActor(self->unk_0x2AC);

        if (target == NULL || !fn_801CC910(target)) {
            isLost = TRUE;
        }
    } else if (self->unk_0x2B0 >= 0) {
        void* target = getActor(self->unk_0x2B0);

        if (target == NULL || !fn_801CC960(target)) {
            isLost = TRUE;
        }
    } else if (self->unk_0x2B4 >= 0) {
        void* target = getActor(self->unk_0x2B4);

        if (target == NULL || !fn_801CC9B0(target)) {
            isLost = TRUE;
        }
    } else {
        searchTarget(self);
    }

    if (isLost) {
        searchTarget(self);
        if (canEnterState7(self)) {
            fn_801E1594(self, 7);
        }
    }
}
