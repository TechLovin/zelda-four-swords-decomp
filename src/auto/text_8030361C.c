/* Functions from 0x8030361C to 0x80303750, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkRequest {
    /* 0x000 */ u8 unk_0x000[0x104];
    /* 0x104 */ s32 unk_0x104;
    /* 0x108 */ s32 mIndex;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ u32 mAddress;
    /* 0x118 */ u8 unk_0x118;
    /* 0x119 */ u8 unk_0x119;
    /* 0x11A */ u8 unk_0x11A[2];
} UnkRequest; /* size 0x11C */

/* Per-channel request rings: [head, tail) is pending. */
extern UnkRequest lbl_804FBC18[4][32];
extern volatile s32 lbl_80504A18[4];
extern s32 lbl_80504A28[4];
extern u8 lbl_8053AD20[4];

void fn_8030361C(void) {
    s32 i;
    s32 head;
    UnkRequest* request;

    for (i = 0; i < 4; i++) {
        request = &lbl_804FBC18[i][lbl_80504A18[i]];
        while (request != &lbl_804FBC18[i][lbl_80504A28[i]]) {
            if (request->unk_0x118 == 1 && request->unk_0x104 == 0 &&
                (request->mAddress == 0x0600C000 || request->mAddress == 0x0600E000 ||
                 request->mAddress == 0x06000000 || request->mAddress == 0x05000001 ||
                 request->mAddress == 0x06017000)) {
                request->unk_0x118 = 0;
                request->unk_0x119 = 0;
                request->unk_0x104 = 0;
                request->unk_0x000[0] = 0;
                if (request->mIndex == lbl_80504A18[i]) {
                    do {
                        lbl_80504A18[i]++;
                        if (lbl_80504A18[i] >= 32) {
                            lbl_80504A18[i] = 0;
                        }
                        head = lbl_80504A18[i];
                    } while (head != lbl_80504A28[i] && lbl_804FBC18[i][head].unk_0x118 == 0);
                }
            }
            if (request->mIndex < 31) {
                request++;
            } else {
                request = lbl_804FBC18[i];
            }
        }
        lbl_8053AD20[i] = 0;
    }
}
