#include "rs3d_decls.h"

/* mission: what a level's script can ask of the game; only the level scripts call it. They read and set the
   game flags and counters, which the level's paths and objects use too, the mission timers and the
   objectives, have a function called when a condition holds or a time has passed, end the mission as failed
   or completed, and start speech, music, jingles and cut-scene cameras. Objects are named by their level
   record, whose object can be damaged, given another speed or path, or asked for its health. Flag 0 and
   counter 0 stand for none. */

/* game_loop_pending: the bits of the requests GameLoop_BeginMissionEnd and GameLoop_BeginCutScene handle */
#ifndef GAME_LOOP_REQUEST_FAIL
#define GAME_LOOP_REQUEST_FAIL 0x4
#endif
#ifndef GAME_LOOP_REQUEST_COMPLETE
#define GAME_LOOP_REQUEST_COMPLETE 0x8
#endif
#ifndef GAME_LOOP_REQUEST_CUT_SCENE
#define GAME_LOOP_REQUEST_CUT_SCENE 0x40
#endif

/* the objectives an uchar of current_progress has bits for, numbered from 1 */
#ifndef MAX_OBJECTIVES
#define MAX_OBJECTIVES 8
#endif

#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5 /* data: DAMAGE_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif
#ifndef MSG_GET_TYPE
#define MSG_GET_TYPE 11 /* data: OBJECT_TYPE_MSG, for the answer */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_CHANGE_SPEED
#define AI_EVENT_CHANGE_SPEED 5 /* Kind.SetSpeed */
#endif
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef MOVE_MODE_SPLINE
#define MOVE_MODE_SPLINE 1
#endif
#ifndef L3D_CAT_TYPE_GEOMETRY
#define L3D_CAT_TYPE_GEOMETRY 0
#endif
#ifndef L3D_TYPE_GENERIC_DESTROYABLE
#define L3D_TYPE_GENERIC_DESTROYABLE 0x14
#endif
#ifndef MAX_DAMAGE
#define MAX_DAMAGE 0xffff /* the most that DAMAGE_MSG.Damage holds */
#endif
#ifndef HEALTH_UNKNOWN
#define HEALTH_UNKNOWN 0x7fffffff /* mission_GetHealth: the name has no health to return */
#endif

#ifndef CRAFT_SPEECH_VOLUME
#define CRAFT_SPEECH_VOLUME 115
#endif
#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x0001 /* shows its subtitle */
#endif
#ifndef SPEECH_IGNORE_LOCK
#define SPEECH_IGNORE_LOCK 0x0040 /* queued although the queue is locked */
#endif

/* The number of the level being played, from 0. */
int __cdecl mission_GetLevel(void)
{
    return game_level;
}

/* The difficulty the level is played at. */
int __cdecl mission_GetDifficulty(void)
{
    return game_difficulty;
}

/* The craft the player is flying, a CRAFT_ id. */
int __cdecl mission_GetPlayerCraft(void)
{
    return add_craft_GetPlayerCraft(0);
}

/* Sets game flag number flag (1 to 128, not checked) to state and returns what it was before. Flag 0 stands
   for no flag: nothing is stored and the result is 1. */
int __cdecl mission_SetFlag(int flag, byte state)
{
    int old_state;

    if (flag != 0) {
        old_state = game_flags[flag];
        game_flags[flag] = state;
        return old_state;
    }
    return 1;
}

/* Sets every game flag whose number is in flags, a list that ends with a 0, to state. */
void __cdecl mission_SetFlags(byte *flags, byte state)
{
    int i;

    for (i = 0; flags[i] != 0; i++) {
        game_flags[flags[i]] = state;
    }
}

/* The state of game flag number flag (1 to 128, not checked); 1 for flag 0, which stands for no flag. */
int __cdecl mission_GetFlag(int flag)
{
    if (flag != 0) {
        return game_flags[flag];
    }
    return 1;
}

/* Sets game counter number counter (1 to 128, not checked) to value and returns what it was before. Counter 0
   stands for no counter: nothing is stored and the result is 0. */
int __cdecl mission_SetCounter(int counter, int value)
{
    int old_value;

    if (counter != 0) {
        old_value = game_counters[counter];
        game_counters[counter] = value;
        return old_value;
    }
    return 0;
}

