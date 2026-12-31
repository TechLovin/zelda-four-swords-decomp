/* Functions from 0x8003C30C to 0x8003C618, found by decomp-toolkit. */
#include "common.h"

/* Header of the sound table ('BST ') and sound name table ('BSTN') resources. */
typedef struct SoundTableHeader {
    /* 0x0 */ u32 magic;
    /* 0x4 */ u8 unk_0x4[0xC - 0x4];
    /* 0xC */ u32 rootOffset;
} SoundTableHeader;

typedef struct SoundTable {
    /* 0x0 */ const SoundTableHeader* header;
    /* 0x4 */ const void* root;
} SoundTable;
