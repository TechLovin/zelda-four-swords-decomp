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

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131F9];
    /* 0x131F9 */ u8 unk_0x131F9;
} UnkScene;

typedef struct UnkStruct_804CE640 UnkStruct_804CE640;
typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x38];
} AnimPlayer; // size 0x38

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBC];
    /* 0xBC */ u8 mGlobalPrmColor[3];
} JPABaseEmitter;

/* same actor as in text_8021DC44.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ UnkBox unk_0x070;
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams; // spawn parameters
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x194 - 0x10C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x198 - 0x195];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250; // duration of state 8
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 mMessage;
    /* 0x2AC */ u8 mColor; // index in lbl_8046A7AC
    /* 0x2AD */ u8 mRange; // in units of 16
    /* 0x2AE */ u8 unk_0x2AE[0x2B0 - 0x2AE];
    /* 0x2B0 */ s32 mSwitchId;
    /* 0x2B4 */ s32 mPlayerIndex; // negative = none
    /* 0x2B8 */ f32 mAlpha;
    /* 0x2BC */ u8 unk_0x2BC[0x2C8 - 0x2BC];
    /* 0x2C8 */ Vec2f mCenter;
    /* 0x2D0 */ JPABaseEmitter* unk_0x2D0;
    /* 0x2D4 */ JPABaseEmitter* unk_0x2D4;
} UnkActor;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0xB0];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[3];
} UnkStruct_8050EC80;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
} UnkStruct_80529DEC; // only the start is known

extern const u8 lbl_8046A7AC[6][3]; /* colors of the emitter */
extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_80529DEC lbl_80529DEC;
extern const AnimFrame* lbl_8053A188[1];
extern const f32 lbl_8053FD58; /* 0.0f */
extern const f32 lbl_8053FD5C;
extern const f32 lbl_8053FDA0;
extern const f32 lbl_8053FDC8;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, s32 arg7,
                            f32 scale);
void fn_801D0ED0(UnkActor* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801F3668(UnkActor* self);
UnkStruct_804CE640* fn_8021F064(void); /* returns the single instance */
void fn_8021F25C(UnkStruct_804CE640* self, s32 id);
UnkScene* fn_802D6A9C(void);

// Same code as fn_8019CE40, inlined here.
static inline BOOL isStageBitSet(s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    if (bit < 0 || bit > 3) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14) != 0;
}

static inline s32 getUnk118(const UnkStruct_80529DEC* self) {
    return self->unk_0x118;
}

static inline s32 getUnk11C(const UnkStruct_80529DEC* self) {
    return self->unk_0x11C;
}

static inline s32 clampS32(s32 value, s32 min, s32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}

static inline s32 getLayer(const UnkActor* self) {
    return self->mLayer;
}

static inline s32 isState9(UnkActor* self) {
    s32 result = FALSE;
    switch (self->mState) {
        case 9:
            result = TRUE;
            break;
    }
    return result;
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void UnkBox_copy(UnkBox* self, const UnkBox* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

static inline void JPABaseEmitter_setGlobalPrmColor(JPABaseEmitter* emitter, u8 r, u8 g, u8 b) {
    emitter->mGlobalPrmColor[0] = r;
    emitter->mGlobalPrmColor[1] = g;
    emitter->mGlobalPrmColor[2] = b;
}

void fn_8021E8D0(UnkActor* self) {
    fn_801D0ED0(self);
    self->mMessage = (self->mParams & 0xFFFF) + 0x12B;
    self->mColor = clampS32((self->mParams >> 16) & 7, 0, 5);
    if (!((self->mParams >> 19) & 1)) {
        self->mFlags |= 0x10000;
    }
    self->mRange = (self->mParams >> 20) & 0x3F;
    if (self->mRange < 1) {
        self->mRange = 1;
    }
    self->mSwitchId = (self->mParams >> 26) & 0x1F;

    if (getUnk118(&lbl_80529DEC) == 6 && getUnk11C(&lbl_80529DEC) == 0 && (self->mParams >> 31) != 0) {
        self->mFlags |= 0x4000;
        if (self->mColor == 0) {
            self->mFlags |= 0x2000;
        }
    } else if (getUnk118(&lbl_80529DEC) == 6 && getUnk11C(&lbl_80529DEC) == 1 && (self->mParams >> 31) != 0) {
        self->mFlags |= 0xA000;
        self->mFlags &= ~0x10000;
    } else {
        self->mFlags |= 0x2000;
    }

    if ((self->mParams >> 31) != 0 && getUnk11C(&lbl_80529DEC) == 0) {
        switch (getUnk118(&lbl_80529DEC)) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                self->mFlags |= 0x20000;
                self->mFlags &= ~0x10000;
                break;
        }
    }

    UnkBox_set(&self->unk_0x060, lbl_8053FD5C, lbl_8053FD5C, lbl_8053FDC8, lbl_8053FDC8);
    UnkBox_copy(&self->unk_0x070, &self->unk_0x060);
    UnkBox_set(&self->unk_0x080, lbl_8053FD5C, lbl_8053FD5C, lbl_8053FDC8, lbl_8053FDC8);
    self->unk_0x0B0 = 0;
    self->mDirection = 2;
    self->mFlags |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x194 = 1;
    if (self->mFlags & 0x20000) {
        self->mPos.z = lbl_8053FDA0;
    }
    self->mCenter.x = self->mPos.x;
    self->mCenter.y = self->mPos.y;
    if (self->mFlags & 0x20000) {
        self->mState = 0;
    } else {
        self->mState = 3;
    }
    self->mTimer = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053FD58;
    self->unk_0x258 = lbl_8053FD58;
    fn_801D2608(&self->mAnim, lbl_8053A188, 1);
    fn_801D22DC(&self->mAnim, 0, 2, 0);
    fn_801D1D60(&self->mAnim);
    if (self->mFlags & 0x4000) {
        fn_8021F25C(fn_8021F064(), self->mId);
    }

    if (fn_802D6A9C()->unk_0x131F9 == 2) {
        fn_801F3668(self);
    } else if (self->mFlags & 0x20000) {
        if (isStageBitSet(getUnk118(&lbl_80529DEC), getUnk11C(&lbl_80529DEC))) {
            fn_801F3668(self);
        } else {
            self->unk_0x2D0 =
                fn_8013CC50(getLayer(self), &self->mPos, 0x32C, 0, -1, NULL, NULL, isState9(self), lbl_8053FD5C);
            self->unk_0x2D4 =
                fn_8013CC50(getLayer(self), &self->mPos, 0x184, 0, -1, NULL, NULL, isState9(self), lbl_8053FD5C);
            if (self->unk_0x2D0 != NULL) {
                JPABaseEmitter_setGlobalPrmColor(self->unk_0x2D0, lbl_8046A7AC[self->mColor][0],
                                                 lbl_8046A7AC[self->mColor][1], lbl_8046A7AC[self->mColor][2]);
            }
        }
    }
}
