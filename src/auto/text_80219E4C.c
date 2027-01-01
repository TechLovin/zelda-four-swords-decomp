// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma gen_fsel on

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
    /* 0x00000 */ u8 unk_0x00000[0xCC];
    /* 0x000CC */ UnkBox unk_0xCC; // layers 0-7
    /* 0x000DC */ UnkBox unk_0xDC; // layers 8 and up
    /* 0x000EC */ u8 unk_0x000EC[0x131F9 - 0xEC];
    /* 0x131F9 */ u8 unk_0x131F9;
} UnkScene;

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkStruct_8021ABC0 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ f32 unk_0x10;
} UnkStruct_8021ABC0;

/* same object as in text_80219AFC.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ UnkBox unk_0x070;
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams; // spawn parameters
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x194 - 0x10C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ f32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0; // switch, 0 if none
    /* 0x2B4 */ s32 unk_0x2B4; // type, 0-3
    /* 0x2B8 */ u8 unk_0x2B8[0x2C8 - 0x2B8];
    /* 0x2C8 */ UnkStruct_8021ABC0 unk_0x2C8;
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

typedef struct UnkStruct_8053AB10_2C {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ u8 unk_0xC;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern const AnimFrame* lbl_804A6540[4];
extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FC5C; /* 0.0f */
extern const f32 lbl_8053FC64; /* 24.0f */
extern const f32 lbl_8053FC74;
extern const f32 lbl_8053FC84;
extern const f32 lbl_8053FC8C;
extern const f32 lbl_8053FC94; /* 1.5f */
extern const f32 lbl_8053FC9C;
extern const f32 lbl_8053FCA0;
extern const f32 lbl_8053FCA4; /* 0.5f */

void fn_801D0E58(UnkActor* self);
void fn_801D0ED0(UnkActor* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_8021ABC0(UnkStruct_8021ABC0* self);
UnkScene* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);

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

#pragma cplusplus on
/* whether the current stage is marked in the save data */
static inline bool isStageDone() {
    return isStageBitSet(lbl_80529DEC.unk_0x118, lbl_80529DEC.unk_0x11C);
}

static inline bool isFirstStage() {
    return lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 0;
}

/* reads the spawn parameters and chooses the type */
static inline void UnkActor_readParams(UnkActor* self) {
    bool isDone = isStageDone();
    bool isUnk131F9 = fn_802D6A9C()->unk_0x131F9;
    u32 value;
    f32 amount;
    s32 switchId;

    self->unk_0x2A8 = (self->mParams & 0xFFFF) + 0x12B;
    value = (self->mParams >> 20) & 0x1F;
    amount = value;
    self->unk_0x2AC = value < lbl_8053FC94 ? lbl_8053FC94 : amount;
    self->unk_0x2B0 = (self->mParams >> 25) & 0x1F;
    if (lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 0 && (self->mParams >> 31) != 0) {
        self->mFlags |= 0x10000;
    }

    if ((self->mParams >> 19) & 1) {
        self->unk_0x2B4 = 2;
    } else if (isDone || isUnk131F9 ||
               ((switchId = self->unk_0x2B0) != 0 && fn_802D800C(fn_802D6A9C(), switchId))) {
        self->unk_0x2B4 = 1;
        self->mFlags &= ~0x10000;
    } else {
        self->unk_0x2B4 = 0;
    }
}
#pragma cplusplus reset

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    } else {
        return &scene->unk_0xDC;
    }
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

#pragma cplusplus on
extern "C" void fn_80219E4C(UnkActor* self) {
    bool isDone;
    bool isUnk131F9;
    u32 value;
    f32 amount;
    s32 switchId;
    const UnkBox* box;

    fn_801D0ED0(self);
    isDone = isStageDone();
    isUnk131F9 = fn_802D6A9C()->unk_0x131F9;

    self->unk_0x2A8 = (self->mParams & 0xFFFF) + 0x12B;
    value = (self->mParams >> 20) & 0x1F;
    amount = value;
    self->unk_0x2AC = value < lbl_8053FC94 ? lbl_8053FC94 : amount;
    self->unk_0x2B0 = (self->mParams >> 25) & 0x1F;
    if (isFirstStage() && (self->mParams >> 31) != 0) {
        self->mFlags |= 0x10000;
    }

    if ((self->mParams >> 19) & 1) {
        self->unk_0x2B4 = 2;
    } else if (isDone || isUnk131F9 ||
               ((switchId = self->unk_0x2B0) != 0 && fn_802D800C(fn_802D6A9C(), switchId))) {
        self->unk_0x2B4 = 1;
        self->mFlags &= ~0x10000;
    } else {
        self->unk_0x2B4 = 0;
    }

    switch (self->unk_0x2B4) {
        case 0:
        case 3:
            self->mFlags |= 0x4000;
            break;
    }
    switch (self->unk_0x2B4) {
        case 0:
        case 3:
            if ((self->mParams >> 30) & 1) {
                self->mFlags |= 0x8000;
            }
            break;
    }

    UnkBox_set(&self->unk_0x060, lbl_8053FC9C, lbl_8053FC9C, lbl_8053FC84, lbl_8053FC64);
    UnkBox_set(&self->unk_0x070, lbl_8053FC74, lbl_8053FC74, lbl_8053FCA0, lbl_8053FCA0);
    UnkBox_set(&self->unk_0x080, lbl_8053FC74, lbl_8053FC74, lbl_8053FCA0, lbl_8053FCA0);
    self->unk_0x0B0 = 0;
    self->unk_0x098 = 2;
    self->mFlags |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x194 = 1;
    fn_801D0E58(self);
    self->mPos.z = lbl_8053FC8C;

    box = getLayerBox(self->mLayer);
    if (self->mPos.x <= lbl_8053FCA4 * (box->left + box->right)) {
        self->mFlags |= 0x2000;
    }

    switch (self->unk_0x2B4) {
        case 0:
            if (self->mFlags & 0x10000) {
                self->mState = 0;
            } else {
                self->mState = 2;
            }
            break;
        case 1:
            self->mState = 3;
            break;
        case 2:
            self->mState = 6;
            fn_8021ABC0(&self->unk_0x2C8);
            break;
        case 3:
            self->mState = 2;
            fn_8021ABC0(&self->unk_0x2C8);
            break;
    }
    self->mStateTimer = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053FC5C;
    self->unk_0x258 = lbl_8053FC5C;
    fn_801D2608(&self->mAnim, lbl_804A6540, 4);
    fn_801D22DC(&self->mAnim, 0, 0, 0);
    if (self->mFlags & 0x10000) {
        lbl_8053AB10->unk_0x2C->unk_0xC = self->unk_0x2C8.unk_0x10;
    }
}
#pragma cplusplus reset
