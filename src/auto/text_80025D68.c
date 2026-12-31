/* Functions from 0x80025D68 to 0x80025F54, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkParams_80025D68 {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkParams_80025D68;

typedef struct UnkChannel_80025D68 {
    /* 0x00 */ f32 step;
    /* 0x04 */ f32 target;
    /* 0x08 */ u32 frames;
} UnkChannel_80025D68;

typedef struct UnkStruct_80025D68 {
    /* 0x00 */ UnkParams_80025D68 current;
    /* 0x14 */ UnkChannel_80025D68 channels[5];
    /* 0x50 */ UnkParams_80025D68 unk_0x50;
} UnkStruct_80025D68;

extern const f32 lbl_8053B000;
extern const f32 lbl_8053B004;
extern const f32 lbl_8053B008;

extern void fn_800367C4(void* arg0, s32 index, UnkParams_80025D68* params);

static inline f32 updateChannel(UnkChannel_80025D68* channel, f32 value) {
    if (channel->frames > 1) {
        channel->frames--;
        value += channel->step;
    } else if (channel->frames == 1) {
        channel->frames = 0;
        value = channel->target;
    }
    return value;
}
