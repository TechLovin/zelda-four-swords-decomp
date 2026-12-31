// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame {
    /* 0x0 */ s16 value;
    /* 0x2 */ s16 duration;
} AnimFrame;

// J3DFrameCtrl
typedef struct FrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 attribute;
    /* 0x05 */ u8 state;
    /* 0x06 */ s16 start;
    /* 0x08 */ s16 end;
    /* 0x0A */ s16 loop;
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 frame;
} FrameCtrl;

typedef struct AnimPlayer {
    /* 0x00 */ AnimFrame** anims;
    /* 0x04 */ s32 animCount;
    /* 0x08 */ s32 animIndex;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 value;
    /* 0x14 */ s32 minValue;
    /* 0x18 */ s32 maxValue;
    /* 0x1C */ s32 frameIndex;
    /* 0x20 */ u8 skipUpdate;
    /* 0x24 */ FrameCtrl frameCtrl;
} AnimPlayer;

void fn_800C3BD8(FrameCtrl* ctrl);

static inline s32 clampValue(s32 value, s32 min, s32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}
