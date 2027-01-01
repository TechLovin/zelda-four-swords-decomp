// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x44 - 0x18];
    /* 0x044 */ f32 mVelocityZ;
    /* 0x048 */ u8 unk_0x048[0x1A0 - 0x48];
    /* 0x1A0 */ u32 mType; /* four-character code */
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; /* animation frame */
    /* 0x238 */ s32 unk_0x238; /* state timer */
    /* 0x23C */ u8 unk_0x23C[0x278 - 0x23C];
    /* 0x278 */ s32 unk_0x278; /* index of the 'GNEF' actor */
    /* 0x27C */ u8 unk_0x27C;
    /* 0x27D */ u8 unk_0x27D[0x284 - 0x27D];
    /* 0x284 */ f32 mAccelerationZ;
    /* 0x288 */ u8 unk_0x288[0x28C - 0x288];
    /* 0x28C */ u8 mAlpha;
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mActorCount;
} UnkActorManager;

typedef union UnkColor {
    s32 value;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } channels;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor mColor;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
} UnkDrawParams;

extern const char lbl_804714C0[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_805417E8;    /* -0.05f */
extern const f32 lbl_805417EC;    /* 0.05f */
extern const f32 lbl_805417F0;
extern const f32 lbl_805417F4;
extern const f32 lbl_805417F8;

void fn_801F06F0(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 priority);
UnkActorManager* fn_801F856C(void); /* actor manager */
u8 fn_802ED7F0(UnkActor* self, f32 value);

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->mColor.value = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.mColor.value = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

static inline UnkActor* UnkActorManager_getActor(const UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

void fn_803126C8(UnkActor* self) {
    UnkDrawParams params;

    UnkDrawParams_init(&params);
    params.unk_0x1F = 0;

    if (self->mState >= 6 && self->mState < 13) {
        self->mPosZ += self->mVelocityZ;
        self->mVelocityZ += self->mAccelerationZ;
        if (self->mVelocityZ <= lbl_805417E8 || self->mVelocityZ >= lbl_805417EC) {
            self->mAccelerationZ = -self->mAccelerationZ;
        }

        params.mPaletteMap.mColor.channels.a = self->mAlpha;
        params.unk_0x1C = 1;
        params.unk_0x1D = 1;
        params.unk_0x20 = 0;
        params.unk_0x2D = 1;
        fn_801F06F0(self, lbl_804714C0, self->unk_0x234 + 0x27B, lbl_805417F0, lbl_805417F0, &params, -1);
    } else if (self->mState >= 13 && self->unk_0x27C == 1) {
        s32 priority;

        if ((self->mState >= 14 && self->mState < 16) || (self->mState == 16 && self->unk_0x238 > 60)) {
            self->mPosZ += self->mVelocityZ;
            self->mVelocityZ += self->mAccelerationZ;
            if (self->mVelocityZ <= lbl_805417F4 || self->mVelocityZ >= lbl_805417F8) {
                self->mAccelerationZ = -self->mAccelerationZ;
            }

            if (self->unk_0x278 >= 0) {
                UnkActor* actor = UnkActorManager_getActor(fn_801F856C(), self->unk_0x278);

                if (actor != NULL && actor->mType == 'GNEF') {
                    fn_802ED7F0(actor, self->mPosZ);
                }
            }
        }

        if (self->mState < 20) {
            params.unk_0x20 = 0;
            priority = 7;
        } else {
            params.unk_0x1D = 1;
            params.unk_0x1C = 1;
            priority = -1;
        }
        fn_801F06F0(self, lbl_804714C0, self->unk_0x234 + 0x27F, lbl_805417F0, lbl_805417F0, &params, priority);
    }
}
