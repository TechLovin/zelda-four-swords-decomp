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

/* same actor as in text_801A3944.c */
typedef struct UnkActor801A3944 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u32 mResTag;
    /* 0x238 */ u32 mResId;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244[5];
    /* 0x258 */ s32 unk_0x258[5];
    /* 0x26C */ s32 unk_0x26C[5];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
} UnkActor801A3944;

/* pairs of resource tag and id */
extern u32 lbl_804A2C80[];
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053E5B0; /* 5.99f */
extern const f32 lbl_8053E5B4; /* 1.0f */
extern const f32 lbl_8053E5B8; /* 16.0f */
extern const f32 lbl_8053E5BC; /* 8.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053E5B4;
}

static inline void setState(UnkActor801A3944* actor, s32 state) {
    actor->unk_0x230 = state;
}

void fn_801A3610(UnkActor801A3944* actor) {
    s32 count;
    s32 i;
    u32 tag;
    u32 id;
    s32 index;
    Vec3f pos;

    switch (actor->unk_0x230) {
        case 0:
            if (actor->unk_0x280 != 0) {
                break;
            }
            for (i = 0; i < actor->unk_0x240; i++) {
                if (actor->unk_0x244[i] == -1) {
                    tag = actor->mResTag;
                    id = actor->mResId;
                    if (tag == 0) {
                        index = lbl_8053E5B0 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
                        tag = lbl_804A2C80[index];
                        id = lbl_804A2C80[index + 1];
                    }

                    pos.x = actor->mPos.x;
                    pos.y = actor->mPos.y;
                    pos.z = actor->mPos.z;
                    pos.x = (i & 1) ? pos.x - lbl_8053E5B8 * i : pos.x + lbl_8053E5B8 * i;
                    pos.x += lbl_8053E5BC - lbl_8053E5B8 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
                    pos.y += lbl_8053E5BC - lbl_8053E5B8 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);

                    actor->unk_0x244[i] = fn_801F9484(fn_801F856C(), tag, actor->mLayer, &pos, id, -1, -1);
                    if (actor->unk_0x244[i] != 0) {
                        fn_801F9484(fn_801F856C(), 'HBMB', actor->mLayer, &pos, 0xB, -1, -1);
                    }
                }
            }
            setState(actor, 1);
            /* fallthrough */
        case 1:
            if (actor->unk_0x280 != 0) {
                break;
            }
            count = 0;
            for (i = 0; i < actor->unk_0x240; i++) {
                if (fn_801F666C(fn_801F856C(), actor->unk_0x244[i]) == NULL) {
                    actor->unk_0x244[i] = -1;
                    if (actor->unk_0x23C == 0) {
                        setState(actor, 0);
                        actor->unk_0x280 = 1200;
                        return;
                    }
                    count++;
                }
            }
            actor->unk_0x280 = 8;
            if (count == actor->unk_0x240 && actor->unk_0x23C == 1) {
                actor->unk_0x280 = 1200;
                setState(actor, 0);
            }
            break;
    }

    if (actor->unk_0x280 > 0) {
        actor->unk_0x280--;
    }
    if (actor->unk_0x284 > 0) {
        actor->unk_0x284--;
    }
    if (actor->unk_0x288 > 0) {
        actor->unk_0x288--;
    }
}