/* Adds value to game counter number counter (1 to 128, not checked) and returns the sum. Counter 0 stands for
   no counter: nothing is stored and the result is 0. */
int __cdecl mission_AddCounter(int counter, int value)
{
    if (counter != 0) {
        game_counters[counter] += value;
        return game_counters[counter];
    }
    return 0;
}

/* The value of game counter number counter (1 to 128, not checked); 0 for counter 0, which stands for no
   counter. */
int __cdecl mission_GetCounter(int counter)
{
    if (counter != 0) {
        return game_counters[counter];
    }
    return 0;
}

/* Switches one class of turrets on (active 1) or off (0) for the whole level and returns the switch's old value.
   index, not checked: 0 the twin laser turrets, 1 the missile turrets, 2 the mega turrets, 3 the radar dishes,
   4 the single laser turrets, 5 those with a laser or a missile. A turret that is off does not aim or fire, a
   dish that is off does not turn. Loading a level's objects switches all of them on. */
int __cdecl mission_SetTurretActive(int index, byte active)
{
    int old_active;

    old_active = turret_active[index];
    turret_active[index] = active;
    return old_active;
}

/* Hides an objective of the mission (hidden not 0) or shows it (0): the pause menu neither lists nor speaks one
   that is hidden. Objectives count from 1; a number outside 1 to MAX_OBJECTIVES does nothing. */
void __cdecl mission_SetObjectiveHidden(int hidden, int objective)
{
    if (objective >= 1 && objective <= MAX_OBJECTIVES) {
        current_progress.objectives_hidden =
            (uchar)(hidden != 0 ? current_progress.objectives_hidden | (1 << (objective - 1))
                                : current_progress.objectives_hidden & ~(1 << (objective - 1)));
    }
}

/* Marks an objective of the mission as completed. Objectives count from 1; a number outside 1 to MAX_OBJECTIVES
   does nothing. */
void __cdecl mission_CompleteObjective(int objective)
{
    if (objective >= 1 && objective <= MAX_OBJECTIVES) {
        current_progress.objectives_complete |= 1 << (objective - 1);
    }
}

/* The time on mission timer number timer (0 to 7, not checked), in seconds. The game loop starts a level with
   all eight at 0 and counts them up while the game is not paused. */
float __cdecl mission_GetTimer(int timer)
{
    return mission_timers[timer];
}

/* Sets mission timer number timer (0 to 7, not checked) to time, in seconds, from where it counts on up, and
   returns what it was before. */
float __cdecl mission_SetTimer(int timer, float time)
{
    float old_time;

    old_time = mission_timers[timer];
    mission_timers[timer] = time;
    return old_time;
}

/* The game clock, in seconds: 0 at the start of a level, and it stands still while the game is paused.
   cutscene_Play starts it again from 0 for its own scene. */
float __cdecl mission_GetGameTime(void)
{
    return game_time;
}

/* The time the level has run, in seconds. It stands still while the game is paused, and goes on while a
   cut-scene camera of the level is shown. */
float __cdecl mission_GetLevelTime(void)
{
    return level_time;
}

/* A random number from 0 to range - 1, for a range from 1 to 32768; a range of 0 divides by zero. */
short __cdecl mission_GetRandom(int range)
{
    return (short)(rand() % range);
}

/* Asks the game loop to end the level as failed, and has the speech fade out and what is queued of it dropped.
   Does nothing unless the level is being played: not while the game is paused, in a cut scene or on the way to
   a restart after a lost craft, and not once an end of the mission has begun. */
void __cdecl mission_Fail(void)
{
    if (game_loop_state == GAME_LOOP_PLAYING) {
        game_loop_pending |= GAME_LOOP_REQUEST_FAIL;
        SpeechFadeOut();
    }
}

/* Asks the game loop to end the level as completed, and has the speech fade out and what is queued of it
   dropped. Does nothing where mission_Fail does nothing. */
void __cdecl mission_Complete(void)
{
    if (game_loop_state == GAME_LOOP_PLAYING) {
        game_loop_pending |= GAME_LOOP_REQUEST_COMPLETE;
        SpeechFadeOut();
    }
}

