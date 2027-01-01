// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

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

/* same list as in text_80215E48.c; here an entry is a player, its id the place (negative: not there yet) */
typedef struct UnkEntryList {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ UnkEntry mEntries[1]; // mCount entries
} UnkEntryList;

/* same actor as in text_801ECFBC.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x230 - 0x8];
    /* 0x230 */ s32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ s32 mPlayerCount;
    /* 0x2AC */ u8 unk_0x2AC[0x2B8 - 0x2AC];
    /* 0x2B8 */ UnkEntryList mResults;
} UnkActor;

extern "C" {
extern f32 lbl_80539D40[]; /* __float_max */
extern const f32 lbl_8053F6D0; /* 0.6f */

UnkScene* fn_802D6A9C(void);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E578(s32 player); /* the player's previous position */
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_801EC7B8(UnkActor* self);
void fn_801ECB08(UnkActor* self, u32 state);
void fn_801F0D20(UnkActor* self, u32 soundId);
bool fn_80215C6C(UnkEntryList* self, s32 index);
void fn_80215D8C(UnkEntryList* self, s32 index);
s32 fn_80215E48(UnkEntryList* self, s32 index);
s32 fn_80215E98(UnkEntryList* self); /* number of entries with an id */
void fn_80215FB8(UnkEntryList* self, s32 index, s32 id, f32 time);
bool fn_8021606C(UnkEntryList* self);
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline u8 UnkEntryList_hasId(UnkEntryList* self, s32 index) {
    return fn_80215E48(self, index) >= 0 ? TRUE : FALSE;
}

static inline BOOL isPlayerOnLayer(s32 player, s32 layer) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

/* when in this frame the player passed x: 1.0f is the end of it, 0.0f the start */
static inline f32 getCrossingTime(s32 player, f32 goalX) {
    f32 x = fn_8023E724(player)->x;
    f32 distance = x - fn_8023E578(player)->x;
    f32 time = 1.0f;
    f32 step;
    f32 timeStep = lbl_8053F6D0;
    f32 pos;

    step = timeStep * distance;
    pos = x - step;
    while (pos < goalX) {
        time -= timeStep;
        pos -= step;
        if (time <= 0.0f) {
            break;
        }
    }
    if (time > 1.0f) {
        time = 1.0f;
    } else if (time < 0.0f) {
        time = 0.0f;
    }
    return time;
}

typedef struct UnkCrossings {
    /* 0x0 */ u8 crossed[4]; // for each player
    /* 0x4 */ f32 times[4];
} UnkCrossings;

/* index of the player who crossed the line first, -1 if none did */
static inline s32 findFirst(const u8* crossed, const f32* times, s32 count) {
    f32 minTime = lbl_80539D40[0];
    s32 first = -1;
    s32 i;

    for (i = 0; i < count; i++) {
        if (crossed[i] && times[i] <= minTime) {
            first = i;
            minTime = times[i];
        }
    }
    return first;
}

static inline bool UnkEntryList_isComplete(UnkEntryList* self) {
    return self->mCount == fn_80215E98(self);
}

void fn_801EC7B8(UnkActor* self) {
    u8 crossed[4];
    f32 times[4];
    int count = 0;

    for (int i = 0; i < 4; i++) {
        crossed[i] = FALSE;
        times[i] = 1.0f;
    }

    const UnkBox* box = getLayerBox(self->mLayer);
    f32 goalX = 88.0f + box->left;
    f32 middleY = 0.5f * (box->top + box->bottom);

    for (int i = 0; i < self->mPlayerCount; i++) {
        if (!UnkEntryList_hasId(&self->mResults, i) && isPlayerOnLayer(i, self->mLayer) &&
            fn_8023E724(i)->y > middleY && fn_8023E724(i)->x < goalX) {
            crossed[i] = TRUE;
            times[i] = getCrossingTime(i, goalX);
            count++;
        }
    }

    if (count > 0) {
        fn_801F0D20(self, 0x3A);
        int place = fn_80215E98(&self->mResults);
        while (count > 0) {
            f32 minTime = lbl_80539D40[0];
            int first = -1;

            for (int i = 0; i < self->mPlayerCount; i++) {
                if (crossed[i] && times[i] <= minTime) {
                    first = i;
                    minTime = times[i];
                }
            }
            fn_80215FB8(&self->mResults, first, place, times[first]);
            fn_80215D8C(&self->mResults, first);
            if (place == 0 && fn_80215C6C(&self->mResults, first)) {
                self->unk_0x230 |= 0x2000;
            }
            crossed[first] = FALSE;
            count--;
            place++;
        }
    }

    if (UnkEntryList_isComplete(&self->mResults)) {
        fn_801ECB08(self, 0xB);
    } else if (fn_8021606C(&self->mResults)) {
        for (int i = 0; i < self->mPlayerCount; i++) {
            if (!UnkEntryList_hasId(&self->mResults, i)) {
                fn_80215D8C(&self->mResults, i);
            }
        }
        fn_801F0D20(self, 0x3B);
        fn_801ECB08(self, 0xB);
    }
}
