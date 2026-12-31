/* Functions from 0x801CC8E4 to 0x801CC9F8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkObject {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 unk_0x090; /* spawn parameters, the low byte is the rupee type */
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x1A0 - 0x96];
    /* 0x1A0 */ u32 unk_0x1A0; /* four-character id */
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230;
} UnkObject;

static inline s32 getRupeeType(const UnkObject* object) {
    s32 type = -1;

    if (object->unk_0x094 == 0 || object->unk_0x094 == 3) {
        type = object->unk_0x090 & 0xFF;
    }
    return type;
}

u8 fn_801CC8E4(UnkObject* object) {
    u8 result = FALSE;

    if (object->unk_0x1A0 == 'BMTY' && object->unk_0x230 != 3) {
        result = TRUE;
    }
    return result;
}

u8 fn_801CC910(UnkObject* object) {
    u8 result = FALSE;

    if (object->unk_0x1A0 == 'RUPY') {
        s32 type = getRupeeType(object);

        if (type >= 8 && type <= 11) {
            result = TRUE;
        }
    }
    return result;
}

u8 fn_801CC960(UnkObject* object) {
    u8 result = FALSE;

    if (object->unk_0x1A0 == 'RUPY') {
        s32 type = getRupeeType(object);

        if (type >= 4 && type <= 7) {
            result = TRUE;
        }
    }
    return result;
}

u8 fn_801CC9B0(UnkObject* object) {
    u8 result = FALSE;

    if (object->unk_0x1A0 == 'RUPY') {
        s32 type = getRupeeType(object);

        if (type >= 0) {
            result = TRUE;
        }
    }
    return result;
}

