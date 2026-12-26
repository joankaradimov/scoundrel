/* synthdata.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

MAC_SUBTAB *macroResult;
MAC_SUBTAB macroKey;
int macroBase;
uint nextVid;
LAYER_TAB *layerResult;
DATA_TAB curveKey;
LAYER_TAB layerKey;
SAMPLE_TAB sampleKey;
int macroGroup;
DATA_TAB *curveResult;
FX_TAB fxKey;
byte allocBlocked;
DATA_TAB *keymapResult;
DATA_TAB keymapKey;
SAMPLE_HEADER *sampleHeader;
SAMPLE_TAB *sampleResult;
int fxNum;
byte sfxVoiceNum;
uint outputBlockFrames;
FX_TAB fxTable[256];
int sampleNum;
int layerNum;
LAYER_TAB layerTable[256];
SAMPLE_TAB sampleTable[256];
DATA_TAB curveTable[256];
MAC_SUBTAB macroTable[1024];
