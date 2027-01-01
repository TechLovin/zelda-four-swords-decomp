// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct AnimPlayer AnimPlayer;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

class UnkActor_8012639C {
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
    /* 0x30 */ virtual void unk_vt30(s32 arg0, s32 arg1);
    /* 0x34 */ virtual u8 unk_vt34();
    /* 0x38 */ virtual void unk_vt38();
    /* 0x3C */ virtual s32 unk_vt3C();

    inline void setState(s32 state);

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
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0x11D - 0x9C];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x230 - 0x11E];
    /* 0x230 */ u8 unk_0x230;
    /* 0x234 */ s32 mState;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 mFlag;
    /* 0x244 */ u8 anim[0x27C - 0x244];  /* AnimPlayer */
    /* 0x27C */ u8 anim2[0x2B4 - 0x27C]; /* AnimPlayer */
};

extern "C" {
extern const AnimFrame* lbl_8049E330[4];
extern const AnimFrame* lbl_8049E340[4];
extern const f32 lbl_8053CA70; /* 0.0f */
extern const f32 lbl_8053CA90;
extern const f32 lbl_8053CA94;

void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801F5938(UnkActor_8012639C* self);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
}

inline void UnkActor_8012639C::setState(s32 state) {
    mState = state;
    switch (mState) {
        case 0:
            unk_0x230 = 0;
            break;
        case 1:
            unk_vt30(0xFF, 1);
            unk_0x230 = 1;
            unk_0x11D = 1;
            unk_0x23C = -1;
            break;
        case 2: {
            s32 flag = mFlag;
            if (flag > 0) {
                fn_802D8050(fn_802D6A9C(), flag, 1, 0xFF);
            }
            break;
        }
    }
}

#pragma cplusplus reset
