// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct AnimPlayer AnimPlayer;
typedef struct UnkList_80128398 UnkList_80128398;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

class UnkActor_80127958 {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x11D - 0x94];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x234 - 0x11E];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x258 - 0x23C];
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259[0x27C - 0x259];
    /* 0x27C */ u8 anim[0x2B4 - 0x27C]; /* AnimPlayer */
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B5 */ u8 unk_0x2B5;
    /* 0x2B6 */ u8 unk_0x2B6;
    /* 0x2B7 */ u8 unk_0x2B7;
};

extern "C" {
extern const AnimFrame* lbl_8049E400[9];
extern const f32 lbl_8053CAA0;
extern const f32 lbl_8053CAA8; /* 0.0f */
extern const f32 lbl_8053CABC;
extern const f32 lbl_8053CAD0;
extern const f32 lbl_8053CAD4;

void fn_80126A4C(UnkActor_80127958* self, u32 state);
void fn_80128398(UnkList_80128398* self, UnkActor_80127958* actor);
UnkList_80128398* fn_801283E8(void);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801F5938(UnkActor_80127958* self);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80127958(UnkActor_80127958* self) {
    fn_801F5938(self);
    if (self->mParams & 1) {
        self->unk_0x258 = 1;
    }
    self->unk_0x234 = (self->mParams >> 22) & 0x1F;
    self->unk_0x238 = (self->mParams >> 8) & 0xFF;
    self->unk_0x60 = lbl_8053CAD0;
    self->unk_0x64 = lbl_8053CABC;
    self->unk_0x68 = lbl_8053CAD4;
    self->unk_0x6C = lbl_8053CAA0;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = self->unk_0x60;
    self->unk_0x84 = self->unk_0x64;
    self->unk_0x88 = self->unk_0x68;
    self->unk_0x8C = self->unk_0x6C;
    fn_801D2608((AnimPlayer*)self->anim, lbl_8049E400, 9);
    fn_801D22DC((AnimPlayer*)self->anim, 6, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053CAA8);
    self->unk_0x2B6 = 0;
    self->unk_0x2B7 = 0;
    self->unk_0x2B5 = 0;
    self->unk_0x11D = 0;
    fn_80128398(fn_801283E8(), self);
    if (self->unk_0x234 > 0 && !self->unk_vt34() && fn_802D800C(fn_802D6A9C(), self->unk_0x234)) {
        fn_80126A4C(self, 1);
    }
}
#pragma cplusplus reset
