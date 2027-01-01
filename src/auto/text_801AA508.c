// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_801AA508 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ s32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x198 - 0x10C];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; /* countdown to the next frame */
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240; /* frame */
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 mType;
    /* 0x25C */ s32 unk_0x25C; /* first frame */
    /* 0x260 */ s32 unk_0x260; /* animation */
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268; /* id of the actor that spawned this one */
    /* 0x26C */ u8 unk_0x26C;
    /* 0x270 */ s32 unk_0x270[4]; /* ids of the spawned actors */
    /* 0x280 */ Vec3f unk_0x280[4];
    /* 0x2B0 */ u8 unk_0x2B0; /* animation finished */
    /* 0x2B2 */ u16 unk_0x2B2; /* angle */
    /* 0x2B4 */ f32 unk_0x2B4;
    /* 0x2B8 */ void* unk_0x2B8; /* effect */
} UnkActor_801AA508;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u16 lbl_8053A108; /* effect id */
extern s32 lbl_8053ABD0; /* number of these actors of type 5 */
extern void* lbl_8053AF80; /* sound manager */
extern const f32 lbl_8053E6E0;
extern const f32 lbl_8053E6E8; /* 1.0f */
extern const f32 lbl_8053E700;
extern const f32 lbl_8053E724;
extern const f32 lbl_8053E728;
extern const f32 lbl_8053E72C;
extern const f32 lbl_8053E730;
extern const f32 lbl_8053E734;
extern const f32 lbl_8053E738;
extern const f32 lbl_8053E73C;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80458F9C(void* self, u32 fadeCount);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053E6E8;
}

static inline void UnkActor_801AA508_setAnimation(UnkActor_801AA508* self, s32 animation) {
    if (self->unk_0x260 != animation) {
        self->unk_0x260 = animation;
        self->unk_0x2B0 = FALSE;
        self->unk_0x234 = 0;
        self->unk_0x240 = 0;
        self->unk_0x25C = self->unk_0x264 * 8;
        switch (self->unk_0x260) {
            case 2:
                self->unk_0x240 = 3;
                break;
            case 4:
                self->unk_0x240 = 3;
                /* fallthrough */
            case 3:
                self->unk_0x25C += 4;
                break;
        }
        self->unk_0x24C = self->unk_0x25C + self->unk_0x240;
    }
}

void fn_801AA508(UnkActor_801AA508* self) {
    s32 i;

    self->unk_0x060 = lbl_8053E724;
    self->unk_0x064 = lbl_8053E724;
    self->unk_0x068 = lbl_8053E728;
    self->unk_0x06C = lbl_8053E728;
    self->unk_0x080 = lbl_8053E72C;
    self->unk_0x084 = lbl_8053E72C;
    self->unk_0x088 = lbl_8053E730;
    self->unk_0x08C = lbl_8053E730;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x270[i] = -1;
        self->unk_0x280[i].x = self->mPos.x;
        self->unk_0x280[i].y = self->mPos.y;
        self->unk_0x280[i].z = self->mPos.z;
    }
    self->unk_0x0B0 = 0x5040004;
    self->unk_0x108 = 10000;
    self->mType = self->mParams & 0xF;
    self->unk_0x268 = -1;
    self->unk_0x25C = 0;
    self->unk_0x260 = -1;
    self->unk_0x264 = 0;
    self->unk_0x254 = 0;
    self->unk_0x2B4 = lbl_8053E6E0;
    self->unk_0x2B2 = lbl_8053E734 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x2B2 &= 3;
    self->unk_0x2B2 <<= 14;
    self->unk_0x2B2 += 0x2000;
    self->unk_0x2B8 = NULL;
    self->unk_0x2B0 = FALSE;
    self->unk_0x24C = 0;
    self->unk_0x250 = 1;
    self->unk_0x26C = 0;
    if (self->mType != 0 && self->mType != 5) {
        self->unk_0x264 = self->mParams - 1;
        UnkActor_801AA508_setAnimation(self, 0);
        self->unk_0x060 = lbl_8053E724;
        self->unk_0x064 = lbl_8053E724;
        self->unk_0x068 = lbl_8053E728;
        self->unk_0x06C = lbl_8053E728;
        self->mState = 5;
    } else {
        self->unk_0x250 = 4;
        self->unk_0x240 = self->unk_0x250;
        self->unk_0x080 = lbl_8053E738;
        self->unk_0x084 = lbl_8053E738;
        self->unk_0x088 = lbl_8053E73C;
        self->unk_0x08C = lbl_8053E73C;
        self->unk_0x2B8 = fn_8013CC50(self->mLayer, &self->mPos, lbl_8053A108, 0, 0, NULL, NULL, 1, lbl_8053E6E8);
        for (i = 0; i < 4; i++) {
            s32 id;

            self->unk_0x270[i] = fn_801F9484(fn_801F856C(), 'TTAT', self->mLayer, &self->unk_0x280[i], i + 1, -1, -1);
            id = self->unk_0x270[i];
            if (id >= 0) {
                UnkActor_801AA508* child = fn_801F666C(fn_801F856C(), id);
                if (child != NULL) {
                    child->unk_0x268 = self->mId;
                }
            }
        }
        self->unk_0x244 = lbl_8053E700 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        self->unk_0x244 &= 1;
        self->unk_0x248 = 0x100;
        if (self->mType == 0 || lbl_8053ABD0 != 0) {
            self->mState = 1;
        } else if (lbl_8053ABD0 == 0) {
            fn_80458F9C(lbl_8053AF80, 60);
            self->mState = 0;
            lbl_8053ABD0++;
        }
    }
}
