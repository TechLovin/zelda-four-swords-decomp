// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x248 - 0x9C];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C; /* timer */
    /* 0x250 */ s32 unk_0x250; /* duration of the state */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258; /* target speed (inferred) */
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

#pragma cplusplus on

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern f32 lbl_80539D40[];     /* __float_max */
extern const f32 lbl_8053EAF0; /* 1.0f */
extern const f32 lbl_8053EAF4; /* 0.4f */
extern const f32 lbl_8053EAFC; /* 0.0f */
extern const f32 lbl_8053EB04; /* 10.0f */
extern const f32 lbl_8053EB08; /* 100.0f */
extern const f32 lbl_8053EB0C; /* 14400.0f */
extern const f32 lbl_8053EB10; /* 1.5f */
extern const f32 lbl_8053EB14; /* 0.35f */

void fn_801B78DC(UnkActor* self, u8 isBlocked);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801CF6B8(UnkActor* self);
s32 fn_801CF720(UnkActor* self, s32 direction);
bool fn_801CFD68(UnkActor* self, s32 direction, f32 distance);
bool fn_801D0B44(UnkActor* self, s32 player);                  /* can the player be targeted */
f32 fn_801D0DA0(UnkActor* self, s32 player, const Vec3f* pos); /* squared distance to the player */
Vec3f* fn_8023E724(s32 player);                                /* the player's position */
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline bool isWithin(f32 distance, f32 range) {
    return distance <= range;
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053EAF0;
}

/* 0: stand, 1: walk, 2: run at a player */
static inline void setState(UnkActor* self, s32 state) {
    switch (state) {
        case 0:
            self->unk_0x250 = fn_801CD664(61) + 40;
            self->unk_0x258 = lbl_8053EAFC;
            break;
        case 1:
            self->unk_0x250 = fn_801CD664(41) + 60;
            self->unk_0x258 = lbl_8053EAF4;
            if (self->mState != 2) {
                self->mDirection = fn_801CF6B8(self);
            }
            break;
        case 2:
            self->unk_0x250 = fn_801CD664(41) + 60;
            self->unk_0x258 = lbl_8053EB10;
            break;
    }
    self->unk_0x24C = 0;
    self->mState = state;
}

/* run at the nearest player that is in line with the actor and not behind a wall */
static inline void chasePlayer(UnkActor* self) {
    bool found = false;
    f32 distance;

    if (self->unk_0x24C >= 30) {
        s32 direction = 0;
        f32 minDistance = lbl_80539D40[0];

        for (s32 i = 0; i < 4; i++) {
            if (fn_801D0B44(self, i)) {
                f32 dx = __fabsf(self->mPos.x - fn_8023E724(i)->x);
                f32 dy = __fabsf(self->mPos.y - fn_8023E724(i)->y);

                f32 range = lbl_8053EB04;

                if (dx <= range) {
                    distance = fn_801D0DA0(self, i, &self->mPos);

                    if (lbl_8053EB08 < distance && distance < lbl_8053EB0C && distance < minDistance) {
                        if (self->mPos.y < fn_8023E724(i)->y) {
                            if (!fn_801CFD68(self, 2, dy)) {
                                minDistance = distance;
                                direction = 2;
                                found = true;
                            }
                        } else {
                            if (!fn_801CFD68(self, 3, dy)) {
                                minDistance = distance;
                                direction = 3;
                                found = true;
                            }
                        }
                    }
                } else if (isWithin(dy, lbl_8053EB04)) {
                    distance = fn_801D0DA0(self, i, &self->mPos);

                    if (lbl_8053EB08 < distance && distance < lbl_8053EB0C && distance < minDistance) {
                        if (self->mPos.x < fn_8023E724(i)->x) {
                            if (!fn_801CFD68(self, 0, dx)) {
                                minDistance = distance;
                                direction = 0;
                                found = true;
                            }
                        } else {
                            if (!fn_801CFD68(self, 1, dx)) {
                                minDistance = distance;
                                direction = 1;
                                found = true;
                            }
                        }
                    }
                }
            }
        }

        if (found) {
            setState(self, 2);
            self->mDirection = direction;
        }
    }
}

void fn_801B78DC(UnkActor* self, u8 isBlocked) {
    switch (self->mState) {
        case 0:
        case 1:
            chasePlayer(self);
            break;
    }

    switch (self->mState) {
        case 0:
            if (self->unk_0x24C >= self->unk_0x250) {
                setState(self, 1);
            }
            break;
        case 1:
        case 2:
            if (isBlocked) {
                self->mDirection = fn_801CF720(self, self->mDirection);
                self->unk_0x250 += 10;
            } else if (self->unk_0x24C >= self->unk_0x250) {
                if (self->mState == 1) {
                    if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EB14) {
                        setState(self, 0);
                    } else {
                        setState(self, 1);
                    }
                } else {
                    setState(self, 1);
                }
            }
            break;
        case 3:
            if (self->unk_0x24C > 1 && self->mPos.z <= lbl_8053EAFC) {
                setState(self, 0);
            }
            break;
    }
}
