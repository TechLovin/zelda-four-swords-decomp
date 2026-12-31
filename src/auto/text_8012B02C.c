// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Same object as fn_8012B0D8's.
typedef struct UnkStruct_8012B0D8 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x198 - 0x8];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ f32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ f32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x3F4 - 0x258];
    /* 0x3F4 */ f32 unk_0x3F4;
} UnkStruct_8012B0D8;

extern const f32 lbl_8053CB84; /* 154.0f */
extern const f32 lbl_8053CB88; /* 186.0f */
extern const f32 lbl_8053CBC0; /* 270.0f */

u8 fn_8012A5EC(UnkStruct_8012B0D8* self);
void fn_8022FE80(s32 index, s32 arg1, s32 arg2, u8 arg3, u8 arg4);
u8 fn_803865B8(s32 player);
u8 fn_80388EEC(s32 playerIdx);
void* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_801183BC(void* self);

void fn_8012B02C(UnkStruct_8012B0D8* self) {
    fn_8012A5EC(self);
    fn_8022FE80(0, self->unk_0x4, self->unk_0x198, 1, 0);
    if (fn_803865B8(0)) {
        fn_80388EEC(0);
        fn_801183BC(fn_8011921C());
        self->unk_0x250 = 0x604;
        self->unk_0x230++;
        self->unk_0x244 = (self->unk_0x23C - (lbl_8053CB84 + self->unk_0x3F4)) / lbl_8053CBC0;
        self->unk_0x24C = (self->unk_0x248 - lbl_8053CB88) / lbl_8053CBC0;
    }
}
