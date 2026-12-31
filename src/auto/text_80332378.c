// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x38];
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ u8 unk_0x44[0x22C];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C[0x2D];
    /* 0x2A9 */ u8 unk_0x2A9;
    /* 0x2AA */ u8 unk_0x2AA[0xA];
    /* 0x2B4 */ f32 unk_0x2B4;
    /* 0x2B8 */ u8 unk_0x2B8[0x4];
    /* 0x2BC */ f32 unk_0x2BC;
} UnkActor;

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

extern "C" {
extern const f32 lbl_80541E9C; /* 0.0f */

UnkScene* fn_802D6A9C(void);
void fn_801F11B4(UnkActor* self);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_80332378(UnkActor* self);
}

u8 fn_80332378(UnkActor* self) {
    Vec3f normal;
    u8 result;

    normal.x = normal.y = normal.z = lbl_80541E9C;
    result = fn_801F2618(self, &normal, 0);
    if (result == 1) {
        s32 layer;

        fn_801F11B4(self);
        layer = self->mLayer;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 1 && normal.y < lbl_80541E9C) {
            self->unk_0x2BC = lbl_80541E9C;
        }
    } else {
        s32 layer;

        if (self->unk_0x270 > 0) {
            if (self->unk_0x270 != self->unk_0x274) {
                self->unk_0x274 = self->unk_0x270;
                self->unk_0x278 = 5;
            } else {
                self->unk_0x278--;
                if (self->unk_0x278 <= 0) {
                    self->unk_0x270 = 0;
                    self->unk_0x274 = 0;
                }
            }
        }
        layer = self->mLayer;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 1 && self->unk_0x2A9 == 1 &&
            lbl_80541E9C == self->unk_0x2B4) {
            self->unk_0x40 = lbl_80541E9C;
            self->unk_0x2BC = lbl_80541E9C;
        }
    }
    return result;
}
