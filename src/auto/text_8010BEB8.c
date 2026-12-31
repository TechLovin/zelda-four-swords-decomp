// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

extern const AnimFrame* lbl_80539EE0[2];
extern const f32 lbl_8053C470;
extern const f32 lbl_8053C47C;
extern const f32 lbl_8053C488;

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on
class UnkActor {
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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual int unkVirtual_0x3C();

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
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
    /* 0x090 */ u8 unk_0x090[0x11D - 0x90];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x244 - 0x11E];
    /* 0x244 */ u8 anim[1]; /* AnimPlayer, size unknown */
};

extern "C" {
void fn_801F5938(UnkActor* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_8010B40C(UnkActor* self, s32 state);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8010BEB8(UnkActor* self) {
    fn_801F5938(self);
    self->unk_0x060 = lbl_8053C488;
    self->unk_0x064 = lbl_8053C488;
    self->unk_0x068 = lbl_8053C47C;
    self->unk_0x06C = lbl_8053C47C;
    self->unk_0x070 = lbl_8053C488;
    self->unk_0x074 = lbl_8053C488;
    self->unk_0x078 = lbl_8053C47C;
    self->unk_0x07C = lbl_8053C47C;
    self->unk_0x080 = lbl_8053C488;
    self->unk_0x084 = lbl_8053C488;
    self->unk_0x088 = lbl_8053C47C;
    self->unk_0x08C = lbl_8053C47C;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539EE0, 2);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C470);
    if (self->unkVirtual_0x3C() > 0) {
        self->unk_0x11D = 0;
        fn_8010B40C(self, 5);
    }
}
#pragma cplusplus reset
