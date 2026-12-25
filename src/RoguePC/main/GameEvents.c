#include "rs3d_decls.h"

/* gameevents.c: the callbacks that a level's script leaves to be called later, once: when a game flag and a
   game counter have the values it waits for, or when a time has passed. The scripts register them through
   mission_AddCondition and mission_AddTimer, in a table of 48. GameLoop_Run has them tested each frame, but
   not while the game stands still. */

#ifndef GAMEEVENTS_C_FILE
#define GAMEEVENTS_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\GameEvents.c"
#endif
#ifndef MAX_GAME_FLAGS
#define MAX_GAME_FLAGS 128 /* the highest flag number; flag 0 stands for none */
#endif
#ifndef MAX_GAME_COUNTERS
#define MAX_GAME_COUNTERS 128 /* the highest counter number; counter 0 stands for none */
#endif

/* Frees all 48 game-event slots. */
bool __cdecl GameEvents_Init(void)
{
    int i;

    for (i = 0; i < 48; i++)
        game_events[i].InUse = 0;
    return true;
}

/* Fires every pending game event whose condition holds or whose timer has run out, and frees its slot. */
bool __cdecl GameEvents_Update(float dt)
{
    int i;
    game_event *ev;

    for (i = 0, ev = game_events; i < 48; i++, ev++) {
        if (ev->InUse == 1) {
            switch (ev->IsTimer) {
            case 0: /* a condition: flag 0 and counter 0 stand for no test */
                if (ev->Trigger.Cond.Flag != 0 && game_flags[ev->Trigger.Cond.Flag] != ev->Trigger.Cond.State)
                    continue;
                if (ev->Trigger.Cond.Counter != 0 && ev->Trigger.Cond.CounterLT == 0
                    && game_counters[ev->Trigger.Cond.Counter] < ev->Value)
                    continue;
                if (ev->Trigger.Cond.Counter != 0 && ev->Trigger.Cond.CounterLT == 1
                    && game_counters[ev->Trigger.Cond.Counter] >= ev->Value)
                    continue;
                break;
            case 1: /* a timer: runs down by dt, fires once it is no longer above 0 */
                ev->Trigger.Time -= dt;
                if (ev->Trigger.Time > 0.0f)
                    continue;
                break;
            default: /* any other kind stays pending and never fires */
                continue;
            }
            ev->InUse = 0;
            /* note: the switch has this one case, so a FuncType other than 0 frees the slot without calling Func;
               both registrations store 0 */
            switch (ev->FuncType) {
            case 0:
                ev->Func();
                break;
            }
        }
    }
    return true;
}

/* Registers Func to be called once, when game flag Flag equals State and game counter Counter passes
   Value (>= Value, or < Value when CounterLT). A Flag or a Counter of 0 leaves that test out. Returns
   false when all 48 slots are taken. */
bool __cdecl GameEvents_AddCondition(game_event_callback Func, byte Flag, byte State, byte Counter, int Value, byte CounterLT)
{
    int i;

    for (i = 0; i < 48; i++) {
        if (game_events[i].InUse == 0)
            break;
    }
    if (i == 48)
        return false;
    game_events[i].InUse = 1;
    game_events[i].FuncType = 0;
    game_events[i].IsTimer = 0;
    game_events[i].Func = Func;
    if (!(Flag <= MAX_GAME_FLAGS))
        _assert("Flag <= MAX_GAME_FLAGS", GAMEEVENTS_C_FILE, 261);
    game_events[i].Trigger.Cond.Flag = Flag;
    if (!(State == 0 || State == 1))
        _assert("State == 0 || State == 1", GAMEEVENTS_C_FILE, 263);
    game_events[i].Trigger.Cond.State = State;
    if (!(Counter <= MAX_GAME_COUNTERS))
        _assert("Counter <= MAX_GAME_COUNTERS", GAMEEVENTS_C_FILE, 265);
    game_events[i].Trigger.Cond.Counter = Counter;
    game_events[i].Value = Value;
    if (!(CounterLT == 0 || CounterLT == 1))
        _assert("CounterLT == 0 || CounterLT == 1", GAMEEVENTS_C_FILE, 268);
    game_events[i].Trigger.Cond.CounterLT = CounterLT;
    return true;
}

/* Registers Func to be called once Time seconds have passed; returns false when all 48 slots are taken. */
bool __cdecl GameEvents_AddTimer(game_event_callback Func, float Time)
{
    int i;

    for (i = 0; i < 48; i++) {
        if (game_events[i].InUse == 0)
            break;
    }
    if (i == 48)
        return false;
    game_events[i].InUse = 1;
    game_events[i].FuncType = 0;
    game_events[i].IsTimer = 1;
    game_events[i].Func = Func;
    game_events[i].Trigger.Time = Time;
    return true;
}
