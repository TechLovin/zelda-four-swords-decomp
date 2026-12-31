// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkHandle_801EB648 {
    /* 0x0 */ void* mPtr;
} UnkHandle_801EB648;

typedef struct UnkStruct_801EB648 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ UnkHandle_801EB648 unk_0x34[7];
    /* 0x50 */ u8 unk_0x50[0x4];
    /* 0x54 */ f32 unk_0x54;
} UnkStruct_801EB648;

static inline BOOL UnkHandle_isValid(const UnkHandle_801EB648* handle) {
    return handle->mPtr != NULL;
}

static inline BOOL UnkStruct_hasValidHandle(const UnkStruct_801EB648* self) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (UnkHandle_isValid(&self->unk_0x34[i])) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL fn_801EB648(UnkStruct_801EB648* self) {
    BOOL result = FALSE;
    UnkHandle_801EB648* handle;
    s32 i;

    if ((u8)self->unk_0x54) {
        handle = self->unk_0x34;
        for (i = 0; i < 7; i++, handle++) {
            if (UnkHandle_isValid(handle)) {
                result = TRUE;
                break;
            }
        }
    }
    return result;
}