/* 1 if the level was started again because the mission failed, 0 on the first attempt. A craft lost and replaced
   within an attempt does not count. */
int __cdecl mission_IsRetry(void)
{
    return !game_loop_first_attempt;
}

/* Puts count, brought into the range 0 to 255, into the level's statistics as the number of friendlies saved. */
void __cdecl mission_SetFriendliesSaved(int count)
{
    if (count < 0) {
        count = 0;
    }
    if (count > 255) {
        count = 255;
    }
    current_level_stats.FriendliesSaved = (uchar)count;
}

/* Has Func called once, as soon as game flag Flag is State (0 or 1) and game counter Counter is at least Value.
   Flag 0 leaves the flag out of the condition, Counter 0 the counter. Returns false, and nothing is
   registered, when the table of events is full. */
bool __cdecl mission_AddCondition(game_event_callback Func, byte Flag, byte State, byte Counter, int Value)
{
    return GameEvents_AddCondition(Func, Flag, State, Counter, Value, 0);
}

/* Has Func called once, when Time seconds have passed, those of a pause not counted. Returns false, and nothing
   is registered, when the table of events is full. */
bool __cdecl mission_AddTimer(game_event_callback Func, float Time)
{
    return GameEvents_AddTimer(Func, Time);
}

/* Asks the game loop to show the level through the cut-scene camera whose record in the level is called
   camera_name. The name is not copied, so it has to stay where it is; the level has to have the record. */
void __cdecl mission_SetCutSceneCamera(char *camera_name)
{
    cut_scene_camera_name = camera_name;
    game_loop_pending |= GAME_LOOP_REQUEST_CUT_SCENE;
}

#ifndef MISSION_SPEECH_FLAGS
/* 0x2 is one of the two bits that lower the music and the effects before the clip starts */
#define MISSION_SPEECH_FLAGS (SPEECH_SUBTITLE | 0x2 | SPEECH_IGNORE_LOCK)
#endif

/* Returns the distance between the object that stands for the level record of the given name and player 0's
   craft, or 1e7 when there is no such record or it has no object now. */
float __cdecl mission_GetDistanceToPlayer(char *name)
{
    l3d_object *object;
    obj_common *common;
    obj_common *player_common;
    float dx;
    float dy;
    float dz;

    object = l3d_Find(name);
    if (object != NULL && object->ID != NODE_NIL) {
        common = message_GetCommon(object->ID);
        player_common = message_GetCommon(add_craft_GetPlayerID(0));
        dx = common->pos.x - player_common->pos.x;
        dy = common->pos.y - player_common->pos.y;
        dz = common->pos.z - player_common->pos.z;
        return (float)sqrt(dx * dx + dy * dy + dz * dz);
    }
    return 1e7f;
}

/* Returns four times the y of player 0's craft. y points down: the higher the craft, the smaller the result. */
float __cdecl mission_GetPlayerY(void)
{
    return add_craft_GetPlayerPos(0)->pos.y / 0.25f;
}

/* Sends the object of the level record name an AI_EVENT_CHANGE_SPEED: the new speed, or with relative the factor
   for the present one, to be reached in time seconds, with a least speed of 0. Nothing happens when there is
   no such record or it has no object now. */
void __cdecl mission_SetSpeed(char *name, float speed, bool relative, float time)
{
    l3d_object *object;
    AI_EVENT_MSG event;

    object = l3d_Find(name);
    if (object != NULL && object->ID != NODE_NIL) {
        event.Type = AI_EVENT_CHANGE_SPEED;
        event.Kind.SetSpeed.Speed = speed;
        event.Kind.SetSpeed.MinSpeed = 0.0f;
        event.Kind.SetSpeed.Time = time;
        event.Kind.SetSpeed.Relative = relative;
        message_Send(object->ID, MSG_AI_EVENT, &event);
    }
}

/* Puts the AI of the object of the level record name on the path path_name with fresh steering state. An AI
   that follows a path already keeps its speed and its bank, any other starts with 0 for both. Returns the
   result of ai_movement_StartSpline, or 0 when a record is missing, or the object or its AI. */
