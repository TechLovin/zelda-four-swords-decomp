/* Functions from 0x801296FC to 0x801298E8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801296FC {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 unk_0x090; /* parameter bits */
    /* 0x094 */ u8 unk_0x094[0x234 - 0x094];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 unk_0x240; /* entries used in unk_0x248 */
    /* 0x244 */ s32 unk_0x244; /* entries used in unk_0x270 */
    /* 0x248 */ s32 unk_0x248[10];
    /* 0x270 */ s32 unk_0x270[4];
    /* 0x280 */ s32 unk_0x280;
} UnkStruct_801296FC;

typedef struct UnkTables_80465000 {
    /* 0x00 */ s32 unk_0x00[11]; /* parameter bit of each entry */
    /* 0x2C */ s32 unk_0x2C[11]; /* flag set in unk_0x280 */
    /* 0x58 */ s32 unk_0x58[11]; /* value added to unk_0x248 */
    /* 0x84 */ s32 unk_0x84[4];  /* parameter bit of each unk_0x270 entry */
} UnkTables_80465000;

extern const UnkTables_80465000 lbl_80465000;
