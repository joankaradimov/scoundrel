/* seq.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

uint nextPublicId;
SEQ_NOTE *freeNotes;
SEQ_INSTANCE seqInstance[8];
bool curFadeOut;
uint curSet;
SEQ_NOTE notePool[256];
SEQ_INSTANCE *curSeq;
