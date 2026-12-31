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

typedef struct UnkObjectList {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkObject* unk_0x8[0x400];
    /* 0x1008 */ s32 unk_0x1008;
} UnkObjectList;

extern u8 fn_801CC960(UnkObject* object);

static inline s32 UnkObjectList_getCount(UnkObjectList* list) {
    return list->unk_0x1008;
}

static inline UnkObject* UnkObjectList_get(UnkObjectList* list, s32 index) {
    return list->unk_0x8[index];
}

static inline s32 UnkObjectList_findOther(UnkObjectList* list, s32 arg1, s32 arg2) {
    s32 count = UnkObjectList_getCount(list);
    s32 result = -1;
    s32 i;

    for (i = 0; i < count; i++) {
        UnkObject* object = UnkObjectList_get(list, i);

        if (object != NULL && object->unk_0x11C != 0 && arg1 == object->unk_0x4 && arg2 != object->unk_0x198 &&
            fn_801CC960(object)) {
            result = UnkObjectList_get(list, i)->unk_0x198;
            break;
        }
    }
    return result;
}

#pragma exceptions on
#pragma optimize_for_size on
s32 fn_801F7464(UnkObjectList* list, s32 arg1, s32 arg2) {
    s32 count = UnkObjectList_getCount(list);
    s32 result = -1;
    s32 i;

    for (i = 0; i < count; i++) {
        UnkObject* object = UnkObjectList_get(list, i);

        if (object != NULL && object->unk_0x11C != 0 && arg1 == object->unk_0x4 && arg2 != object->unk_0x198 &&
            fn_801CC960(object)) {
            result = UnkObjectList_get(list, i)->unk_0x198;
            break;
        }
    }
    return result;
}
