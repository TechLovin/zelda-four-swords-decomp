// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x24C - 0x234];
    /* 0x24C */ s32 unk_0x24C; /* time to the next color change */
    /* 0x250 */ s32 unk_0x250; /* time left */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x278 - 0x258];
    /* 0x278 */ s32 mColor; /* 0-3 */
    /* 0x27C */ s32 mLastColor;
    /* 0x280 */ u8 unk_0x280[0x7C0 - 0x280];
    /* 0x7C0 */ JPABaseEmitter* mEmitters[2];
} UnkActor;

extern u16 lbl_8049F630[4][2]; /* effect ids, 2 per color */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053D0B4; /* 1.0f */
extern const f32 lbl_8053D110; /* 0.2f */
extern const f32 lbl_8053D114; /* 4.0f */

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
UnkStruct_8053AB10_0x28* fn_8013C824(void);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053D0B4;
}

static inline void UnkActor_deleteEmitters(UnkActor* self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->mEmitters[i] != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;

            fn_800EC240(manager, self->mEmitters[i]);
            self->mEmitters[i] = NULL;
        }
    }
}

BOOL fn_80149FDC(UnkActor* self) {
    s32 i;
    s32 color;

    if (self->unk_0x250 == 0) {
        return TRUE;
    }

    if (self->unk_0x24C == 0) {
        self->unk_0x24C = 300 - self->unk_0x250;
        self->unk_0x24C = self->unk_0x24C * lbl_8053D110;
        if (self->unk_0x24C < 8) {
            self->unk_0x24C = 8;
        }
        self->mColor++;
        self->mColor &= 3;
        if (self->unk_0x230 != 1 && self->unk_0x230 != 2) {
            switch (self->mColor) {
                case 0:
                    fn_801F0E34(self, 0x400BB, 0);
                    break;
                case 1:
                    fn_801F0E34(self, 0x400BC, 0);
                    break;
                case 2:
                    fn_801F0E34(self, 0x400BD, 0);
                    break;
                case 3:
                    fn_801F0E34(self, 0x400BE, 0);
                    break;
            }
        }
    }

    if (self->unk_0x250 != 1) {
        return FALSE;
    }

    self->mColor = self->mLastColor;
    i = 0;
    while (self->mLastColor == self->mColor && i < 100) {
        i++;
        self->mColor = lbl_8053D114 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        self->mColor &= 3;
    }
    self->mLastColor = self->mColor;

    for (i = 0; i < 2; i++) {
        if (self->mEmitters[i] != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;

            fn_800EC240(manager, self->mEmitters[i]);
            self->mEmitters[i] = NULL;
        }
    }

    color = self->mColor;
    self->mEmitters[0] = fn_8013CC50(self->mLayer, &self->mPos, lbl_8049F630[color][0], 0, 0, NULL, NULL, 1, lbl_8053D0B4);
    self->mEmitters[1] = fn_8013CC50(self->mLayer, &self->mPos, lbl_8049F630[color][1], 0, 0, NULL, NULL, 1, lbl_8053D0B4);
    if (self->unk_0x230 != 1 && self->unk_0x230 != 2) {
        fn_801F0E34(self, 0x400BF, 0);
    }
    self->unk_0x254 = 3600;
    return FALSE;
}
