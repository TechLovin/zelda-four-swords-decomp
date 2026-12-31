// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0; // four-character code
};

struct UnkBoxEntry {
    /* 0x00 */ TBox2 mBox;
    /* 0x10 */ s32 mLayer;
    /* 0x14 */ s32 mActorId;
}; // size 0x18

struct UnkBoxList {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ UnkBoxEntry mEntries[1]; // mCount entries
};

extern "C" {
void* fn_801F856C(void); // actor manager
void* fn_801F666C(void* manager, s32 id);
}

// excludeIds is a list ending with 'NULL'
static inline bool isInsideAnyBox(const UnkBoxList* self, s32 count, s32 layer, const Vec3f& pos, s32 excludeActorId,
                                  const u32* excludeIds) {
    bool result = false;
    s32 i;

    for (i = 0; i < count; i++) {
        const UnkBoxEntry& entry = self->mEntries[i];

        if (entry.mLayer == layer) {
            s32 id = entry.mActorId;

            if (id != excludeActorId && entry.mBox.isInside(pos)) {
                result = true;
                if (excludeIds != NULL) {
                    UnkActor* actor = (UnkActor*)fn_801F666C(fn_801F856C(), id);

                    if (actor == NULL) {
                        result = false;
                    } else {
                        const u32* excludeId;

                        for (excludeId = excludeIds; *excludeId != 'NULL'; excludeId++) {
                            if (*excludeId == actor->unk_0x1A0) {
                                result = false;
                                break;
                            }
                        }
                    }
                }
                if (result) {
                    break;
                }
            }
        }
    }
    return result;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8020D6AC(UnkBoxList* self, s32 layer, const Vec3f* pos, s32 excludeActorId, const u32* excludeIds) {
    s32 count = self->mCount;
    bool result = false;
    s32 i;

    for (i = 0; i < count; i++) {
        const UnkBoxEntry& entry = self->mEntries[i];

        if (entry.mLayer == layer) {
            s32 id = entry.mActorId;

            if (id != excludeActorId && entry.mBox.isInside(*pos)) {
                result = true;
                if (excludeIds != NULL) {
                    UnkActor* actor = (UnkActor*)fn_801F666C(fn_801F856C(), id);

                    if (actor == NULL) {
                        result = false;
                    } else {
                        const u32* excludeId;

                        for (excludeId = excludeIds; *excludeId != 'NULL'; excludeId++) {
                            if (*excludeId == actor->unk_0x1A0) {
                                result = false;
                                break;
                            }
                        }
                    }
                }
                if (result) {
                    break;
                }
            }
        }
    }
    return result;
}
#pragma cplusplus reset
