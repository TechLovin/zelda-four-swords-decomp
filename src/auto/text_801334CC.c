// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;
typedef struct UnkEffect UnkEffect;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Vec3fPair {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} Vec3fPair;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

#pragma cplusplus on

class UnkActor_801334CC {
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
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x11D - 0x94];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x238 - 0x11E];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x248 - 0x23C];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ u8 anim[0x288 - 0x250]; /* AnimPlayer */
    /* 0x288 */ UnkEffect* mEffect;
};

extern "C" {
extern const AnimFrame* lbl_8049EB80[3];
extern const f32 lbl_8053CCF0;
extern const f32 lbl_8053CD00;
extern const f32 lbl_8053CD08;
extern const f32 lbl_8053CD28;

void fn_801334CC(UnkActor_801334CC* self);
void fn_8010DF98(UnkActor_801334CC* self);
void fn_80132454(UnkActor_801334CC* self, s32 state);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    ((Vec3fPair*)dst)->xy = ((const Vec3fPair*)src)->xy;
    dst->z = src->z;
}

void fn_801334CC(UnkActor_801334CC* self) {
    Vec3f pos;

    fn_8010DF98(self);
    self->unk_0x238 = self->mParams & 1;
    self->unk_0x248 = (self->mParams >> 22) & 0x1F;
    self->unk_0x060 = lbl_8053CD28;
    self->unk_0x064 = lbl_8053CD28;
    self->unk_0x068 = lbl_8053CD08;
    self->unk_0x06C = lbl_8053CD08;
    self->unk_0x070 = self->unk_0x060;
    self->unk_0x074 = self->unk_0x064;
    self->unk_0x078 = self->unk_0x068;
    self->unk_0x07C = self->unk_0x06C;
    self->unk_0x080 = self->unk_0x060;
    self->unk_0x084 = self->unk_0x064;
    self->unk_0x088 = self->unk_0x068;
    self->unk_0x08C = self->unk_0x06C;
    fn_801D2608((AnimPlayer*)self->anim, lbl_8049EB80, 3);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053CCF0);
    self->mPos.z = lbl_8053CD08;
    self->unk_0x11D = 0;
    if (self->unk_0x238 == 1) {
        self->unk_0x11D = 1;
        Vec3f_copy(&pos, &self->mPos);
        self->mEffect = fn_8013CC50(self->mLayer, &pos, 0x184, 0, -1, NULL, NULL, 1, lbl_8053CD00);
        fn_80132454(self, 2);
    }
}
