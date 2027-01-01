// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} UnkEffect;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xD0];
    /* 0xD0 */ f32 unk_0xD0;
} UnkScene;

extern const f32 lbl_80540820; /* 24.0f */
extern const f32 lbl_80540824; /* 16.0f */
extern const f32 lbl_80540828; /* 1.0f */
extern const f32 lbl_8054082C; /* 4.0f */
extern const f32 lbl_80540830; /* 0.0f */

#pragma cplusplus on
class UnkActor_802A7D40 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x114 - 0x94];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ UnkEffect* mEffect;
};

extern "C" UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
extern "C" void fn_801F0E34(UnkActor_802A7D40* actor, u32 soundId, s32 arg2);
extern "C" u8 fn_801F2B7C(UnkActor_802A7D40* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */
extern "C" void fn_801F3668(UnkActor_802A7D40* self);
extern "C" UnkScene* fn_802D6A9C(void);
extern "C" void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

static inline void UnkEffect_stop(UnkEffect* effect) {
    effect->mFlags |= 1;
    effect->unk_0x24 = 1;
}

static inline int abs(int n) {
    return __abs(n);
}

static inline s32 UnkActor_getHeight(const UnkActor_802A7D40* self, const UnkScene* scene) {
    return self->mPos.y - scene->unk_0xD0;
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802A7D40(UnkActor_802A7D40* self) {
    UnkScene* scene = fn_802D6A9C();

    switch (self->mState) {
        case 0:
            self->mTimer--;
            if (self->mTimer == 0) {
                self->mState = 1;
                switch ((u8)self->unk_0x090) {
                    case 1:
                        (s32)(self->mPos.x - scene->unk_0xD0);
                        UnkActor_getHeight(self, scene);
                        switch ((s32)(self->mPos.z - scene->unk_0xD0)) {
                            default:
                                break;
                        }
                        break;
                }
            }
            break;
        case 1:
            if (self->unkVirtual_0x34()) {
                self->mState = 2;
                self->mTimer = 1;
            }
            break;
        case 2:
            if (self->mTimer == 0) {
                if (self->mEffect == 0) {
                    Vec3f pos;
                    Vec3f_set(&pos, lbl_80540824 + self->mPos.x, lbl_80540820 + self->mPos.y, self->mPos.z);
                    self->mEffect = fn_8013CC50(self->mLayer, &pos, 0x173, 1, 0, 0, 0, 1, lbl_80540828);
                    self->mState = 3;
                    self->mPos.x += lbl_80540824;
                    self->mPos.y += lbl_80540820;
                    fn_801F0E34(self, 0x30001, 0);
                    self->mTimer = 20;
                }
            } else {
                self->mTimer--;
            }
            break;
        case 3:
            fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8054082C, lbl_80540830);
            fn_801F2B7C(self, self->unk_0x114, -1, 6);
            self->mTimer--;
            if (self->mTimer == 0) {
                self->mState = 4;
            }
            break;
        case 4:
        default:
            if (self->mEffect != 0) {
                UnkEffect_stop(self->mEffect);
                self->mEffect = 0;
            }
            fn_801F3668(self);
            break;
    }
}
#pragma cplusplus reset
