// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mType; /* four-character code */
    /* 0x1A4 */ u8 unk_0x1A4[0x24C - 0x1A4];
    /* 0x24C */ s32 unk_0x24C;    /* number of 'GMTB' actors found */
    /* 0x250 */ s32 unk_0x250[3]; /* their indices, in random order */
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mActorCount;
} UnkActorManager;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8054177C; /* 1.0f */
extern const f32 lbl_8054178C; /* 6.0f */

UnkActorManager* fn_801F856C(void); /* actor manager */

static inline s32 UnkActorManager_getActorCount(const UnkActorManager* self) {
    return self->mActorCount;
}

static inline UnkActor* UnkActorManager_getActor(const UnkActorManager* self, s32 index) {
    return self->mActors[index];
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8054177C;
}

void fn_80310904(UnkActor* self) {
    const s32 actorCount = UnkActorManager_getActorCount(fn_801F856C());
    s32 count = 0;
    s32 i;
    s32 temp;

    for (i = 0; i < actorCount; i++) {
        UnkActor* actor = UnkActorManager_getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mType == 'GMTB') {
            self->unk_0x250[count] = i;
            count++;
            if (count >= 3) {
                break;
            }
        }
    }

    if (count == 0) {
        self->unk_0x11C = 0;
        return;
    }

    self->unk_0x24C = count;
    switch ((s32)(lbl_8054178C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))) {
        case 0:
            temp = self->unk_0x250[0];
            self->unk_0x250[0] = self->unk_0x250[1];
            self->unk_0x250[1] = temp;
            break;
        case 1:
            temp = self->unk_0x250[1];
            self->unk_0x250[1] = self->unk_0x250[2];
            self->unk_0x250[2] = temp;
            break;
        case 2:
            temp = self->unk_0x250[0];
            self->unk_0x250[0] = self->unk_0x250[2];
            self->unk_0x250[2] = temp;
            break;
        case 3:
            temp = self->unk_0x250[0];
            self->unk_0x250[0] = self->unk_0x250[1];
            self->unk_0x250[1] = self->unk_0x250[2];
            self->unk_0x250[2] = temp;
            break;
        case 4:
            temp = self->unk_0x250[0];
            self->unk_0x250[0] = self->unk_0x250[2];
            self->unk_0x250[2] = self->unk_0x250[1];
            self->unk_0x250[1] = temp;
            break;
        case 5:
            break;
    }
}
