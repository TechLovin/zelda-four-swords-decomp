/* Functions from 0x8015F8FC to 0x8015F9C0, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

#define UNK_SLOT_COUNT 32

typedef struct UnkSlots_8015F8FC {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 types[UNK_SLOT_COUNT];
    /* 0x084 */ Vec3f positions[UNK_SLOT_COUNT];
    /* 0x204 */ s32 timers[UNK_SLOT_COUNT];
} UnkSlots_8015F8FC;

u8 fn_8015F8FC(UnkSlots_8015F8FC* __restrict self, s32 layer, const Vec3f* __restrict pos, s32 type) {
    BOOL added = FALSE;
    s32 i;

    if (layer < 8) {
        for (i = 0; i < UNK_SLOT_COUNT; i++) {
            if (self->timers[i] == 0) {
                self->types[i] = type;
                self->positions[i].x = pos->x;
                self->positions[i].y = pos->y;
                self->positions[i].z = pos->z;
                added = TRUE;

                switch (type) {
                    case 0:
                        self->timers[i] = 30;
                        break;
                    case 1:
                        self->timers[i] = 30;
                        break;
                    case 4:
                        self->timers[i] = 115;
                        break;
                    default:
                        self->timers[i] = 1;
                        break;
                }
                break;
            }
        }
    }

    return added;
}
