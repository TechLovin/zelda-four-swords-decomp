// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;
typedef struct Actor Actor;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

typedef struct ActorVtbl {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ s32 (*unk_0x3C)(Actor* self);
} ActorVtbl;

struct Actor {
    /* 0x000 */ ActorVtbl* vtbl;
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

extern const AnimFrame* lbl_80539EE0[2];
extern const f32 lbl_8053C470;
extern const f32 lbl_8053C47C;
extern const f32 lbl_8053C488;

void fn_801F5938(Actor* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_8010B40C(Actor* self, s32 state);
