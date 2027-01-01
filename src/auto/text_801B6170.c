// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0xCC */ UnkBox unk_0xCC;
} UnkScene;

typedef struct UnkActor {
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
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234[3];
    /* 0x240 */ s32 unk_0x240[3];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ s16 unk_0x260;
    /* 0x264 */ Vec3f unk_0x264[4];
    /* 0x294 */ s32 unk_0x294[3];
    /* 0x2A0 */ void* mEffects[20];
} UnkActor; // size 0x2F0

extern const u16 lbl_804A37E0[20];
extern s32 lbl_8053A118;
extern u8 lbl_8053ABF8;
extern const f32 lbl_8053EA10; /* 1.0f */
extern const f32 lbl_8053EA18;
extern const f32 lbl_8053EA3C;
extern const f32 lbl_8053EA58;
extern const f32 lbl_8053EA7C;
extern const f32 lbl_8053EA80;
extern const f32 lbl_8053EA84;
extern const f32 lbl_8053EA88;
extern const f32 lbl_8053EA8C;
extern const f32 lbl_8053EA90;

UnkScene* fn_802D6A9C(void);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline s32 UnkActor_getLayer(const UnkActor* self) {
    return self->mLayer;
}

static inline f32 UnkBox_getCenterX(const UnkBox* self) {
    return lbl_8053EA88 * (self->right - self->left) + self->left;
}

static inline f32 UnkBox_getCenterY(const UnkBox* self) {
    return lbl_8053EA88 * (self->bottom - self->top) + self->top;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_801B6170(UnkActor* self) {
    int i;

    self->unk_0x060 = lbl_8053EA7C;
    self->unk_0x064 = lbl_8053EA7C;
    self->unk_0x068 = lbl_8053EA80;
    self->unk_0x06C = lbl_8053EA80;
    self->unk_0x080 = lbl_8053EA84;
    self->unk_0x084 = lbl_8053EA84;
    self->unk_0x088 = lbl_8053EA3C;
    self->unk_0x08C = lbl_8053EA3C;
    for (i = 0; i < 3; i++) {
        self->unk_0x240[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        self->unk_0x234[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        self->unk_0x294[i] = 0;
    }
    for (i = 0; i < 20; i++) {
        self->mEffects[i] = NULL;
    }
    lbl_8053ABF8 = 0;
    self->unk_0x25C = lbl_8053EA10;
    self->unk_0x250 = (self->unk_0x090 >> 4) & 0xF;
    self->unk_0x254 = self->unk_0x090 & 0xF;

    if (self->unk_0x250 == 0 && self->unk_0x254 == 0) {
        UnkBox box = fn_802D6A9C()->unk_0xCC;
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.x = lbl_8053EA88 * (box.right - box.left) + box.left;
        pos.y = lbl_8053EA88 * (box.bottom - box.top) + box.top;
        Vec3f_copy(&pos, &self->mPos);
        pos.x += lbl_8053EA8C;
        pos.y += lbl_8053EA90;
        for (i = 0; i < 20; i++) {
            self->mEffects[i] = fn_8013CC50(self->mLayer, &pos, lbl_804A37E0[i], 0, 0, NULL, NULL, 1, lbl_8053EA10);
        }
    }

    self->unk_0x24C = 0;
    for (i = 0; i < 4; i++) {
        Vec3f_copy(&self->unk_0x264[i], &self->mPos);
    }
    self->unk_0x258 = lbl_8053EA18;
    self->unk_0x260 = 0;
    if (self->unk_0x250 == 0) {
        lbl_8053A118 = 3;
        self->mState = 0;
    } else {
        self->mPos.z = lbl_8053EA58;
        self->mState = 8;
    }
}
