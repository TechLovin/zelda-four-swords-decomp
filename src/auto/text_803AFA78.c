// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkObject_803AFA78 UnkObject_803AFA78;

typedef struct UnkVtable_803AFA78 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ void (*unk_0x14)(UnkObject_803AFA78* self, u32* soundId);
} UnkVtable_803AFA78;

struct UnkObject_803AFA78 {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ UnkVtable_803AFA78* vtable;
};

typedef struct UnkStruct_803AFA78 {
    /* 0x000 */ u8 unk_0x000[0x174];
    /* 0x174 */ UnkObject_803AFA78* unk_0x174[(0x244 - 0x174) / 4];
    /* 0x244 */ Vec3f unk_0x244;
    /* 0x250 */ u8 unk_0x250[0x2F0 - 0x250];
    /* 0x2F0 */ Vec3f unk_0x2F0[(0x3C0 - 0x2F0) / 12];
    /* 0x3BC */ u8 unk_0x3BC[0x3C0 - 0x3BC];
    /* 0x3C0 */ s32 unk_0x3C0[(0x4AC - 0x3C0) / 4]; /* picture of each slot */
    /* 0x4AC */ u8 unk_0x4AC[0x4C1 - 0x4AC];        /* slots being animated */
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 unk_0x4C2[0x4C4 - 0x4C2];
    /* 0x4C4 */ u8 mFrame;
    /* 0x4C5 */ u8 unk_0x4C5;
    /* 0x4C6 */ u8 mTimer;
    /* 0x4C7 */ u8 unk_0x4C7;
    /* 0x4C8 */ u8 mLast; /* index of the last animated slot, 0xFF if none */
} UnkStruct_803AFA78;

extern s32 lbl_804AF888[]; /* picture of each frame, -1 if none */
extern s32 lbl_804AF8CC[]; /* end time of each frame, -1 ends the animation */
extern const f32 lbl_805433D4;
extern const f32 lbl_80543414;
extern const f32 lbl_80543418;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void showEffect(UnkStruct_803AFA78* self, s32 slot, u16 id) {
    Vec3f pos;

    Vec3f_set(&pos, lbl_80543418 + self->unk_0x2F0[slot].x, self->unk_0x2F0[slot].y - lbl_80543414, self->unk_0x2F0[slot].z);
    fn_8013CC50(0, &pos, id, 1, 0, NULL, NULL, 1, lbl_805433D4);
}

static inline void playSound(UnkObject_803AFA78* object, u32 soundId) {
    object->vtable->unk_0x14(object, &soundId);
}

static inline void setSoundPos(UnkStruct_803AFA78* self, const Vec3f* pos) {
    self->unk_0x244.x = pos->x;
    self->unk_0x244.y = pos->y;
    self->unk_0x244.z = pos->z;
}

static inline void showEndEffects(UnkStruct_803AFA78* self) {
    s32 i;

    for (i = 0; i < self->mLast + 1; i++) {
        Vec3f pos1;
        Vec3f pos2;

        getEffectPos(&pos1, &self->unk_0x2F0[self->unk_0x4AC[i]]);
        fn_8013CC50(0, &pos1, 0xCB, 1, 0, NULL, NULL, 1, lbl_805433D4);
        getEffectPos(&pos2, &self->unk_0x2F0[self->unk_0x4AC[i]]);
        fn_8013CC50(0, &pos2, 0xCC, 1, 0, NULL, NULL, 1, lbl_805433D4);
        setSoundPos(self, &self->unk_0x2F0[self->unk_0x4AC[i]]);
        playSound(self->unk_0x174[self->unk_0x4AC[i]], 0x2000E);
    }
}

/* returns TRUE once the animation has ended */
static inline BOOL updateAnimation(UnkStruct_803AFA78* self) {
    s32 i;

    if (lbl_804AF8CC[self->mFrame] != -1) {
        if (self->mTimer >= lbl_804AF8CC[self->mFrame]) {
            self->mFrame++;
        }
        self->mTimer++;
    }
    for (i = 0; i < self->mLast + 1; i++) {
        if (lbl_804AF888[self->mFrame] == -1) {
            self->unk_0x3C0[i] = 0x3E;
        } else {
            self->unk_0x3C0[self->unk_0x4AC[i]] = lbl_804AF888[self->mFrame] + 0xDB;
        }
    }
    if (lbl_804AF8CC[self->mFrame] == -1) {
        showEndEffects(self);
        return TRUE;
    }
    return FALSE;
}

#pragma use_lmw_stmw on
void fn_803AFA78(UnkStruct_803AFA78* self) {
    BOOL done = FALSE;

    if (self->mLast != 0xFF) {
        if (updateAnimation(self)) {
            done = TRUE;
        }
    }
    if (self->mLast == 0xFF || done) {
        self->mLast = 0xFF;
        self->mState = 15;
    }
}
