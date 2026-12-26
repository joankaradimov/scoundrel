/* salMix0.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float mixPitchScale = 0.00024414062f;
float mixRoundBias = 12582912.0f;
float mixDpopDecay = 0.98f;
float mixDpopSum0;
float mixDpopSum1;
uint mixVoiceCount;
uint mixRate;
uint mixFormat;
float blockMs;
float *auxBusBuffer;
float *mainBusBuffer;
float busTail0;
float busTail1;
uchar mixNumStudios;
