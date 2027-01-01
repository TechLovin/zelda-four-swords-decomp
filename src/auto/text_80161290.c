// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

class UnkActor_80160650 {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x11F - 0xB4];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x230 - 0x120];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234; /* remaining time, blinks when low */
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* animation frame */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 mState;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 mAlpha; /* used in state 3 */
    /* 0x274 */ u8 unk_0x274[0x278 - 0x274];
    /* 0x278 */ Vec3f unk_0x278;
    /* 0x284 */ Vec3f unk_0x284; /* starting position */
    /* 0x290 */ void* unk_0x290; /* effect */
    /* 0x294 */ void* unk_0x294; /* effect */
};

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x73];
    /* 0x73 */ u8 unk_0x73;
    /* 0x74 */ u8 unk_0x74[0xC8 - 0x74];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x24F];
    /* 0x24F */ u8 unk_0x24F;
    /* 0x250 */ u8 unk_0x250[0x354 - 0x250];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern "C" {
extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_8053D670; /* 1.0f */
extern const f32 lbl_8053D688;
extern const f32 lbl_8053D68C;
extern const f32 lbl_8053D690;
extern const f32 lbl_8053D6A4;
extern const f32 lbl_8053D6A8;
extern const f32 lbl_8053D6AC;
extern const f32 lbl_8053D6B0;
extern const f32 lbl_8053D6B4;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_80160650* actor, u32 soundId, s32 arg2);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 arg1, s32 arg2, s32 arg3);
}

static inline UnkEntry_8050EC80* getCurrentSlot() {
    return &lbl_8050EC80.mEntries[lbl_8050EC80.mIndex];
}

static inline u8 getSlotFlags() {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x73;
}

static inline u8 UnkStruct_80529DEC_getCount(const UnkStruct_80529DEC* self) {
    return self->unk_0x24F;
}

static inline void setSlotFlags(UnkEntry_8050EC80* slot, u8 flags) {
    slot->unk_0x73 |= flags;
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053D670;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80161290(UnkActor_80160650* self) {
    self->unk_0x060 = lbl_8053D6A4;
    self->unk_0x064 = lbl_8053D6A4;
    self->unk_0x068 = lbl_8053D6A8;
    self->unk_0x06C = lbl_8053D6A8;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x250 = 0;
    self->unk_0x26C = lbl_8053D68C;
    self->unk_0x278.x = lbl_8053D68C;
    self->unk_0x278.y = lbl_8053D68C;
    self->unk_0x278.z = lbl_8053D68C;
    self->unk_0x234 = 0x400;
    self->unk_0x278.z = lbl_8053D6AC;
    self->unk_0x23C = 10;
    self->unk_0x240 = (s32)(lbl_8053D688 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 30;
    self->unk_0x260 = (self->mParams >> 22) & 0x1F;
    self->mState = (self->mParams >> 4) & 0xF;
    self->unk_0x25C = self->mParams & 0xF;
    self->unk_0x264 = 0;
    self->unk_0x268 = 0;
    self->mAlpha = lbl_8053D6B0;
    if (self->unk_0x25C > 0) {
        self->unk_0x25C--;
    } else {
        self->unk_0x25C = -1;
    }
    self->unk_0x248 = lbl_8053D690 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x230 = 0;
    self->unk_0x0B0 = 0x20000;
    self->unk_0x254 = -1;
    if (self->mState == 2) {
        self->unk_0x11F = 1;
    }
    self->unk_0x290 = NULL;
    self->unk_0x294 = NULL;
    self->unk_0x284.x = self->mPos.x;
    self->unk_0x284.y = self->mPos.y;
    self->unk_0x284.z = self->mPos.z;
    if (self->mState == 2) {
        self->unk_0x234 = 0;
        self->unk_0x238 = 0;
        self->unk_0x248 = 0;
        self->unk_0x230 = 4;
    }
    if (self->mState == 3) {
        self->unk_0x234 = 10000;
        self->unk_0x278.z = lbl_8053D6B4;
        if (lbl_80529DEC.unk_0x24F < 99) {
            lbl_80529DEC.unk_0x24F++;
        } else {
            lbl_80529DEC.unk_0x24F = 99;
        }
        self->unk_0x23C = 30;
        fn_801F0E34(self, 0x400E5, 0);
        self->unk_0x230 = 5;
    }
    if ((self->mParams >> 27) != 0 && !self->unk_vt34()) {
        self->unk_0x0B0 = 0;
        return;
    }
    self->unk_0x290 = fn_8013CC50(self->mLayer, &self->mPos, 0x183, 0, 0, NULL, NULL, 1, lbl_8053D670);
    self->unk_0x294 = fn_8013CC50(self->mLayer, &self->mPos, 0x184, 0, 0, NULL, NULL, 1, lbl_8053D670);
    if ((self->unk_0x230 == 0 || self->unk_0x230 == 5) && lbl_8053AAF8->unk_0x7F == 1) {
        if (!(getSlotFlags() & 1)) {
            UnkStruct_80529DEC* gameData = &lbl_80529DEC;

            getCurrentSlot()->unk_0x73 |= 1;
            fn_8043D67C(lbl_8053AED0, 0x339, 0, gameData->unk_0x24F);
        }
    }
}
#pragma cplusplus reset
