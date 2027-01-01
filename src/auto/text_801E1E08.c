// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC;
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ s32 mValue; // never below 0
    /* 0x10 */ u8 unk_0x10[0xB0];
    /* 0xC0 */ u32 mChecksum;
    /* 0xC4 */ u32 mInverseChecksum;
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ UnkEntry_8050EC80 mEntries[3];
} UnkStruct_8050EC80;

// the actor held by this one
typedef struct UnkHeldActor {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkHeldActor;

typedef struct UnkActor_801E1E08 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ u8 unk_0x080[0x98 - 0x80];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x250 - 0x234];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2A8 - 0x25C];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ u8 unk_0x2B8[0x2BC - 0x2B8];
    /* 0x2BC */ s32 mActorId;
    /* 0x2C0 */ s32 unk_0x2C0; // amount still to be added to the save data
    /* 0x2C4 */ u8 unk_0x2C4[0x2CC - 0x2C4];
    /* 0x2CC */ s16 mTimer;
    /* 0x2CE */ s16 unk_0x2CE;
    /* 0x2D0 */ s32 unk_0x2D0;
} UnkActor_801E1E08;

extern UnkStruct_8050EC80 lbl_8050EC80; /* the save data */
extern const f32 lbl_8053F480; /* 0.0f */
extern const f32 lbl_8053F4A4; /* 30.0f */
extern const f32 lbl_8053F4C0;
extern const f32 lbl_8053F4C4;
extern const f32 lbl_8053F4C8;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
UnkScene* fn_802D6A9C(void);

static inline u32 getFlags(const UnkActor_801E1E08* self) {
    return self->mFlags;
}

static inline UnkEntry_8050EC80* getCurrentEntry(void) {
    return &lbl_8050EC80.mEntries[lbl_8050EC80.mIndex];
}

static inline s32 getValue(void) {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].mValue;
}

static inline void setValue(s32 value) {
    getCurrentEntry()->mValue = value;
}

static inline void addValue(s32 amount) {
    getCurrentEntry()->mValue += amount;
    if (getValue() < 0) {
        setValue(0);
    }
}

// Same code as in fn_801E2180.
static inline void releaseActor(UnkActor_801E1E08* self) {
    if (self->mActorId >= 0) {
        UnkHeldActor* actor;

        if (self->unk_0x2C0 > 0) {
            if (!(self->mFlags & 0x80000)) {
                addValue(self->unk_0x2C0);
            }
            self->unk_0x2C0 = 0;
        }
        actor = fn_801F666C(fn_801F856C(), self->mActorId);
        if (actor != NULL) {
            actor->unk_0x11C = 0;
        }
        self->mActorId = -1;
    }
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

void fn_801E1E08(UnkActor_801E1E08* self) {
    const UnkBox* box;

    if (self->mActorId >= 0) {
        if (!(self->mFlags & 0x80000)) {
            setFlags(&self->mFlags, 0x40000);
        }
        releaseActor(self);
    }
    self->mLayer = 0;
    self->unk_0x98 = 0;
    self->mPos.x = getLayerBox(self->mLayer)->left - lbl_8053F4A4;
    box = getLayerBox(self->mLayer);
    self->mPos.y = lbl_8053F4C8 + box->top;
    self->mPos.z = lbl_8053F4A4;
    self->mScale.x = lbl_8053F4C0;
    self->mScale.y = lbl_8053F4C0;
    self->mScale.z = lbl_8053F4C0;
    self->unk_0x60 = lbl_8053F4C0;
    self->unk_0x64 = lbl_8053F4C0;
    self->unk_0x68 = lbl_8053F4C4;
    self->unk_0x6C = lbl_8053F4C4;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0xB0 = 0;
    self->mFlags &= ~0x7BE000;
    self->unk_0x2A8 = -1;
    self->unk_0x2AC = -1;
    self->unk_0x2B0 = -1;
    self->unk_0x2B4 = -1;
    self->mActorId = -1;
    self->unk_0x2C0 = 0;
    self->mTimer = fn_801CD664(121) + 180;
    self->unk_0x2CE = 0;
    self->unk_0x2D0 = -1;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F480;
    self->unk_0x258 = lbl_8053F480;
}
