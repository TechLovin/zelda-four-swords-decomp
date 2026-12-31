// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80123D88 {
    /* 0x000 */ u8 unk_0x000[0x333];
    /* 0x333 */ u8 unk_0x333;
    /* 0x334 */ u8 unk_0x334[0x344 - 0x334];
    /* 0x344 */ s32 unk_0x344;
} UnkActor_80123D88;

s32 fn_8022EA0C(s32 index);
u8 fn_80230188(s32 player);
u8 fn_8023F264(s32 player);

// Same as fn_8012285C, inlined here.
static inline s32 getPlayerIndex(UnkActor_80123D88* self) {
    s32 index = self->unk_0x344;

    if (index < 0 || index >= 4) {
        return -1;
    }
    return fn_8022EA0C(index);
}

#pragma cplusplus on
class UnkActorCpp_80123D88 {
public:
    s32 getPlayerIndex() const {
        if (unk_0x344 < 0 || unk_0x344 >= 4) {
            return -1;
        }
        return fn_8022EA0C(unk_0x344);
    }
    bool isUnk333() const { return unk_0x333; }

    /* 0x000 */ u8 unk_0x000[0x333];
    /* 0x333 */ bool unk_0x333;
    /* 0x334 */ u8 unk_0x334[0x344 - 0x334];
    /* 0x344 */ s32 unk_0x344;
};
#pragma cplusplus reset

s32 fn_80123D88(UnkActor_80123D88* self) {
    if (self->unk_0x333 != 0) {
        return FALSE;
    }
    if (getPlayerIndex(self) >= 0 && getPlayerIndex(self) < 4) {
        if (fn_80230188(getPlayerIndex(self))) {
            return FALSE;
        }
        if (!fn_8023F264(getPlayerIndex(self))) {
            return FALSE;
        }
    }
    return TRUE;
}
