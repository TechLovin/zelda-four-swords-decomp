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

void fn_80025D68(UnkStruct_80025D68* self) {
    self->current.unk_0x00 = lbl_8053B000;
    self->current.unk_0x04 = lbl_8053B004;
    self->current.unk_0x08 = lbl_8053B000;
    self->current.unk_0x0C = lbl_8053B008;
    self->current.unk_0x10 = lbl_8053B004;
    self->channels[0].step = lbl_8053B004;
    self->channels[0].target = lbl_8053B004;
    self->channels[0].frames = 0;
    self->channels[1].step = lbl_8053B004;
    self->channels[1].target = lbl_8053B004;
    self->channels[1].frames = 0;
    self->channels[2].step = lbl_8053B004;
    self->channels[2].target = lbl_8053B004;
    self->channels[2].frames = 0;
    self->channels[3].step = lbl_8053B004;
    self->channels[3].target = lbl_8053B004;
    self->channels[3].frames = 0;
    self->channels[4].step = lbl_8053B004;
    self->channels[4].target = lbl_8053B004;
    self->channels[4].frames = 0;
    self->unk_0x50.unk_0x00 = lbl_8053B000;
    self->unk_0x50.unk_0x04 = lbl_8053B004;
    self->unk_0x50.unk_0x08 = lbl_8053B000;
    self->unk_0x50.unk_0x0C = lbl_8053B008;
    self->unk_0x50.unk_0x10 = lbl_8053B004;
}

void fn_80025DE0(UnkStruct_80025D68* self, void* arg1) {
    self->unk_0x50.unk_0x00 = self->current.unk_0x00;
    self->unk_0x50.unk_0x04 = self->current.unk_0x04;
    self->unk_0x50.unk_0x08 = self->current.unk_0x08;
    self->unk_0x50.unk_0x0C = self->current.unk_0x0C;
    self->unk_0x50.unk_0x10 = self->current.unk_0x10;
    fn_800367C4(arg1, 0, &self->unk_0x50);
}

void fn_80025E38(UnkStruct_80025D68* self) {
    self->current.unk_0x00 = updateChannel(&self->channels[0], self->current.unk_0x00);
    self->current.unk_0x08 = updateChannel(&self->channels[1], self->current.unk_0x08);
    self->current.unk_0x04 = updateChannel(&self->channels[2], self->current.unk_0x04);
    self->current.unk_0x10 = updateChannel(&self->channels[4], self->current.unk_0x10);
    self->current.unk_0x0C = updateChannel(&self->channels[3], self->current.unk_0x0C);
}

