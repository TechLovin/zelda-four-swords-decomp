/* Functions from 0x8022B130 to 0x8022B278, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
    /* 0x14 */ u8 unk_0x14[0x58];
    /* 0x6C */ u8 unk_0x6C;
    /* 0x6D */ u8 unk_0x6D;
    /* 0x6E */ u8 unk_0x6E;
    /* 0x6F */ u8 unk_0x6F;
    /* 0x70 */ u8 unk_0x70;
    /* 0x71 */ u8 unk_0x71;
    /* 0x72 */ u8 unk_0x72;
    /* 0x73 */ u8 unk_0x73;
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;

void fn_8022B130(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x70 = 0;
    }
}

void fn_8022B148(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x70 = 1;
    }
}

u8 fn_8022B160(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6F;
}

void fn_8022B17C(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x6F = 0;
    }
}

void fn_8022B194(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x6F = 1;
    }
}

u8 fn_8022B1AC(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6E;
}

void fn_8022B1C8(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x6E = 0;
    }
}

void fn_8022B1E0(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x6E = 1;
    }
}

u8 fn_8022B1F8(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6D;
}

void fn_8022B214(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x6D = 0;
    }
}

void fn_8022B22C(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x6D = 1;
    }
}

u8 fn_8022B244(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6C;
}

void fn_8022B260(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x6C = 0;
    }
}

