// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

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
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct UnkEntry {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u8 unk_0x4[0x20];
} UnkEntry; // size 0x24

/* same list as in text_80215E48.c; an entry is a player, its id the place */
typedef struct UnkEntryList {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ UnkEntry mEntries[1]; // mCount entries
} UnkEntryList;

/* same actor as in text_801EC7B8.c and text_801ECFBC.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ u32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x2A8 - 0x250];
    /* 0x2A8 */ s32 mPlayerCount;
    /* 0x2AC */ s32 mSwitchId; // 0 if none
    /* 0x2B0 */ s32 mPlayer;   // -1 if none
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B6 */ s16 mTimer;
    /* 0x2B8 */ UnkEntryList mResults;
} UnkActor;

extern "C" {
extern void* lbl_8053AAF8;
extern void* lbl_8053AF80;

void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void); /* returns a lazily constructed singleton */
void fn_80138B7C(void* arg0);
s32 fn_801CD664(s32 max);                                                      /* random integer in [0, max) */
s32 fn_801D0020(UnkActor* self, const Vec2f* pos, s32 player, u8 useShortAxis); /* direction to the player */
void fn_801ECB08(UnkActor* self, u32 state);
void fn_801ED968(s16* timer);
void fn_801F0D20(UnkActor* self, u32 soundId);
s32 fn_80215E58(UnkEntryList* self, s32 id);
void fn_8021600C(UnkEntryList* self);
void fn_802160F4(UnkEntryList* self);
void fn_8022AF78(void);
void fn_8022B064(void);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
s32 fn_80230498(s32 player, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_80230534(s32 arg0);
void fn_80230BF4(s32 player, s32 direction);
u8 fn_80236B50(s32 player);
void fn_8023764C(s32 player, s32 arg1);
UnkScene* fn_802D6A9C(void);
void fn_802D8050(UnkScene* self, s32 index, u8 set, u8 value);
void fn_80458F9C(void* self, u32 fadeCount);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline void setSwitch(s32 switchId, u8 set) {
    if (switchId != 0) {
        fn_802D8050(fn_802D6A9C(), switchId, set, 0xFF);
    }
}

static inline s32 getLeader(s32 player) {
    if (fn_8022F514(player)) {
        return fn_8022F3DC(player);
    }
    return player;
}

/* puts the numbers from 0 to count - 1 in a random order */
static inline void shuffle(s32* order, s32 count) {
    s32 values[4];

    for (int i = 0; i < 4; i++) {
        order[i] = i;
        values[i] = i;
    }
    if (count >= 2) {
        s32 remaining = count;

        for (int i = 0; i < count; i++) {
            s32 index = fn_801CD664(remaining);

            order[i] = values[index];
            for (int j = index; j < remaining - 1; j++) {
                values[j] = values[j + 1];
            }
            remaining--;
        }
    }
}

static inline void fadeOut() {
    fn_80119998(fn_80119DD0(), 120, 0, 2, 0, 0, 0, 0);
    fn_80458F9C(lbl_8053AF80, 60);
}
