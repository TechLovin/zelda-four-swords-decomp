// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801EF510 UnkActor_801EF510;

typedef struct UnkIdList_801EF510 {
    /* 0x00 */ u32 ids[17];
} UnkIdList_801EF510;

/* excludeIds is a list ending with 'NULL' */
u8 fn_801F2DB4(UnkActor_801EF510* self, u32 id, u32 excludeId, u32* excludeIds);

/* SWBM FIRE BLZE HBMB FLME THCL GRAS SSTN STON ROCK RCK2 BORD TUBO KEY0 YASI SMRI NULL */
extern const UnkIdList_801EF510 lbl_80469FC8;

void fn_801EF510(UnkActor_801EF510* self) {
    UnkIdList_801EF510 excludeIds = lbl_80469FC8;

    fn_801F2DB4(self, 'NULL', 'NULL', excludeIds.ids);
}
