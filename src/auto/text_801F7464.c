// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkObject {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x114];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x7B];
    /* 0x198 */ s32 unk_0x198;
} UnkObject;

extern u8 fn_801CC960(UnkObject* object);

#pragma cplusplus on
class UnkObjectManager {
public:
    s32 getCount() const { return mCount; }
    UnkObject* get(s32 index) const { return mObjects[index]; }

    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkObject* mObjects[0x400];
    /* 0x1008 */ s32 mCount;
};

static inline s32 findOther(UnkObjectManager* self, s32 count, s32 arg1, s32 arg2) {
    s32 result = -1;

    for (s32 i = 0; i < count; i++) {
        UnkObject* object = self->get(i);

        if (object != 0 && object->unk_0x11C != 0 && arg1 == object->unk_0x4 && arg2 != object->unk_0x198 &&
            fn_801CC960(object)) {
            result = self->get(i)->unk_0x198;
            break;
        }
    }
    return result;
}
#pragma cplusplus reset

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" s32 fn_801F7464(UnkObjectManager* self, s32 arg1, s32 arg2) {
    s32 result = -1;

    for (s32 i = 0, count = self->getCount(); i < count; i++) {
        UnkObject* object = self->get(i);

        if (object != 0 && object->unk_0x11C != 0 && arg1 == object->unk_0x4 && arg2 != object->unk_0x198 &&
            fn_801CC960(object)) {
            result = self->get(i)->unk_0x198;
            break;
        }
    }
    return result;
}
#pragma cplusplus reset
