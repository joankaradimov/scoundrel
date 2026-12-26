/* synth.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

SAMPLE_INFO startSample;
int deltaTime;
VID_LIST vidTable[64];
MSTEP cstep;
byte monoMode;
byte flagTable[16];
SYNTH_VOICE synthVoice[64];
SYNTHMasterFader synthMasterFader[32];
uint synthInitTime;