int __cdecl mission_StartPath(char *name, char *path_name)
{
    l3d_object *object;
    l3d_spline *spline;
    AI_VARS *AI;
    float speed;
    float bank;

    object = l3d_Find(name);
    if (object != NULL && object->ID != NODE_NIL) {
        spline = l3d_Find(path_name);
        if (spline != NULL) {
            AI = message_GetObject(object->ID)->ai;
            if (AI != NULL) {
                if (AI->MoveMode == MOVE_MODE_SPLINE) {
                    bank = AI->Move.Spline.Bank;
                    speed = AI->Move.Spline.Speed;
                } else {
                    bank = 0.0f;
                    speed = 0.0f;
                }
                return ai_movement_StartSpline(AI, spline, speed, 0.0f, 0.0f, 0.0f, bank);
            }
        }
    }
    return 0;
}

/* Moves the AI of the object of the level record name from the path it follows to the path path_name, at its
   present speed and bank. Returns the result of ai_movement_SwitchSpline, or 0 when a record is missing, or
   the object or its AI, or when the AI follows no path. */
int __cdecl mission_SwitchPath(char *name, char *path_name)
{
    l3d_object *object;
    l3d_spline *spline;
    AI_VARS *AI;
    float speed;
    float bank;

    object = l3d_Find(name);
    if (object != NULL && object->ID != NODE_NIL) {
        spline = l3d_Find(path_name);
        if (spline != NULL) {
            AI = message_GetObject(object->ID)->ai;
            if (AI != NULL && AI->MoveMode == MOVE_MODE_SPLINE) {
                bank = AI->Move.Spline.Bank;
                speed = AI->Move.Spline.Speed;
                return ai_movement_SwitchSpline(AI, spline, speed, 0.0f, 0.0f, 0.0f, bank);
            }
        }
    }
    return 0;
}

/* Returns the health of the level record name: its object's, from the AI or, without one, from the answer to
   MSG_GET_TYPE, or while it has no object the one the record itself holds for game_difficulty. Returns
   HEALTH_UNKNOWN when there is no such record, when the object without an AI does not answer, or when a
   record without an object is not of the category L3D_CAT_TYPE_GEOMETRY. */
int __cdecl mission_GetHealth(char *name)
{
    void *record;
    l3d_object *object;
    l3d_gend *gend;
    AI_VARS *AI;
    OBJECT_TYPE_MSG answer;

    record = l3d_Find(name);
    object = record;
    if (object != NULL) {
        if (object->ID != NODE_NIL) {
            AI = message_GetObject(object->ID)->ai;
            if (AI != NULL) {
                return ai_GetHealth(AI);
            }
            answer.field_0x0 = 0xffff;
            answer.Type = -1;
            message_Send(object->ID, MSG_GET_TYPE, &answer);
            if (answer.Type != -1) {
                /* note: Health is not set before the message, and not every handler that sets Type sets it */
                return answer.Health;
            }
        } else if (object->Cat == L3D_CAT_TYPE_GEOMETRY) {
            /* note: read as a generic destroyable's record, whatever the type */
            gend = record;
            return gend->Health[game_difficulty];
        }
    }
    return HEALTH_UNKNOWN;
}

/* Returns the health of the object of the level record name in percent of its maximum, or 100 when there is no
   such record, or it has no object now, or the object no AI. */
float __cdecl mission_GetHealthPercent(char *name)
{
    l3d_object *object;
    message_obj *obj;

    object = l3d_Find(name);
    if (object != NULL && object->ID != NODE_NIL) {
        obj = message_GetObject(object->ID);
        if (obj->ai != NULL) {
            return ai_GetHealthPercent(obj->ai);
        }
    }
    return 100.0f;
}

/* Damages the level record name and returns the health left, or 0 when there is no such record. An object gets
   a MSG_DAMAGE of at most MAX_DAMAGE, without a shot or a shooter. While the record has no object, damage comes
   off the health that the record holds for game_difficulty, which may go below 0, and a generic destroyable's
   game flag and counters are changed, at each call and whatever health is left. */
