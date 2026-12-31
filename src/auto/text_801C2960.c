// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_801C3B7C
    /* 0x24C */ u8 unk_0x24C[0x4EC - 0x24C];
    /* 0x4EC */ u8 unk_0x4EC[0x524 - 0x4EC];
    /* 0x524 */ u32 unk_0x524; // flags
    /* 0x528 */ u8 unk_0x528[0x564 - 0x528];
    /* 0x564 */ s32 unk_0x564;
} UnkActor;

void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
void fn_80214AF8(void* arg0);
void fn_8021CDE4(UnkActor* self, s32 arg1);
u8 fn_8021D020(UnkActor* self);

void fn_801C2960(UnkActor* self) {
    self->unk_0x230 &= ~0x2000000;
    switch (self->unk_0x248) {
        case 0x10:
            if (!(self->unk_0x230 & 0x800000)) {
                fn_80214AF8(self->unk_0x4EC);
            }
            break;
        case 0x21:
            if (fn_8021D020(self)) {
                switch (self->unk_0x564) {
                    case 0:
                        if (!(self->unk_0x230 & 0x10000)) {
                            fn_801C3B7C(self, 0x29);
                        } else if (self->unk_0x524 & 0x80) {
                            fn_8021CDE4(self, 1);
                        } else {
                            fn_8021CDE4(self, 2);
                        }
                        break;
                    case 1:
                        fn_8021CDE4(self, 2);
                        break;
                    case 2:
                        fn_8021CDE4(self, 3);
                        break;
                    case 3:
                        fn_801C3B7C(self, 0x29);
                        break;
                }
            } else {
                fn_801C3B7C(self, 0x1B);
            }
            break;
    }
}
