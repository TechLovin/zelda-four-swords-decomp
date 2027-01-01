// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x94 - 0x48];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x118 - 0x96];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x164 - 0x11C];
    /* 0x164 */ u8 unk_0x164;
    /* 0x165 */ u8 unk_0x165[0x168 - 0x165];
    /* 0x168 */ s32 unk_0x168;
    /* 0x16C */ u8 unk_0x16C[0x194 - 0x16C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195;
    /* 0x196 */ u8 unk_0x196[0x198 - 0x196];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x2BC - 0x250];
    /* 0x2BC */ s32 mChildId;
    /* 0x2C0 */ s32 unk_0x2C0;
} UnkActor;

extern u8 lbl_8053AC30;
extern const f32 lbl_8053F4E4; /* 32.0f */
extern const f32 lbl_8053F4E8;

u8 fn_801CC8E4(UnkActor* actor);
void fn_801E1594(UnkActor* self, s32 state);
u8 fn_801E1CF8(UnkActor* self);
u8 fn_801E1DE8(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F37AC(UnkActor* self, s32 damage, const Vec3f* pos, s32 arg3, s32 type, s32 attacker);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F82CC(void* manager, UnkActor* self, u8 arg2, f32 maxHeightDiff); /* id of an overlapping actor, or -1 */
void* fn_801F856C(void); /* actor manager */
UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline BOOL isFlag(const UnkActor* self, u32 flag) {
    return self->mFlags & flag;
}

static inline void releaseChild(UnkActor* self) {
    self->mFlags &= ~0x100000;
    if (!(self->mFlags & 0x80000) && self->mChildId >= 0) {
        UnkActor* child;

        fn_801F0E34(self, 0x5001A, 0);
        child = fn_801F666C(fn_801F856C(), self->mChildId);
        if (child != NULL) {
            child->unk_0x094 = 0;
            child->unk_0x194 = 0;
        }
        self->mChildId = -1;
        self->unk_0x2C0 = 0;
        self->mFlags &= ~0x8000;
    }
}
