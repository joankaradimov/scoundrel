#include "rs3d_decls.h"

/* frame_time: not in the original. Most of the game moves by the time that has passed since the last frame,
   but some parts take a fixed step in each frame. The game was made to draw 30 frames a second; with more of
   them, most of those parts went too fast. They now ask here how much of such a step the time since the last
   frame is worth: a frame of 1/30 second gets the original's step. */

/* the frames a second that the fixed steps were made for */
#ifndef FRAME_TIME_RATE
#define FRAME_TIME_RATE 30.0f
#endif

static double frame_time_clock;               /* the sum of all frames' times, in seconds */
static float frame_time_step = 1.0f / 30.0f;  /* the time of the frame that is being made */

/* Starts a frame that moves everything on by dt seconds. Each loop that draws frames calls it once for each:
   those of the missions, the cut scenes and the menus. */
void __cdecl frame_time_Begin(float dt)
{
    frame_time_step = dt;
    frame_time_clock += dt;
}

/* Returns the seconds of the frame that is being made, for functions that are not told. */
float __cdecl frame_time_GetStep(void)
{
    return frame_time_step;
}

/* Returns how many of the original's frames dt seconds are: 1 for 1/30 second. A step that is added in each
   frame is multiplied by it. */
float __cdecl frame_time_Frames(float dt)
{
    return dt * FRAME_TIME_RATE;
}

/* Returns what is left of a value after dt seconds when each of the original's frames multiplies it by part. A
   negative part counts as 0. */
float __cdecl frame_time_Keep(float part, float dt)
{
    if (part < 0.0f) {
        part = 0.0f;
    }
    return (float)pow(part, frame_time_Frames(dt));
}

/* Returns the part of the way to a goal that dt seconds take when each of the original's frames takes the part
   share, 0 to 1, of what is left of it. */
float __cdecl frame_time_Share(float share, float dt)
{
    return 1.0f - frame_time_Keep(1.0f - share, dt);
}

/* Returns by how much a whole number grows in the present frame, dt seconds long, when it grows by rate a second.
   The original adds (int)(rate * dt), which loses a fraction in each frame: the more frames, the more. */
int __cdecl frame_time_Whole(float rate, float dt)
{
    return (int)(floor(frame_time_clock * rate + 0.5) - floor((frame_time_clock - dt) * rate + 0.5));
}

/* Returns how many of the original's frames begin in the present frame, dt seconds long: 1 at 30 frames a second,
   mostly 0 at a much higher rate. For what can only happen a whole number of times. */
int __cdecl frame_time_Count(float dt)
{
    return frame_time_Whole(FRAME_TIME_RATE, dt);
}

/* Returns what dt lacks to 1/30 second, 0 if it lacks nothing. The original's own craft do not count the frame in
   which they fire, so each shot takes one frame longer than the delay that is written for it; with this added,
   that is 1/30 second again. */
float __cdecl frame_time_Rest(float dt)
{
    if (dt >= 1.0f / FRAME_TIME_RATE) {
        return 0.0f;
    }
    return 1.0f / FRAME_TIME_RATE - dt;
}

/* Returns the seconds that a countdown loses in the present frame, dt seconds long, when it only moves on where a
   frame of the original would begin: 0 or 1/30 second. A frame of 1/30 second or more loses dt, as in the
   original. */
float __cdecl frame_time_Tick(float dt)
{
    if (dt >= 1.0f / FRAME_TIME_RATE) {
        return dt;
    }
    return (float)frame_time_Count(dt) / FRAME_TIME_RATE;
}
