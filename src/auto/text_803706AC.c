// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803706AC {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x198 - 0x8];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x368 - 0x244];
    /* 0x368 */ s32 unk_0x368;
    /* 0x36C */ u8 unk_0x36C[0x394 - 0x36C];
    /* 0x394 */ s32 unk_0x394;
} UnkStruct_803706AC;

extern void* lbl_8053AF80;

void fn_803703C8(UnkStruct_803706AC* self);
u8 fn_8023077C(void);
void fn_8022FE80(s32 index, s32 arg1, s32 arg2, u8 arg3, u8 arg4);
u8 fn_80388EEC(s32 playerIdx);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);

void fn_803706AC(UnkStruct_803706AC* self) {
    fn_803703C8(self);
    fn_8023077C();
    fn_8022FE80(0, self->unk_0x4, self->unk_0x198, 1, 0);
    if (fn_80388EEC(0)) {
        if (self->unk_0x394 >= 4) {
            if (self->unk_0x394 == 4) {
                self->mState = 9;
                self->unk_0x368 = 0x106;
            } else {
                self->mState = 10;
                self->unk_0x368 = 0x104;
            }
            fn_80458FF0(lbl_8053AF80, 0x0100000B, 0, 0);
        } else {
            self->mState = 6;
            self->unk_0x240 = 30;
        }
    }
}
