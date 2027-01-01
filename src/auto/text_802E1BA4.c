// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

class UnkActor_802E1BA4 {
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

    /* 0x004 */ u8 unk_0x004[0x230 - 0x4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mFlag; /* scene flag this actor sets or clears */
    /* 0x23C */ u8 mIsSet;
};

extern "C" {
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802E1BA4(UnkActor_802E1BA4* self) {
    switch (self->mState) {
    case 2:
        break;
    case 0:
        switch (self->mType) {
        case 0:
            if (self->unk_vt34()) {
                fn_802D8050(fn_802D6A9C(), self->mFlag, FALSE, 0xFF);
                self->mState = 1;
            }
            break;
        case 1:
            if (self->unk_vt34()) {
                fn_802D8050(fn_802D6A9C(), self->mFlag, FALSE, 0xFF);
            } else {
                fn_802D8050(fn_802D6A9C(), self->mFlag, self->mIsSet, 0xFF);
            }
            break;
        case 2:
            if (self->unk_vt34()) {
                if (self->mIsSet) {
                    fn_802D8050(fn_802D6A9C(), self->mFlag, FALSE, 0xFF);
                    self->mIsSet = FALSE;
                } else {
                    fn_802D8050(fn_802D6A9C(), self->mFlag, TRUE, 0xFF);
                    self->mIsSet = TRUE;
                }
                self->mState = 1;
            }
            break;
        case 3:
            if (self->unk_vt34()) {
                fn_802D8050(fn_802D6A9C(), self->mFlag, FALSE, 0xFF);
            } else {
                fn_802D8050(fn_802D6A9C(), self->mFlag, TRUE, 0xFF);
            }
            break;
        case 4:
            if (self->unk_vt34()) {
                fn_802D8050(fn_802D6A9C(), self->mFlag, FALSE, 0xFF);
            }
            break;
        }
        break;
    case 1:
        switch (self->mType) {
        case 0:
        case 2:
            if (!self->unk_vt34()) {
                self->mState = 0;
            }
            break;
        case 4:
            break;
        }
        break;
    }
}
#pragma cplusplus reset
