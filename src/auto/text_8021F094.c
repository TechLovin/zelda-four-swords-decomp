// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkIdList_8021F094 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 count;
    /* 0x8 */ s32 ids[1];
} UnkIdList_8021F094;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_8021D794(void* actor);

static inline s32 UnkIdList_getCount(const UnkIdList_8021F094* list) {
    return list->count;
}

static inline s32 UnkIdList_getId(const UnkIdList_8021F094* list, s32 i) {
    return list->ids[i];
}

/* TRUE if every actor of the list that still exists passes fn_8021D794. */
BOOL fn_8021F094(UnkIdList_8021F094* list) {
    s32 count = list->count;

    if (count <= 0) {
        return FALSE;
    } else {
        BOOL result = TRUE;
        s32 i;

        for (i = 0; i < count; i++) {
            void* actor = fn_801F666C(fn_801F856C(), list->ids[i]);

            if (actor != NULL && !fn_8021D794(actor)) {
                result = FALSE;
                break;
            }
        }
        return result;
    }
}