int __cdecl mission_DamageObject(char *name, int damage)
{
    int health = 0;
    void *record;
    l3d_object *object;
    l3d_gend *gend;
    message_obj *obj;
    DAMAGE_MSG damage_msg;
    OBJECT_TYPE_MSG answer;

    record = l3d_Find(name);
    object = record;
    if (object != NULL) {
        if (object->ID != NODE_NIL) {
            damage_msg.ShotID = NODE_NIL;
            damage_msg.ShooterID = NODE_NIL;
            damage_msg.Weapon = 7;
            damage_msg.Damage = (ushort)(damage > MAX_DAMAGE ? MAX_DAMAGE : damage);
            damage_msg.Hit = NULL;
            message_Send(object->ID, MSG_DAMAGE, &damage_msg);
            /* note: a generic destroyable that this destroys and that leaves nothing standing is deleted by now,
               and its record's ID is NODE_NIL, which message_GetObject must not get */
            obj = message_GetObject(object->ID);
            if (obj->ai != NULL) {
                health = ai_GetHealth(message_GetObject(object->ID)->ai);
            } else {
                answer.field_0x0 = 0xffff;
                answer.Type = -1;
                message_Send(obj->id, MSG_GET_TYPE, &answer);
                if (answer.Type != -1) {
                    health = answer.Health;
                } else {
                    gend = record;
                    health = gend->Health[game_difficulty];
                }
            }
        } else {
            gend = record;
            gend->Health[game_difficulty] -= damage;
            health = gend->Health[game_difficulty];
            if (gend->BaseType == L3D_TYPE_GENERIC_DESTROYABLE) {
                worldobjects_SetFlagAndModCounters(gend->DestroyEvent.SetFlag, gend->DestroyEvent.SetFlag_to,
                                                   gend->DestroyEvent.ModCount, gend->DestroyEvent.ModAmount,
                                                   gend->DestroyEvent_ModCount2, gend->DestroyEvent_ModAmount2);
            }
        }
    }
    return health;
}

/* Sends the object of the level record name an AI_EVENT_SET_SIDE with side, 0 to 2; 1 is the enemy's. Nothing
   happens for another side, or when there is no such record or it has no object now. */
void __cdecl mission_SetSide(char *name, int side)
{
    l3d_object *object;
    AI_EVENT_MSG event;

    object = l3d_Find(name);
    if (object != NULL && object->ID != NODE_NIL && side >= 0 && side <= 2) {
        event.Type = AI_EVENT_SET_SIDE;
        event.Kind.Data[0] = side;
        message_Send(object->ID, MSG_AI_EVENT, &event);
    }
}

/* Sets laser_homing_rate, which tie_fighter_FireGun sends to the lasers it fires, but for those of a TIE_TCC. */
void __cdecl mission_SetLaserHomingRate(float value)
{
    laser_homing_rate = value;
}

/* Queues speech clip id, with no delay of its own, with its subtitle and even while the queue is locked. */
void __cdecl mission_PlaySpeech(int id)
{
    SpeechQueueLine(id, CRAFT_SPEECH_VOLUME, 0.0f, MISSION_SPEECH_FLAGS);
}

/* Like mission_PlaySpeech, but the clip starts delay seconds after the one before it. */
void __cdecl mission_PlaySpeechDelayed(int id, float delay)
{
    SpeechQueueLine(id, CRAFT_SPEECH_VOLUME, delay, MISSION_SPEECH_FLAGS);
}

/* Fades out the speech clip playing, empties the queue and locks it. mission_PlaySpeech and
   mission_PlaySpeechDelayed still queue clips afterwards. */
void __cdecl mission_StopSpeech(void)
{
    SpeechFadeOut();
}

/* Queues a song of the level's music switch box_name as the new level song. music picks it: 0 EnterMusic,
   1 Choice1, 2 Fallback, 3 LeaveMusic. sm_SetMusic does nothing unless the mission is being played. */
void __cdecl mission_SetMusic(char *box_name, int music)
{
    sm_SetMusic(box_name, music);
}

/* Like mission_SetMusic, but the song becomes the level song at once, whatever the state of the game loop. */
void __cdecl mission_SetMusicNow(char *box_name, int music)
{
    sm_SetMusicNow(box_name, music);
}

/* Requests one of the jingles 0 to 7; another number does nothing. */
void __cdecl mission_PlayJingle(int jingle)
{
    sm_PlayJingle(jingle);
}
