// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; /* size 0x784 */

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; /* size 0xF0C */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x270 - 0x19C];
    /* 0x270 */ s32 unk_0x270; /* timer */
    /* 0x274 */ u8 unk_0x274[0x2B4 - 0x274];
    /* 0x2B4 */ f32 unk_0x2B4;
} UnkActor;

extern const f32 lbl_80541E9C;
extern const f32 lbl_80541EFC;
extern const f32 lbl_80541F0C;

u8 fn_801F6758(f32 margin, const Vec3f* pos, s32 layer); /* outside the layer's box */
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, const Vec3f* pos, s32 id, const u32* ignoredTypes);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */

static inline u8 checkList(s32 layer, const Vec3f* pos, s32 id) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL);
}

u8 fn_80331664(UnkActor* self, s32 layer, const Vec3f* pos) {
    s32 tile;
    int type;
    BOOL blocked;

    if (checkList(layer, pos, self->unk_0x198) == TRUE) {
        return TRUE;
    }
    if (fn_801F6758(lbl_80541F0C, pos, layer)) {
        return TRUE;
    }
    tile = fn_80226850(pos, layer);
    if (tile == 0x19C || tile == 0x19D) {
        return TRUE;
    }
    type = fn_8022461C(pos, layer);
    if (type == 0x20 && self->mPos.z > lbl_80541EFC) {
        return FALSE;
    }
    if ((type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13 || type == 0x14 || type == 0x15 ||
         type == 0x16 || type == 0x17) &&
        self->mPos.z > lbl_80541EFC) {
        self->unk_0x270 = 300;
        return FALSE;
    }
    if (type == 0) {
        self->unk_0x2B4 = lbl_80541E9C;
        return FALSE;
    }

    blocked = FALSE;
    if (type == 3 && tile != 0xC) {
        blocked = FALSE;
    } else if (type != 0x27 && type != 2 && type != 0x39 &&
               (type != 0x28 || (s32)pos->y % 16 <= 4) &&
               (type != 0x29 || (s32)pos->y % 16 >= 12) &&
               (type != 0x2C || (s32)pos->y % 16 <= 4) &&
               (type != 0x2D || (s32)pos->y % 16 >= 12) &&
               (type != 0x2A || (s32)pos->x % 16 <= 4) &&
               (type != 0x2B || (s32)pos->x % 16 >= 12) &&
               (type != 0x2E || (s32)pos->x % 16 <= 4) &&
               (type != 0x2F || (s32)pos->x % 16 >= 12)) {
        blocked = TRUE;
    }

    if (self->unk_0x270 > 0) {
        if ((u8)blocked == TRUE) {
            self->unk_0x270--;
        }
        return FALSE;
    }
    return blocked;
}
