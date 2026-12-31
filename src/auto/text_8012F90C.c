// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkList_8012F0D0 {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ s32 mEntries[64];
} UnkList_8012F0D0; /* size = 0x104 */

#pragma cplusplus on
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);

    /* 0x004 */ u8 unk_0x04[0x230 - 0x04];
    /* 0x230 */ s32 mState;
};

extern "C" {
void fn_801F5930(void);
UnkList_8012F0D0* fn_8012F554(void);     /* the list's singleton getter */
u8 fn_8012F3E4(UnkList_8012F0D0* self);  /* TRUE if every listed actor passes fn_8012F008 */
}
#pragma cplusplus reset

#pragma exceptions on
#pragma cplusplus on
extern "C" void fn_8012F90C(UnkActor* self) {
    fn_801F5930();

    switch (self->mState) {
    case 0:
        if (fn_8012F3E4(fn_8012F554())) {
            self->unkVirtual_0x30(0xFF, 1);
            self->mState = 1;
        }
        break;
    case 1:
        break;
    }
}
#pragma cplusplus reset
