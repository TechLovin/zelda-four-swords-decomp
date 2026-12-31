// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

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

typedef struct UnkActor_801C9AF8 {
    /* 0x000 */ u8 unk_0x000[0x198];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x248 - 0x19C];
    /* 0x248 */ s32 unk_0x248;
} UnkActor_801C9AF8;

extern const u32 lbl_8053EF18[2]; /* 'FLME', 'NULL' */
extern const f32 lbl_8053EF20;    /* 0.0f */

UnkScene* fn_802D6A9C(void);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */
u8 fn_802265DC(const Vec3f* pos, s32 layer, u8 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, const Vec3f* pos, s32 id, const u32* ignoredTypes);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

/* on the ground in one of the two states that check the tile */
static inline u8 isCheckingTile(UnkActor_801C9AF8* self, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->z <= lbl_8053EF20) {
        switch (self->unk_0x248) {
            case 0x11:
            case 0x17:
                result = TRUE;
                break;
        }
    }
    return result;
}



BOOL fn_801C9AF8(UnkActor_801C9AF8* self, s32 layer, const Vec3f* src) {
    Vec3f pos;
    BOOL result;
    s32 id;
    UnkStruct_804CB8B0* manager;

    Vec3f_copy(&pos, src);
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
        pos.y -= pos.z;
        pos.z = lbl_8053EF20;
    }

    if (isCheckingTile(self, &pos)) {
        switch (fn_8022461C(&pos, layer)) {
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2A:
            case 0x2B:
                return FALSE;
            case 3:
                if (fn_80226850(&pos, layer) == 0x7A) {
                    return FALSE;
                }
                break;
            case 1:
                switch (fn_80226850(&pos, layer)) {
                    case 0x9B:
                    case 0x9C:
                    case 0x322:
                    case 0x323:
                        return FALSE;
                }
                break;
        }
    }

    result = TRUE;
    if (!fn_802265DC(&pos, layer, 0)) {
        id = self->mId;
        manager = fn_8020D58C();
        if (!fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, &pos, id, lbl_8053EF18)) {
            result = FALSE;
        }
    }
    return result;
}
