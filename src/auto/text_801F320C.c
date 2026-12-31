// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
extern "C" s32 fn_8023DE58(s32 player);

class UnkStruct_801F320C {
public:
    s32 getUnk4() const { return unk_0x04; }

    /* same check as fn_801F329C */
    bool isShared(s32 player) const {
        bool result = false;
        if (fn_8023DE58(player) < 8 && unk_0x04 == 8) {
            result = true;
        }
        return result;
    }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
};

extern "C" BOOL fn_801F320C(const UnkStruct_801F320C* self, s32 player) {
    BOOL result = FALSE;
    s32 current = self->getUnk4();
    s32 id = fn_8023DE58(player);
    if (id == current || self->isShared(player)) {
        result = TRUE;
    }
    return result;
}
#pragma cplusplus reset
