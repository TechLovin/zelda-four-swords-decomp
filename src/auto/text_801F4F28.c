// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xBC - 0x18];
    /* 0x0BC */ s32 unk_0xBC;
    /* 0x0C0 */ s32 unk_0xC0; // index into lbl_8046A00C
    /* 0x0C4 */ u8 unk_0x0C4[0xFC - 0xC4];
    /* 0x0FC */ s32 unk_0xFC;
    /* 0x100 */ u8 unk_0x100[0x10C - 0x100];
    /* 0x10C */ s32 mPlayer; // player that defeated the actor, not 0-3 if none
    /* 0x110 */ u8 unk_0x110[0x11C - 0x110];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C; // flag index, -1 if none
    /* 0x170 */ u8 unk_0x170[0x18C - 0x170];
    /* 0x18C */ s32 unk_0x18C; // item drop table, 0 if none
    /* 0x190 */ u8 unk_0x190[0x198 - 0x190];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x1A8 - 0x19C];
    /* 0x1A8 */ u8 unk_0x1A8;
} UnkActor; // only the start is known

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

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

typedef struct UnkEffect UnkEffect;

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8046A00C[5]; // effect scales
extern const f32 lbl_8053F774;    /* 1.0f */
extern const f32 lbl_8053F7D8;    /* 0.2f */

void* fn_8013C824(void);
void fn_8013C830(void* self, s32 player, UnkEffect* effect); /* gives an effect the player's color */
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_801CB434(s32 layer, const Vec3f* pos, u8 type); /* spawns a rupee */
s32 fn_801CCDA4(void);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801F52A4(UnkActor* actor); /* drops items */
s32 fn_801F6718(void* manager, s32 player, s32 layer, const Vec3f* pos, s32 amount, s32 arg5); /* spawns a 'SCRE' */
s32 fn_801F7A08(void* manager, u32 type); /* first actor id with that name, -1 if none */
s32 fn_801F7A6C(void* manager);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, u32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8022F340(s32 index);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
s32 fn_802357E0(s32 index);
void fn_802359A4(s32 index, s32 amount);
void fn_80235B68(s32 index, s32 arg1);
void* fn_802D6A9C(void);
void fn_802D766C(void* self, u8 arg1, s32 layer);
void fn_802D7704(void* self, s32 index, u8 arg2, s32 layer);
u8 fn_802DE814(void);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F774;
}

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

// Same code as fn_801EE4F0, inlined here.
static inline f32 getEffectScale(const UnkActor* self) {
    return lbl_8046A00C[self->unk_0xC0];
}

static inline UnkEffect* spawnEffect(UnkActor* self, u16 id) {
    return fn_8013CC50(self->mLayer, &self->mPos, id, 1, 1, NULL, NULL, 1, getEffectScale(self));
}

// Same code as fn_801F3668, inlined here.
static inline void setDefeatedFlag(UnkActor* self) {
    s32 index;

    self->unk_0x11C = 0;
    index = self->unk_0x16C;
    if (index != -1) {
        fn_802D7704(fn_802D6A9C(), index, self->unk_0x1A8, self->mLayer);
    } else {
        fn_802D766C(fn_802D6A9C(), self->unk_0x1A8, self->mLayer);
    }
}

void fn_801F4F28(UnkActor* self) {
    s32 player;
    UnkEffect* effect;

    if (lbl_8053AAF8->unk_0x7E != 0 && self->unk_0x1A8 == 1 && fn_801F7A6C(fn_801F856C()) == 1) {
        fn_801CB434(self->mLayer, &self->mPos, 0);
    } else if (self->unk_0x18C != 0 && lbl_8053AAF8->unk_0x7E != 0 && lbl_8053AAF8->unk_0x7F != 0 && !fn_802DE814() &&
               isStageBitSet(lbl_80529DEC.unk_0x118, lbl_80529DEC.unk_0x11C) &&
               UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053F7D8 && self->mPlayer >= 0 && self->mPlayer < 4 &&
               fn_8022F340(self->mPlayer) == fn_801CCDA4() && fn_801F7A08(fn_801F856C(), 'CRTL') < 0) {
        fn_801F9484(fn_801F856C(), 'CRTL', self->mLayer, &self->mPos, 0, -1, -1);
    } else if (self->unk_0x18C != 0) {
        fn_801F52A4(self);
    }

    effect = fn_8013CC50(self->mLayer, &self->mPos, 0x172, 1, 1, NULL, NULL, 1, getEffectScale(self));
    fn_8013CC50(self->mLayer, &self->mPos, 0x173, 1, 1, NULL, NULL, 1, getEffectScale(self));

    player = self->mPlayer;
    if (player >= 0 && player < 4) {
        fn_8013C830(fn_8013C824(), player, effect);
        if (fn_8022F514(self->mPlayer)) {
            self->mPlayer = fn_8022F3DC(self->mPlayer);
        }
        if (self->unk_0xFC == 1) {
            s32 amount;

            fn_802359A4(self->mPlayer, fn_802357E0(self->mPlayer));
            amount = fn_802357E0(self->mPlayer);
            fn_801F6718(fn_801F856C(), self->mPlayer, self->mLayer, &self->mPos, amount, 0);
        }
        fn_80235B68(self->mPlayer, self->unk_0x198);
    }

    if (self->unk_0xBC == 3 || self->unk_0xBC == 4) {
        fn_801F0E34(self, 0x400F0, 0);
    } else {
        fn_801F0E34(self, 0x40003, 0);
    }
    setDefeatedFlag(self);
}
