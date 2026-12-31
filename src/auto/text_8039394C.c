// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8039394C {
    /* 0x000 */ u8 unk_0x0[0x234];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
} UnkStruct_8039394C;

u8 fn_80230188(s32 player);
void fn_80391D44(UnkStruct_8039394C* self);
void fn_80391F58(UnkStruct_8039394C* self);
void fn_80393228(UnkStruct_8039394C* self);

void fn_8039394C(UnkStruct_8039394C* self) {
    s32 type = self->unk_0x234;

    if (type == 0 || type == 4) {
        fn_80393228(self);
    } else if (type != 1) {
        if (type == 2) {
            fn_80391F58(self);
        } else if (type == 3 || type == 5 || type == 6 || type == 7) {
            if (!fn_80230188(self->unk_0x238)) {
                fn_80391D44(self);
            }
        }
    }
}
