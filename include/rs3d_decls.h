/* The program's functions and globals, with their addresses in the original program. */
#pragma once
#include "rs3d_types.h"

/* the module's functions */
int __cdecl ai_SetupHealth(AI_VARS *AI, int *health, void *l3dParam);   /* 0x401000 */
int __cdecl ai_GetHealth(AI_VARS *AI);   /* 0x40108c */
int __cdecl ai_ApplyDamage(AI_VARS *AI, int damage);   /* 0x4010bd */
int __cdecl ai_GetDamage(AI_VARS *AI);   /* 0x40112a */
float __cdecl ai_GetHealthPercent(AI_VARS *AI);   /* 0x401171 */
bool __cdecl ai_IsInCone(obj_common *from, float range, float cosAngle, obj_common *target);   /* 0x4011bf */
bool __cdecl ai_IsInConeDist(obj_common *from, float range, float cosAngle, obj_common *target, float *dist);   /* 0x40127f */
bool __cdecl ai_IsInConeAxis(obj_common *from, float range, float cosAngle, obj_common *target, int unused, hal_vec3 *axis);   /* 0x401322 */
float __cdecl ai_GetTurnAngle(obj_common *from, obj_common *target, hal_vec3 *axis);   /* 0x40141c */
float __cdecl ai_GetTurnAngleDist(obj_common *from, obj_common *target, hal_vec3 *axis, float *dist);   /* 0x4014db */
bool __cdecl ai_IsSphereVisible(hal_vec3 *center, float radius);   /* 0x4015a7 */
int __cdecl ai_PickEntry(char *list, int index, char *out);   /* 0x401610 */
int __cdecl ai_PickRandomEntry(char *list, char *out);   /* 0x4016d0 */
bool __cdecl ai_TestSystemFlag(AI_VARS *AI, int flag);   /* 0x401711 */
bool __cdecl ai_ReleaseL3DParam(AI_VARS *AI, bool killed, l3d_object *l3dParam, bool savePos, void *destroyEvent);   /* 0x401718 */
void __cdecl ai_SaveL3DPosition(AI_VARS *AI, l3d_object *l3dParam);   /* 0x4018df */
void __cdecl ai_SetSide(AI_VARS *AI, int side);   /* 0x401954 */
int __cdecl ai_GetSide(AI_VARS *AI);   /* 0x4019af */
void __cdecl ai_SetupTargeting(AI_VARS *AI, float ViewAngle, float ViewRange, float FireAngle, float FireRange);   /* 0x4019be */
bool __cdecl ai_UpdateTarget(AI_VARS *AI, int Class, int Class2, float dt);   /* 0x401a6a */
void __cdecl ai_UnlinkTarget(AI_TARGET *target);   /* 0x40208f */
bool __cdecl ai_LinkTarget(AI_TARGET *target, ushort id);   /* 0x402109 */
bool __cdecl ai_HasTarget(AI_VARS *AI);   /* 0x40217a */
bool __cdecl ai_IsTargetInFireCone(AI_VARS *AI);   /* 0x402230 */
bool __cdecl ai_IsTargetInView(AI_VARS *AI);   /* 0x40232f */
bool __cdecl ai_IsTargetInCone(AI_VARS *AI, float range, float angle);   /* 0x40242d */
obj_common * __cdecl ai_GetTargetCommon(AI_VARS *AI, obj_common *buf);   /* 0x402549 */
ushort __cdecl ai_GetTargetID(AI_VARS *AI);   /* 0x4025e1 */
void __cdecl ai_ClearTarget(AI_VARS *AI);   /* 0x40262e */
void __cdecl ai_MakeUntargetable(message_obj *obj);   /* 0x402644 */
void __cdecl ai_MakeTargetable(message_obj *obj);   /* 0x40265a */
void __cdecl ai_InitGun(AI_GUN *gun, float BurstTime, float PauseTime, float Shots, float Jitter, ai_fire FireFn, float ShotSpeed, float Range, float Spread);   /* 0x402672 */
void __cdecl ai_SetupGun(AI_VARS *AI, float BurstTime, float PauseTime, float Shots, float Jitter, ai_fire FireFn, int gun, float ShotSpeed, float Range, float Spread);   /* 0x402761 */
void __cdecl ai_TickGun(AI_VARS *AI, AI_GUN *gun, float dt, int unused);   /* 0x4027bc */
void __cdecl ai_UpdateGun(AI_VARS *AI, float dt, int unused, int gun);   /* 0x4029df */
ushort __cdecl ai_FireWeapon(AI_VARS *AI, int type, obj_common *pos, hal_vec3 *scale, uchar light, float speed, float range);   /* 0x402a26 */
void __cdecl ai_QueueShot(AI_GUN *gun, float delay);   /* 0x402ac6 */
void __cdecl ai_QueueGunShot(AI_VARS *AI, float delay, int gun);   /* 0x402ae9 */
float __cdecl ai_GetWeaponPower(AI_VARS *AI);   /* 0x402b28 */
bool __cdecl ai_SetWeaponPower(AI_VARS *AI, float power);   /* 0x402b36 */
void __cdecl ai_TurnToTarget(AI_VARS *AI, obj_common *self, float speed, float maxTurn);   /* 0x402b49 */
void __cdecl ai_ApplySpread(AI_VARS *AI, obj_common *c, bool keep);   /* 0x402c27 */
int __cdecl ai_RayCastObjects(obj_common *from, ushort group, AI_RAY_QUERY *q);   /* 0x402d26 */
ushort __cdecl ai_RayFirstHit(obj_common *from, ushort group, AI_RAY_QUERY *q);   /* 0x402e41 */
ushort __cdecl ai_RayNextHit(AI_RAY_QUERY *q);   /* 0x402f9d */
void __cdecl ai_SortHits(float *dist, ushort *ids, int lo, int hi);   /* 0x403042 */
void __cdecl ai_SwapHits(float *dist, ushort *ids, int i, int j);   /* 0x403127 */
int __cdecl ai_FindTargetsInCone(AI_CONE_QUERY *q);   /* 0x40318d */
int __cdecl ai_GetObjectSide(ushort id);   /* 0x4034bb */
bool __cdecl ai_IsLineOfFireClear(AI_VARS *AI, obj_common *from, int gun, float *blockDist);   /* 0x403509 */
bool __cdecl ai_IsLineOfFireClearAhead(AI_VARS *AI, obj_common *from, float ahead, int gun, float *blockDist);   /* 0x403784 */
void __cdecl ai_LeadTarget(obj_common *from, obj_common *target, float speed, hal_vec3 *aim_point);   /* 0x4037d7 */
float __cdecl ai_ProbeRay(hal_vec3 *pos, hal_vec3 *dir, ushort ignoreID, ushort *hitID, float length, float stopDist, float *groundDist, hal_vec3 *groundNormal, byte flags, uchar *hitFlags);   /* 0x403876 */
void __cdecl ai_CountKill(message_obj *obj);   /* 0x403bb9 */
int __cdecl ai_HandleDamageRequest(message_obj *obj, void *data);   /* 0x403c00 */
bool __cdecl ai_movement_StartSpline(AI_VARS *AI, l3d_spline *spline, float speed, float StartTime, float offset, float OffsetAngle, float bank);   /* 0x403c70 */
bool __cdecl ai_movement_SetSpline(AI_VARS *AI, l3d_spline *spline, float speed, float StartTime, float offset, float OffsetAngle, float bank, bool reset);   /* 0x403c9b */
bool __cdecl ai_movement_SwitchSpline(AI_VARS *AI, l3d_spline *spline, float speed, float StartTime, float offset, float OffsetAngle, float bank);   /* 0x403f93 */
bool __cdecl ai_movement_SetVariance(AI_VARS *AI, float MaxVariance, float BankScale, float TurnLimit);   /* 0x403fbe */
void __cdecl ai_movement_Push(AI_VARS *AI, hal_vec3 *push);   /* 0x40406b */
void __cdecl ai_movement_Update(AI_VARS *AI, float dt);   /* 0x404198 */
float __cdecl ai_movement_GetBobScale(AI_VARS *AI, float dt);   /* not in the original */
bool __cdecl ai_movement_FollowSpline(AI_VARS *AI, float dt);   /* 0x40421d */
bool __cdecl ai_movement_ChooseNextSpline(AI_VARS *AI, AI_SPLINE *spline);   /* 0x405339 */
bool __cdecl ai_movement_TestFlag(AI_VARS *AI, int flag);   /* 0x40572e */
void __cdecl ai_movement_ApplyVariance(AI_VARS *AI, AI_SPLINE *sp, obj_common *common, float dt);   /* 0x405788 */
bool __cdecl ai_movement_DoEvent(AI_VARS *AI, l3d_sphere *event);   /* 0x406104 */
bool __cdecl ai_movement_SetWait(AI_VARS *AI, float time, uchar flag, uchar FlagValue, uchar counter, int count);   /* 0x40667c */
void __cdecl ai_movement_SetFlags(AI_VARS *AI, ushort set, ushort clear);   /* 0x4066dc */
void __cdecl ai_movement_SetNoseUp(AI_VARS *AI);   /* 0x40671a */
void __cdecl ai_movement_SetSpeed(AI_VARS *AI, float speed, float MinSpeed, float time, bool relative);   /* 0x406749 */
float __cdecl ai_movement_GetSpeed(AI_VARS *AI);   /* 0x406830 */
void __cdecl ai_movement_Stop(AI_VARS *AI);   /* 0x406874 */
float __cdecl ai_movement_SwapHeight(AI_VARS *AI, float Height);   /* 0x406883 */
bool __cdecl ai_movement_StartWanderSphere(AI_VARS *AI, l3d_sphere *sphere, float speed, float TurnRate);   /* 0x4068b7 */
bool __cdecl ai_movement_SetWanderSphereTurns(AI_VARS *AI, float Time, float TimeVariance, float Angle, float AngleVariance, float TurnRate);   /* 0x40696b */
void __cdecl ai_movement_WanderSphere(AI_VARS *AI, float dt);   /* 0x4069c9 */
bool __cdecl ai_movement_StartWanderBox(AI_VARS *AI, l3d_object *, float speed, float TurnRate);   /* 0x406ed8 */
bool __cdecl ai_movement_SetWanderBoxTurns(AI_VARS *AI, float Time, float TimeVariance, float Angle, float AngleVariance, float TurnRate);   /* 0x406f8c */
void __cdecl ai_movement_WanderBox(AI_VARS *AI, float dt);   /* 0x406fea */
bool __cdecl ai_movement_StartChase(AI_VARS *AI, char *area, float speed, float TurnRate, int aggression);   /* 0x407690 */
void __cdecl ai_movement_Chase(AI_VARS *AI, float dt);   /* 0x407aa4 */
void __cdecl ai_movement_ProbeObstacles(AI_VARS *AI, float dt);   /* 0x408f2a */
void __cdecl ai_movement_SpreadGroundHit(int ray, hal_vec3 *normal, float dist, AI_PROBE *probe);   /* 0x409a08 */
void __cdecl ai_movement_SpreadLowGroundHit(int ray, hal_vec3 *normal, float dist, AI_PROBE *probe);   /* 0x409ff0 */
int __cdecl ai_movement_ChooseAvoidDir(AI_VARS *AI, float dt, float *AvoidPitch, float *AvoidYaw);   /* 0x40a37c */
bool __cdecl ai_movement_CheckCollision(AI_VARS *AI, float dt, int damage);   /* 0x40aa5c */
void __cdecl level_script_Init(void);   /* 0x40ab20 */
void __cdecl level_script_Restart(void);   /* 0x40ab33 */
void __cdecl level_script_CalculateFriendliesSaved(void);   /* 0x40ab46 */
void __cdecl level_script_CheckComplexObjectives(float dt);   /* 0x40ab59 */
void __cdecl ai_sys_Init(void);   /* 0x40ab80 */
void __cdecl ai_sys_FreeAll(void);   /* 0x40abb2 */
bool __cdecl ai_sys_Create(AI_VARS **ai, int size, message_obj *obj, ai_sys_init_fn init, void *data);   /* 0x40ac10 */
AI_VARS * __cdecl ai_sys_AllocVars(int size);   /* 0x40adbb */
bool __cdecl ai_sys_Destroy(AI_VARS **ai);   /* 0x40b096 */
void __cdecl ai_sys_FreeVars(AI_VARS *ai);   /* 0x40b0b9 */
void __cdecl ai_sys_CheckRemove(AI_VARS *AiVars);   /* 0x40b24c */
int __cdecl mission_GetLevel(void);   /* 0x40b280 */
int __cdecl mission_GetDifficulty(void);   /* 0x40b28a */
int __cdecl mission_GetPlayerCraft(void);   /* 0x40b294 */
int __cdecl mission_SetFlag(int flag, byte state);   /* 0x40b2a3 */
void __cdecl mission_SetFlags(byte *flags, byte state);   /* 0x40b2d5 */
int __cdecl mission_GetFlag(int flag);   /* 0x40b312 */
int __cdecl mission_SetCounter(int counter, int value);   /* 0x40b331 */
int __cdecl mission_AddCounter(int counter, int value);   /* 0x40b360 */
int __cdecl mission_GetCounter(int counter);   /* 0x40b390 */
int __cdecl mission_SetTurretActive(int index, byte active);   /* 0x40b3a9 */
void __cdecl mission_SetObjectiveHidden(int hidden, int objective);   /* 0x40b3ce */
void __cdecl mission_CompleteObjective(int objective);   /* 0x40b426 */
float __cdecl mission_GetTimer(int timer);   /* 0x40b452 */
float __cdecl mission_SetTimer(int timer, float time);   /* 0x40b461 */
float __cdecl mission_GetGameTime(void);   /* 0x40b486 */
float __cdecl mission_GetLevelTime(void);   /* 0x40b491 */
short __cdecl mission_GetRandom(int range);   /* 0x40b49c */
void __cdecl mission_Fail(void);   /* 0x40b4ad */
void __cdecl mission_Complete(void);   /* 0x40b4cc */
int __cdecl mission_IsRetry(void);   /* 0x40b4eb */
void __cdecl mission_SetFriendliesSaved(int count);   /* 0x40b4fc */
bool __cdecl mission_AddCondition(game_event_callback Func, byte Flag, byte State, byte Counter, int Value);   /* 0x40b526 */
bool __cdecl mission_AddTimer(game_event_callback Func, float Time);   /* 0x40b557 */
void __cdecl mission_SetCutSceneCamera(char *camera_name);   /* 0x40b57a */
float __cdecl mission_GetDistanceToPlayer(char *name);   /* 0x40b596 */
float __cdecl mission_GetPlayerY(void);   /* 0x40b64d */
void __cdecl mission_SetSpeed(char *name, float speed, bool relative, float time);   /* 0x40b665 */
int __cdecl mission_StartPath(char *name, char *path_name);   /* 0x40b6c8 */
int __cdecl mission_SwitchPath(char *name, char *path_name);   /* 0x40b78a */
int __cdecl mission_GetHealth(char *name);   /* 0x40b838 */
float __cdecl mission_GetHealthPercent(char *name);   /* 0x40b8ee */
int __cdecl mission_DamageObject(char *name, int damage);   /* 0x40b94e */
void __cdecl mission_SetSide(char *name, int side);   /* 0x40badd */
void __cdecl mission_SetLaserHomingRate(float value);   /* 0x40bb39 */
void __cdecl mission_PlaySpeech(int id);   /* 0x40bb46 */
void __cdecl mission_PlaySpeechDelayed(int id, float delay);   /* 0x40bb5d */
void __cdecl mission_StopSpeech(void);   /* 0x40bb76 */
void __cdecl mission_SetMusic(char *box_name, int music);   /* 0x40bb80 */
void __cdecl mission_SetMusicNow(char *box_name, int music);   /* 0x40bb95 */
void __cdecl mission_PlayJingle(int jingle);   /* 0x40bbaa */
void __cdecl awing_InitVars(AWING_VARS *av, int player, ushort flags);   /* 0x40bbc0 */
void __cdecl awing_Update(AWING_VARS *av, float dt);   /* 0x40bfd1 */
void __cdecl awing_RotateTNodeY(hal_node *tn, hob_tnode *node, float angle);   /* 0x40c476 */
ushort __cdecl awing_FindTarget(obj_common *from, hal_vec3 *aim_point, ushort current, float range, float minCos, float speed, byte side);   /* 0x40c5d6 */
ushort __cdecl awing_FindTargetAnySide(obj_common *from, hal_vec3 *aim_point, ushort current, float range, float minCos, float speed);   /* 0x40c8fc */
void __cdecl awing_FireLaser(AWING_VARS *av, int gun, hal_vec3 *pos);   /* 0x40c924 */
void __cdecl awing_UpdateWeapons(AWING_VARS *av, float dt);   /* 0x40caf1 */
void __cdecl awing_RotateTNodeX(hal_node *tn, hob_tnode *node, float angle);   /* 0x40d047 */
int __cdecl awing_Handler(message_obj *obj, ushort msg, void *data);   /* 0x40d1a7 */
void __cdecl cockpit_Jolt(player_craft *cv, hal_vec3 *away, float amount);   /* 0x40d660 */
int __cdecl cockpit_Handler(message_obj *obj, ushort msg, void *data);   /* 0x40d762 */
void __cdecl cockpit_InitLamps(COCKPIT_VARS *cv, uchar craft_type);   /* 0x40df80 */
void __cdecl cockpit_UpdateLamps(COCKPIT_VARS *cv, uchar craft_type, float dt);   /* 0x40e09d */
hob_snode * __cdecl cockpit_FindSNode(char *name);   /* 0x40e33a */
void __cdecl cockpit_GetMatrix(hal_matrix *out);   /* 0x40e354 */
void __cdecl cockpit_GetClipPlanes(float *near_clip, float *far_clip);   /* 0x40e371 */
void __cdecl cockpit_AddLocalOffset(hal_vec3 *pos, hal_vec3 *offset, player_craft *cv);   /* 0x40e38b */
float __cdecl cockpit_GetTiltTime(void);   /* 0x40e438 */
void __cdecl craft_StopEffects(player_craft *cv);   /* 0x40e450 */
void __cdecl craft_StopWakeSound(player_craft *cv);   /* 0x40e4ce */
void __cdecl craft_StartFFEffect(player_craft *cv, int effect);   /* 0x40e4fc */
void __cdecl craft_StopAllFFEffects(void);   /* 0x40e5a6 */
void __cdecl craft_PlaySpeech(int id, ushort flags);   /* 0x40e5b0 */
bool __cdecl craft_PlaySpeechOnce(int id, ushort flags);   /* 0x40e5f2 */
void __cdecl craft_ResetSpeechOnce(int id);   /* 0x40e6b7 */
void __cdecl craft_UpdateSpeechTimer(player_craft *cv, float dt);   /* 0x40e706 */
void __cdecl craft_SetExternalVelocity(uchar player, hal_vec3 *velocity);   /* 0x40e72d */
float __cdecl craft_GetMinY(void);   /* 0x40e75a */
void __cdecl craft_PlaceAtStart(player_craft *cv, hal_vec3 *pos);   /* 0x40e765 */
l3d_object * __cdecl craft_FindRestartPoint(hal_vec3 *pos);   /* 0x40eaea */
void __cdecl craft_RegenerateHealth(player_craft *cv, float dt);   /* 0x40ebe8 */
void __cdecl craft_Update(player_craft *cv, float dt);   /* 0x40ecce */
void __cdecl craft_PlayCollisionSound(player_craft *cv, bool hit_object);   /* 0x410ee7 */
void __cdecl craft_PlayCrashSound(player_craft *cv);   /* 0x410f46 */
void __cdecl craft_KeepInBounds(player_craft *cv, float dt);   /* 0x410f71 */
void __cdecl craft_PlayDeathSpeech(player_craft *cv);   /* 0x4111d3 */
void __cdecl craft_ApplyExternalVelocity(player_craft *cv, float dt);   /* 0x411244 */
void __cdecl craft_UpdateAltitude(player_craft *cv, float dt, float *pitch, float *heading, float *roll, bool *auto_level, bool *auto_roll);   /* 0x4113b5 */
void __cdecl craft_StartWakeSound(player_craft *cv);   /* 0x412441 */
void __cdecl craft_UpdateWakeSound(player_craft *cv);   /* 0x412514 */
void __cdecl craft_UpdateMatrix(player_craft *cv);   /* 0x412571 */
void __cdecl craft_Explode(player_craft *cv, bool hit_ground);   /* 0x41263f */
void __cdecl craft_KeepAboveGround(player_craft *cv);   /* 0x412b23 */
void __cdecl craft_Crash(player_craft *cv);   /* 0x412b6d */
void __cdecl craft_LevelOnGround(player_craft *cv);   /* 0x412d2d */
void __cdecl craft_UpdateCrash(player_craft *cv, float dt);   /* 0x412de0 */
void __cdecl craft_UpdateExplosion(player_craft *cv, float dt);   /* 0x4131b8 */
void __cdecl craft_Die(player_craft *cv);   /* 0x4134bc */
void __cdecl craft_UpdateDead(player_craft *cv, float dt);   /* 0x41356e */
bool __cdecl craft_CheckShield(player_craft *cv);   /* 0x413576 */
void __cdecl craft_UpdateRespawn(player_craft *cv, float dt);   /* 0x4135c5 */
void __cdecl craft_InitVars(player_craft *cv);   /* 0x413601 */
void __cdecl craft_InitSpeechOnce(void);   /* 0x41384e */
void __cdecl craft_ClearExternalVelocity(player_craft *cv);   /* 0x413a19 */
void __cdecl craft_ClearSlopeBlend(void);   /* 0x413a45 */
void __cdecl craft_LockButtons(player_craft *cv);   /* 0x413a5e */
void __cdecl craft_TakeHit(player_craft *cv, DAMAGE_MSG *hit);   /* 0x413ad6 */
void __cdecl craft_PlayHitSound(player_craft *cv);   /* 0x413e8e */
bool __cdecl craft_ApplyDamage(player_craft *cv, float damage);   /* 0x413eb9 */
void __cdecl craft_PlayDamageSpeech(player_craft *cv);   /* 0x41416d */
void __cdecl craft_SelfDestruct(player_craft *cv);   /* 0x4143ff */
bool __cdecl craft_CheckShock(player_craft *cv, hal_vec3 *pos, float start_size, float end_size, float duration);   /* 0x414437 */
int __cdecl craft_EngineSoundHandler(message_obj *obj, ushort msg, void *data);   /* 0x414510 */
ushort __cdecl craft_fx_LoadReflectionMap(char *name);   /* 0x414850 */
void __cdecl craft_fx_SetViewCoords(hal_mesh *mesh, hal_matrix *m, hal_vec3 *eye);   /* 0x414948 */
void __cdecl craft_fx_SetReflectCoords(hal_mesh *mesh, hal_matrix *m, hal_vec3 *eye);   /* 0x414c25 */
void __cdecl craft_fx_SetEngineGlow(hal_vec3s *verts, hal_vec3s *ref, ushort glow);   /* 0x414ea1 */
void __cdecl craft_fx_InitVars(object_inst *inst, CRAFT_FX_VARS *var, ushort owner);   /* 0x414f04 */
void __cdecl craft_fx_FreeVars(CRAFT_FX_VARS *var);   /* 0x4153ae */
void __cdecl craft_fx_Update(CRAFT_FX_VARS *fx, hal_vec3 *eye, float speed);   /* 0x4153e0 */
CRAFT_FX_VARS * __cdecl craft_fx_Create(object_inst *inst);   /* 0x4155ad */
int __cdecl craft_fx_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4155df */
byte __cdecl collide_UpdateCraft(player_craft *cv, float dt, float *pitch, float *yaw, float *roll, byte *contact);   /* 0x415750 */
ushort __cdecl collide_FindFirstHit(hal_vec3 *origin, hal_vec3 *ray, ushort ignoreID, float dt, ray_hit *hit, ushort group);   /* 0x4165bc */
void __cdecl falcon_InitVars(FALCON_VARS *fv, int player, ushort flags);   /* 0x416690 */
void __cdecl falcon_Update(FALCON_VARS *fv, float dt);   /* 0x41692f */
void __cdecl falcon_FireLaser(FALCON_VARS *fv, uchar gun);   /* 0x416d5e */
float __cdecl falcon_StepTurretAngle(float angle, float target, float dt);   /* 0x416e8a */
void __cdecl falcon_InitGuns(player_craft *cv, FALCON_VARS *fv);   /* 0x416f79 */
void __cdecl falcon_BuildParentMatrix(hal_matrix *out, hal_node *node, hal_node *stop);   /* 0x4171eb */
void __cdecl falcon_AimTurrets(player_craft *cv, FALCON_VARS *fv, float dt);   /* 0x417244 */
void __cdecl falcon_RotateTNode(hal_node *tn, hob_tnode *node, float angle, uchar axis);   /* 0x417542 */
void __cdecl falcon_UpdateWeapons(FALCON_VARS *fv, float dt);   /* 0x4176c6 */
int __cdecl falcon_Handler(message_obj *obj, ushort msg, void *data);   /* 0x41787f */
void __cdecl interceptor_InitVars(INTERCEPTOR_VARS *iv, int player, ushort flags);   /* 0x417d30 */
void __cdecl interceptor_Update(INTERCEPTOR_VARS *iv, float dt);   /* 0x417fc2 */
void __cdecl interceptor_FireLaser(INTERCEPTOR_VARS *iv, uint gun);   /* 0x418361 */
void __cdecl interceptor_UpdateWeapons(INTERCEPTOR_VARS *iv, float dt);   /* 0x41853c */
int __cdecl interceptor_Handler(message_obj *obj, ushort msg, void *data);   /* 0x41884f */
void __cdecl naboo_InitVars(NABOO_VARS *nv, int player, ushort flags);   /* 0x418d00 */
void __cdecl naboo_Update(NABOO_VARS *nv, float dt);   /* 0x419012 */
void __cdecl naboo_RotateTNodeX(hal_node *tn, hob_tnode *node, float angle);   /* 0x41941f */
void __cdecl naboo_FireLaser(NABOO_VARS *nv, uint gun, hal_vec3 *pos);   /* 0x41957f */
void __cdecl naboo_UpdateWeapons(NABOO_VARS *nv, float dt);   /* 0x419755 */
int __cdecl naboo_Handler(message_obj *obj, ushort msg, void *data);   /* 0x419a46 */
void __cdecl throttle_SetConstants(float min_speed, float mid_speed, float max_speed, float dist_rate, float decel, float accel, player_craft *cv);   /* 0x419f00 */
void __cdecl throttle_Update(float *target_speed, float *cam_dist, bool braking, float dt);   /* 0x419fb3 */
int __cdecl throttle_GetDirection(void);   /* 0x41a148 */
void __cdecl throttle_UpdateFeedback(float target_speed, float speed, float speed_scale, bool allow_speed_fx, bool force_max_spring);   /* 0x41a183 */
void __cdecl speeder_InitVars(SPEEDER_VARS *sv, int player, ushort flags);   /* 0x41a4b0 */
void __cdecl speeder_Update(SPEEDER_VARS *sv, float dt);   /* 0x41a9c4 */
void __cdecl speeder_RotateMatrixX(hal_matrix *m, hob_tnode *node, float angle);   /* 0x41b57b */
void __cdecl speeder_FireLasers(SPEEDER_VARS *sv, player_craft *cv, float fire_delay);   /* 0x41b6cf */
void __cdecl speeder_AimShot(SPEEDER_VARS *sv, obj_common *shot);   /* 0x41b90a */
void __cdecl speeder_UpdateWeapons(SPEEDER_VARS *sv, float dt);   /* 0x41ba07 */
int __cdecl speeder_Handler(message_obj *obj, ushort msg, void *data);   /* 0x41c0b8 */
void __cdecl speeder_EndTow(void);   /* 0x41c71d */
void __cdecl t16_InitVars(T16_VARS *tv, int player, ushort flags);   /* 0x41c780 */
void __cdecl t16_Update(T16_VARS *tv, float dt);   /* 0x41ca09 */
void __cdecl t16_FireLaser(T16_VARS *tv, uint gun);   /* 0x41ce38 */
void __cdecl t16_UpdateWeapons(T16_VARS *tv, float dt);   /* 0x41cf00 */
int __cdecl t16_Handler(message_obj *obj, ushort msg, void *data);   /* 0x41d0a8 */
void __cdecl towcable_Init(void);   /* 0x41d560 */
void __cdecl towcable_Reset(void);   /* 0x41d61f */
void __cdecl towcable_Start(obj_common *launch, hal_vec3 *target, byte *out);   /* 0x41d634 */
int __cdecl towcable_GetCableId(void);   /* 0x41d6b6 */
void __cdecl towcable_Update(hal_vec3 *pos, obj_common *points, float dt);   /* 0x41d6c0 */
void __cdecl towcable_SetSegmentMatrix(tc_cable *tc, tc_segment *seg, hal_vec3 *dir, float len, hal_vec3 *pos);   /* 0x41df87 */
void __cdecl towcable_UpdateEndPos(tc_cable *tc);   /* 0x41e03b */
bool __cdecl towcable_CheckTarget(hal_vec3 *pos, hal_vec3 *target, float dt);   /* 0x41e127 */
void __cdecl towcable_Draw(DRAW_MSG *draw);   /* 0x41e12e */
void __cdecl towcable_Drop(void);   /* 0x41e2c3 */
void __cdecl towcable_Release(void);   /* 0x41e2ee */
void __cdecl towcable_EndCable(int cable_id);   /* 0x41e319 */
bool __cdecl towcable_IsFree(void);   /* 0x41e33c */
bool __cdecl towcable_CheckWrap(hal_vec3 *pos, byte *state, obj_common *points, float range, byte *laps);   /* 0x41e377 */
void __cdecl towcable_Free(void);   /* 0x41e5f0 */
void __cdecl trails_Clear(uchar tn);   /* 0x41e640 */
void __cdecl trails_Stop(uchar tn);   /* 0x41e749 */
void __cdecl trails_Reset(uchar tn);   /* 0x41e852 */
void __cdecl trails_ResetLength(player_craft *cv);   /* 0x41e8c9 */
void __cdecl trails_Init(player_craft *craft, uchar tn, trail_desc *desc);   /* 0x41e8e7 */
void __cdecl trails_InitLength(player_craft *cv);   /* 0x41ea5a */
void __cdecl trails_Free(uchar tn);   /* 0x41ee5a */
void __cdecl trails_SetMode(uchar tn, uchar mode, float timer);   /* 0x41eeb3 */
uchar __cdecl trails_GetPrevMode(uchar tn);   /* 0x41eee1 */
float __cdecl trails_GetTimer(uchar tn);   /* 0x41eef7 */
void __cdecl trails_Update(uchar tn, float dt);   /* 0x41ef0d */
void __cdecl trails_UpdateLength(player_craft *cv, float dt);   /* 0x41f617 */
void __cdecl vwing_InitVars(VWING_VARS *vv, int player, ushort flags);   /* 0x41f990 */
void __cdecl vwing_Update(VWING_VARS *vv, float dt);   /* 0x41fcae */
void __cdecl vwing_RotateTNodeX(hal_node *tn, hob_tnode *node, float angle);   /* 0x420473 */
void __cdecl vwing_FireLaser(VWING_VARS *vv, uint gun, float roll, bool light, hal_vec3 *pos);   /* 0x4205d3 */
void __cdecl vwing_UpdateWeapons(VWING_VARS *vv, float dt);   /* 0x42085b */
void __cdecl vwing_CoolLasers(VWING_VARS *vv, float dt);   /* 0x420d39 */
int __cdecl vwing_Handler(message_obj *obj, ushort msg, void *data);   /* 0x420d83 */
uchar __cdecl weapons2_InitSlot(uchar slot, uchar type, uchar ammo, bool upgraded);   /* 0x4212a0 */
void __cdecl weapons2_ResetSlot(WEAPONS2_VARS *l);   /* 0x4215a3 */
uchar __cdecl weapons2_InitPlayerSlot(uchar slot);   /* 0x42165b */
void __cdecl weapons2_Stop(void);   /* 0x42171b */
void __cdecl weapons2_Reset(void);   /* 0x421821 */
void __cdecl weapons2_RestoreAmmo(void);   /* 0x421865 */
bool __cdecl weapons2_UpdateFire(uchar slot, float dt, obj_common *common, object_inst *inst, uchar pressed, ushort *target, ushort owner);   /* 0x4218b4 */
ushort __cdecl weapons2_FindLockTarget(obj_common *from, ushort current, hal_vec3 *pos, WEAPONS2_VARS *w2, byte *group, float dt);   /* 0x42268f */
bool __cdecl weapons2_FindGroundAimPoint(hal_vec3 *pos, obj_common *common, object_inst *inst);   /* 0x42292c */
void __cdecl weapons2_Draw(uchar slot, DRAW_MSG *draw, obj_common *common);   /* 0x422ac6 */
void __cdecl weapons2_SetMarkerColor(uchar *color, uchar timer, bool enabled, bool active, bool armed, float fade);   /* 0x423a32 */
void __cdecl weapons2_Free(void);   /* 0x423b20 */
void __cdecl weapons2_Fire(uchar slot, ushort owner, obj_common *common, object_inst *inst, int type, int index, ushort target);   /* 0x423bf6 */
bool __cdecl weapons2_GetGroundAimPoint(hal_vec3 *pos);   /* 0x42437b */
bool __cdecl weapons2_IsGroundAimActive(void);   /* 0x4243c7 */
uchar __cdecl weapons2_GetAmmo(void);   /* 0x4243fa */
bool __cdecl xwing_AreWingsOpen(byte player);   /* 0x424410 */
void __cdecl xwing_InitVars(XWING_VARS *xv, int player, ushort flags);   /* 0x42445a */
void __cdecl xwing_Update(XWING_VARS *xv, float dt);   /* 0x4247e1 */
void __cdecl xwing_FireLaser(XWING_VARS *xv, uint gun, hal_vec3 *pos);   /* 0x424f84 */
void __cdecl xwing_UpdateWeapons(XWING_VARS *xv, float dt);   /* 0x425170 */
int __cdecl xwing_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4255c7 */
void __cdecl ywing_InitVars(YWING_VARS *yv, int player, ushort flags);   /* 0x425a80 */
void __cdecl ywing_Update(YWING_VARS *yv, float dt);   /* 0x425d50 */
void __cdecl ywing_FireLaser(YWING_VARS *yv, uint gun, hal_vec3 *pos);   /* 0x426055 */
void __cdecl ywing_AimGun(player_craft *cv, YWING_VARS *yv, float dt);   /* 0x426126 */
void __cdecl ywing_RotateTNodeXY(hal_node *tn, hob_tnode *node, float yaw, float pitch);   /* 0x4263a1 */
void __cdecl ywing_UpdateWeapons(YWING_VARS *yv, float dt);   /* 0x42650d */
int __cdecl ywing_Handler(message_obj *obj, ushort msg, void *data);   /* 0x42685f */
void __cdecl screenshot_SaveBMP(char *prefix);   /* 0x426d20 */
void __cdecl screenshot_PrintMemoryStatus(void);   /* 0x427007 */
backdrop * __cdecl backdrop_LoadJpeg(char *name, ushort format, short tile_width, short tile_height, uint flags, int thread_id);   /* 0x427070 */
void __cdecl backdrop_ReloadJpeg(backdrop *b, char *name, int thread_id);   /* 0x42719f */
void __cdecl backdrop_BeginJpegLoad(backdrop *b, backdrop_reader *r, char *name, int thread_id);   /* 0x4271e9 */
void __cdecl backdrop_LoadJpegTiles(backdrop *b, backdrop_reader *r, ushort num_tiles);   /* 0x427766 */
void __cdecl backdrop_EndJpegLoad(backdrop *b, backdrop_reader *r);   /* 0x4278e5 */
backdrop * __cdecl backdrop_Create(ushort format, ushort tile_width, ushort tile_height, uint flags);   /* 0x42792d */
backdrop * __cdecl backdrop_CreateCompatible(backdrop *src, ushort width, ushort height, uint flags, ushort field_34, ushort field_36);   /* 0x4279f6 */
void __cdecl backdrop_CopyTiles(backdrop *dst, backdrop *src, ushort first_tile);   /* 0x427c52 */
backdrop * __cdecl backdrop_Load(char *name, ushort tile_width, ushort tile_height, bool alpha);   /* 0x427cbc */
void __cdecl backdrop_Release(backdrop *b);   /* 0x42838d */
layer * __cdecl backdrop_GetLayer(backdrop *b);   /* 0x42839e */
void __cdecl backdrop_SetPos(backdrop *b, short x, short y);   /* 0x4283a9 */
char * __cdecl backdrop_GetAlphaName(char *src);   /* 0x4283d9 */
backdrop * __cdecl backdrop_CreateBox(short xsize, short ysize);   /* 0x42844c */
void __cdecl backdrop_CreateTheLayer(void);   /* 0x428840 */
void __cdecl backdrop_StartFade(layer_pool *pool, hal_view *view, float speed);   /* 0x428856 */
bool __cdecl backdrop_IsFading(void);   /* 0x42895a */
bool __cdecl backdrop_UpdateFade(layer_pool *pool, hal_view *view, float dt);   /* 0x42896b */
void __cdecl backdrop_EndFade(layer_pool *pool, hal_view *view);   /* 0x4289f1 */
float __cdecl backdrop_GetFadeRemaining(void);   /* 0x428a2c */
void __cdecl backdrop_Init(int count);   /* 0x428a6d */
void __cdecl backdrop_Exit(void);   /* 0x428a72 */
byte __cdecl backdrop_StartReload(backdrop *b, char *name);   /* 0x428a77 */
bool __cdecl backdrop_GetFinishedLoad(byte *id);   /* 0x428a94 */
void __cdecl backdrop_CreateShadowMats(float max_alpha);   /* 0x428aa1 */
void __cdecl backdrop_AddShadow(layer_pool *pool, backdrop *b, float size, uchar priority);   /* 0x428e4f */
void __cdecl backdrop_CreateShadow(layer_pool *pool, backdrop_shadow *info, layer *l, ushort width, ushort height, float size, uchar priority);   /* 0x428ea3 */
void __cdecl backdrop_UpdateShadow(layer_pool *vis_pool, layer_pool *pool, backdrop *b, float offset);   /* 0x428ff4 */
void __cdecl backdrop_UpdateShadowInfo(layer_pool *vis_pool, layer_pool *pool, backdrop_shadow *info, float offset);   /* 0x42901d */
byte __cdecl cheats_ApplyCode(char *code, byte mode, bool *saved);   /* 0x4291e0 */
int __cdecl GetNumCheats(void);   /* 0x429494 */
byte __cdecl cheats_FindCode(char *code);   /* 0x4294eb */
uint __cdecl cheats_CalcCodeCrc(uint *table, char *code, uint length);   /* 0x429549 */
uint * __cdecl cheats_CreateCodeTable(void);   /* 0x42959e */
bool __cdecl cheats_IsSaved(byte cheat);   /* 0x429642 */
void __cdecl cutscene_PlayEnding(uchar *medals, uchar controller);   /* 0x4296a0 */
void __cdecl cutscene_Play(ushort id, uchar kind, uchar controller);   /* 0x429778 */
hal_vec3 * __cdecl cutscene_GetCameraPos(void);   /* 0x42a0a8 */
bool __cdecl cutscene_Exists(uchar id, uchar kind);   /* 0x42a0b2 */
cutscene_data * __cdecl cutscene_Load(uchar id, uchar kind);   /* 0x42a133 */
void __cdecl cutscene_Unload(cutscene_data *cuts);   /* 0x42a460 */
void __cdecl cutscene_SetupLevel(int id, uchar kind);   /* 0x42a465 */
void __cdecl cutscene_UnloadLevel(void);   /* 0x42a719 */
void __cdecl cutscene_BeginFrame(hal_view *view, hal_matrix *);   /* 0x42a728 */
void __cdecl cutscene_DrawObjects(hal_view *view, uchar id);   /* 0x42a891 */
void __cdecl cutscene_DrawFrame(hal_view *view, uchar id);   /* 0x42a96d */
hal_vec3 * __cdecl cutscene_UpdateCamera(hal_view *view, cutscene_data *cuts, uchar, hal_matrix *matrix, float t);   /* 0x42abe1 */
void __cdecl cutscene_EvalTrack(cutscene_key *keys, float *out, float t, float rate, bool smooth);   /* 0x42aed3 */
ushort __cdecl cutscene_EvalLinear(cutscene_key *keys, float *out, float t);   /* 0x42b12f */
void __cdecl cutscene_SpawnObjectsFromList(cutscene_data *cuts, uchar id, bool create);   /* 0x42b1c2 */
bool __cdecl cutscene_BytesDiffer(char *a, char *b, uint n);   /* 0x42bc9e */
void __cdecl cutscene_UpdateObjects(hal_view *view, cutscene_data *cuts, float t, float dt);   /* 0x42bcf4 */
hal_vec3 * __cdecl cutscene_ComputeObjectMatrix(cutscene_data *cuts, uchar index, hal_matrix *matrix, float t);   /* 0x42c402 */
void __cdecl cutscene_AttachNode(hal_node *node, hal_node *parent);   /* 0x42c8b3 */
void __cdecl cutscene_DetachNode(hal_node **list, hal_node *node);   /* 0x42c917 */
uchar __cdecl cutscene_RunEvents(cutscene_data *cuts, uint frame, uchar, float t, bool silent);   /* 0x42ca35 */
uint __cdecl cutscene_GetGroup(uint song);   /* 0x42d55f */
void __cdecl cutscene_LoadSongs(cutscene_data *cuts);   /* 0x42d5f0 */
void __cdecl cutscene_UpdateWorldMatrices(cutscene_data *cuts);   /* 0x42d8d6 */
void __cdecl cutscene_SortEvents(cutscene_data *cuts);   /* 0x42db0a */
void __cdecl cutscene_InitSceneForMission(hal_view *view, uchar id, uchar kind);   /* 0x42dbf1 */
void __cdecl cutscene_ExitSceneForMission(void);   /* 0x42ddf2 */
void __cdecl cutscene_StartSounds(cutscene_data *cuts, hal_matrix *);   /* 0x42de1f */
void __cdecl cutscene_UpdateSounds(cutscene_data *cuts, hal_matrix *, float dt);   /* 0x42e358 */
void __cdecl cutscene_ResetWingRotations(void);   /* 0x42e6a9 */
void __cdecl cutscene_StartWingRotation(ushort obj, float angle, float start, float end);   /* 0x42e702 */
void __cdecl cutscene_SetWingRotations(void);   /* 0x42e792 */
void __cdecl cutscene_UpdateWingRotations(float t);   /* 0x42e915 */
void __cdecl cutscene_ApplyWingRotation(hal_node *wing_a, hal_node *wing_b, hob_tnode *tnode_a, hob_tnode *tnode_b, float angle);   /* 0x42eabf */
bool __cdecl cutscene_HasPoint(object_inst *inst, char *name, int index);   /* 0x42ecbb */
void __cdecl cutscene_DeleteNodeObjects(int node);   /* 0x42ed6e */
bool __cdecl cutscene_GetDestroyedModel(char *name, char *dst_name, hal_vec3 *pos, uchar variant);   /* 0x42edb4 */
void __cdecl cutscene_LoadYwing(uchar id, uchar kind);   /* 0x42f033 */
void __cdecl cutscene_UpdateYwing(hal_vec3 *camera_pos, hal_quat *rotation);   /* 0x42f09f */
void __cdecl cutscene_TriggerEffect(cutscene_event *ev);   /* 0x42f171 */
message_obj * __cdecl cutscene_FindNodeObject(char *name, int node, ushort *id);   /* 0x42fe81 */
void __cdecl cutscene_ClearEffects(void);   /* 0x42ff1a */
void __cdecl cutscene_AddEffect(cutscene_effect *effect);   /* 0x42ff4b */
void __cdecl cutscene_UpdateEffects(hal_view *view, float dt);   /* 0x42ff98 */
void __cdecl cutscene_CreateFireColors(void);   /* 0x430780 */
void __cdecl cutscene_CreateEmitter(uchar id, uchar kind, hal_vec3 *pos, hal_vec3 *dir);   /* 0x430956 */
void __cdecl cutscene_UpdateEmitters(cutscene_data *cuts, float dt);   /* 0x43110f */
void __cdecl cutscene_DeleteEmitter(uchar id);   /* 0x431201 */
void __cdecl cutscene_ProcessActions(cutscene_data *cuts, uchar craft);   /* 0x4312ae */
float __cdecl cutscene_UpdateLogos(uint frame);   /* 0x43154a */
void __cdecl cutscene_UpdateEnding(uint frame, float dt);   /* 0x4318a5 */
float __cdecl cutscene_GetFrameTime(void);   /* 0x431c20 */
void __cdecl cutscene_SetEnvMapCoords(hal_mesh *mesh, hal_matrix *matrix, hal_vec3 *eye, float scale);   /* 0x431cbb */
backdrop * __cdecl cutscene_LoadBackdrop(char *name, ushort tile_width, ushort tile_height, bool alpha);   /* 0x431f8f */
layer * __cdecl cutscene_GetBackdropLayer(backdrop *b);   /* 0x43266f */
void __cdecl cutscene_StartFade(layer_pool *pool, hal_view *view, float speed);   /* 0x43267a */
backdrop * __cdecl cutscene_CreateBox(short xsize, short ysize);   /* 0x432753 */
bool __cdecl cutscene_IsFading(void);   /* 0x432b46 */
bool __cdecl cutscene_UpdateFade(layer_pool *pool, hal_view *view, float dt);   /* 0x432b57 */
void __cdecl cutscene_EndFade(layer_pool *pool, hal_view *view);   /* 0x432bdd */
float __cdecl cutscene_GetFadeFactor(void);   /* 0x432c0a */
char * __cdecl cutscene_GetObjectModelName(uchar type);   /* 0x432c4b */
void __cdecl fonts_Init(void);   /* 0x432d40 */
uchar * __cdecl fonts_GetMapping(uchar font_id);   /* 0x432e3a */
void __cdecl fonts_LoadFont(layer_pool *pool, ushort font_id, ushort num_layers, ushort max_len);   /* 0x432e5a */
void __cdecl fonts_CreateMapping(uchar font_id);   /* 0x4338d7 */
void __cdecl fonts_LoadFX(bool alpha_only);   /* 0x4339a3 */
void __cdecl fonts_UnloadFont(ushort font_id);   /* 0x433c1b */
void __cdecl fonts_SetLayerColor(ushort font_id, ushort layer_num, uchar *rgb);   /* 0x433c82 */
void __cdecl fonts_SetLayerAlpha(ushort font_id, ushort layer_num, uchar alpha);   /* 0x433d0e */
float __cdecl fonts_SetLayerScale(ushort font_id, ushort layer_num, float scale);   /* 0x434073 */
layer * __cdecl fonts_GetLayer(ushort font_id, ushort layer_num);   /* 0x434254 */
void __cdecl fonts_AddLayersToPool(ushort font_id, uchar priority);   /* 0x43429a */
layer * __cdecl fonts_Print(ushort font_id, char *text, ushort layer_num, short x, short y);   /* 0x43432a */
void __cdecl fonts_LayoutText(ushort font_id, layer *l, uint max_len, char *text, short x, short y);   /* 0x434518 */
short __cdecl fonts_GetLineIndent(short y);   /* 0x434ad4 */
void __cdecl fonts_SetFormat(uchar flags, short align_width, short wrap_width);   /* 0x434b08 */
fonts_fade * __cdecl fonts_CreateFade(ushort font_id, char *text, uchar speed, ushort layer_num, short x, short y);   /* 0x434b2b */
int __cdecl fonts_SetFadeText(fonts_fade *fi, char *text);   /* 0x434c53 */
layer * __cdecl fonts_GetFadeLayer(fonts_fade *fi);   /* 0x434d59 */
layer * __cdecl fonts_GetFadeOldLayer(fonts_fade *fi);   /* 0x434d81 */
void __cdecl fonts_UpdateFade(fonts_fade *fi, float opacity, float dt);   /* 0x434db0 */
bool __cdecl fonts_IsFading(fonts_fade *fi);   /* 0x434efb */
fonts_glow * __cdecl fonts_CreateGlow(ushort font_id, uchar rate, ushort layer_num, short x, short y, uchar alpha, float scale);   /* 0x434f0d */
void __cdecl fonts_StartGlow(fonts_glow *gl, char *text, uchar glow_len);   /* 0x43510b */
uchar __cdecl fonts_UpdateGlow(fonts_glow *gl, float dt);   /* 0x4351ef */
bool __cdecl fonts_IsGlowIdle(fonts_glow *gl);   /* 0x435c51 */
layer * __cdecl fonts_GetGlowLayer(fonts_glow *gl);   /* 0x435c8a */
fonts_block * __cdecl fonts_GetGlowBlock(fonts_glow *gl);   /* 0x435c92 */
void __cdecl fonts_EraseGlow(fonts_glow *gl);   /* 0x435ca0 */
fonts_block * __cdecl fonts_CreateBlock(short xsize, short ysize);   /* 0x435cd2 */
ushort __cdecl fonts_GetSolidMaterial(ushort font_id, char c);   /* 0x435f43 */
ushort __cdecl fonts_GetAlphaMaterial(ushort font_id, char c);   /* 0x435fe9 */
short __cdecl fonts_GetCharWidth(ushort font_id, char c);   /* 0x4360dc */
short __cdecl fonts_GetHeight(ushort font_id);   /* 0x436182 */
short __cdecl fonts_GetMaterialWidth(ushort font_id, ushort material);   /* 0x4361c8 */
void __cdecl fonts_SetIndentCallback(fonts_indent_fn callback);   /* 0x436309 */
void __cdecl fonts_SetTabStops(ushort font_id, ushort *tab_stops, uchar num_tab_stops);   /* 0x436316 */
void __cdecl fonts_ClearTabStops(ushort font_id);   /* 0x436370 */
short __cdecl fonts_GetTextHeight(ushort font_id, ushort layer_num);   /* 0x4363c8 */
short __cdecl fonts_GetLineHeight(ushort font_id);   /* 0x43646e */
void __cdecl fonts_SetAlphaMode(ushort font_id, bool use_alpha);   /* 0x4364c1 */
jpeg_decoder * __cdecl jpeg_Open(char *name, jpeg_dec_params *params, uchar *error, int thread_id);   /* 0x436520 */
uchar __cdecl jpeg_SetParams(jpeg_decoder *d, jpeg_dec_params *params);   /* 0x4368ed */
void __cdecl jpeg_Close(jpeg_decoder *d);   /* 0x436b08 */
uchar __cdecl jpeg_ReadAPP0(jpeg_decoder *d);   /* 0x436caa */
uchar __cdecl jpeg_ReadSOF(jpeg_decoder *d);   /* 0x436e6c */
uchar __cdecl jpeg_ReadDQT(jpeg_decoder *d);   /* 0x43729f */
uchar __cdecl jpeg_ReadDHT(jpeg_decoder *d);   /* 0x43747e */
uchar __cdecl jpeg_ReadSOS(jpeg_decoder *d);   /* 0x4376af */
void __cdecl jpeg_AllocBlocks(jpeg_decoder *d);   /* 0x437a6d */
void __cdecl jpeg_PrepareRangeLimitTab(jpeg_decoder *d);   /* 0x437aec */
uchar __cdecl jpeg_PrepareMcuTable(jpeg_decoder *d);   /* 0x437c62 */
uchar __cdecl jpeg_BuildHuffSizes(jpeg_decoder *d, uchar tbl, uchar *bits);   /* 0x437e28 */
uchar __cdecl jpeg_BuildHuffCodes(jpeg_decoder *d, uchar tbl);   /* 0x437f83 */
uchar __cdecl jpeg_BuildHuffDecodeTab(jpeg_decoder *d, uchar tbl);   /* 0x438136 */
void __cdecl jpeg_BuildColorTabs(jpeg_decoder *d);   /* 0x438253 */
bool __cdecl jpeg_DecodeTile(jpeg_decoder *d, uchar *dst);   /* 0x43840b */
bool __cdecl jpeg_DecodeMcuRow(jpeg_decoder *d);   /* 0x43981b */
void __cdecl jpeg_InverseDCT(jpeg_decoder *d, byte, short *block, int x, int y);   /* 0x439a27 */
void __cdecl jpeg_DecodeBlock(jpeg_decoder *d, byte, short *block);   /* 0x43a132 */
int __cdecl jpeg_GetBits(jpeg_decoder *d, byte count);   /* 0x43a2ff */
int __cdecl jpeg_GetBit(jpeg_decoder *d);   /* 0x43a39a */
int __cdecl jpeg_DecodeHuffSymbol(jpeg_decoder *d, uchar table);   /* 0x43a473 */
layer_pool * __cdecl layer_util_CreatePool(ushort num_layers);   /* 0x43a5b0 */
void __cdecl layer_util_DestroyPool(layer_pool *pool);   /* 0x43a64c */
void __cdecl layer_util_AddLayer(layer_pool *pool, layer *l, uchar priority);   /* 0x43a665 */
void __cdecl layer_util_RemoveLayer(layer_pool *pool, layer *l);   /* 0x43a806 */
void __cdecl layer_util_SetLayerVisible(layer_pool *pool, layer *l, uchar visible);   /* 0x43a922 */
uchar __cdecl layer_util_IsLayerVisible(layer_pool *pool, layer *l);   /* 0x43a97d */
void __cdecl layer_util_SetLayerPriority(layer_pool *pool, layer *l, uchar priority);   /* 0x43a9d7 */
layer * __cdecl layer_util_LinkVisibleLayers(layer_pool *pool);   /* 0x43aa6f */
void __cdecl load_save_Init(void);   /* 0x43ac40 */
void __cdecl load_save_NewGame(char *player_name, uchar slot_id);   /* 0x43ad75 */
void __cdecl load_save_ResetLives(void);   /* 0x43ae82 */
void __cdecl load_save_LoadGame(uchar slot_id);   /* 0x43aeb8 */
void __cdecl load_save_ResetLevelState(void);   /* 0x43afed */
saved_game * __cdecl load_save_SaveGame(uchar slot_id);   /* 0x43b062 */
uchar __cdecl load_save_GetUsedSlots(void);   /* 0x43b131 */
uchar __cdecl load_save_GetCurrentSlot(void);   /* 0x43b13b */
saved_game * __cdecl load_save_GetSavedGame(uchar slot_id);   /* 0x43b145 */
void __cdecl load_save_SetSavedGame(saved_game *game, uchar slot_id);   /* 0x43b1c3 */
void __cdecl load_save_EraseGame(uchar slot_id);   /* 0x43b285 */
void __cdecl load_save_UnpackMedals(saved_game *game, uchar *medals);   /* 0x43b2f2 */
void __cdecl load_save_PackMedals(saved_game *game, uchar *medals);   /* 0x43b355 */
void __cdecl load_save_ResetHighScores(void);   /* 0x43b403 */
void __cdecl load_save_FlushSavedData(void);   /* 0x43b47d */
void __cdecl FUN_0043b482(int unused);   /* 0x43b482 */
void __cdecl FUN_0043b48e(void);   /* 0x43b48e */
high_score * __cdecl load_save_GetHighScores(void);   /* 0x43b49d */
uchar __cdecl load_save_FindFreeSlotId(void);   /* 0x43b4a7 */
void __cdecl load_save_UpdateHighScores(uchar level);   /* 0x43b55f */
int __cdecl load_save_GetMedalScore(uchar index);   /* 0x43b820 */
void __cdecl load_save_SetHighScore(uchar index, ushort medals, uchar level);   /* 0x43b88d */
void __cdecl load_save_LoadSettings(void);   /* 0x43b8fb */
void __cdecl load_save_SaveSettings(void);   /* 0x43baa8 */
void __cdecl load_save_ResetOptions(void);   /* 0x43bbbe */
void __cdecl load_save_ResetAudioOptions(void);   /* 0x43bc1f */
bool __cdecl load_save_GetCutsceneSeen(uchar id);   /* 0x43bc6f */
void __cdecl load_save_SetCutsceneSeen(uchar id);   /* 0x43bcaa */
void __cdecl load_save_ApplyAudioSettings(void);   /* 0x43bd11 */
void __cdecl load_save_ResetGameState(void);   /* 0x43bde8 */
void __cdecl load_save_ResetAll(void);   /* 0x43be3b */
void __cdecl load_save_ResetSavedData(void);   /* 0x43be4f */
uchar __cdecl load_save_GetWeaponAmmo(uchar craft, uchar weapon);   /* 0x43be72 */
void __cdecl load_save_SetLevelUpgrades(void);   /* 0x43bf08 */
void __cdecl load_save_RestoreUpgrades(void);   /* 0x43bf1c */
void __cdecl load_save_AwardLevelUpgrade(uchar level);   /* 0x43bf5a */
char * __cdecl load_save_GetUpgradeText(uchar level);   /* 0x43bf96 */
bool __cdecl load_save_IsPAL(void);   /* 0x43c1c2 */
void __cdecl load_save_AdvanceDemo(void);   /* 0x43c1d9 */
void __cdecl main_frontend_Run(game_state *game, uchar screen, int mode);   /* 0x43c230 */
bool __cdecl main_frontend_SelectLevel(game_state *game, int player);   /* 0x43c97e */
bool __cdecl main_frontend_SelectCraft(game_state *game, uchar player, int level);   /* 0x43cab5 */
uchar __cdecl main_frontend_Choose(uchar menu, char *title);   /* 0x43cb2d */
uint __cdecl main_frontend_GetUnlockedCraftMask(uint level);   /* 0x43cec8 */
uint __cdecl main_frontend_GetLevelCraftMask(int level);   /* 0x43d04a */
uchar __cdecl main_frontend_GetLevelCrawl(uchar level);   /* 0x43d15c */
uchar __cdecl main_frontend_GetCraftWeapon(uchar level, uchar craft, uchar player);   /* 0x43d1bd */
byte __cdecl main_frontend_GetLastBio(uchar max_level);   /* 0x43d2e0 */
void __cdecl main_frontend_AwardMedalBonuses(uchar *medals);   /* 0x43d2f8 */
int __cdecl main_frontend_GetLevelRow(uchar level);   /* 0x43d4f4 */
float __cdecl main_frontend_GetFrameTime(void);   /* 0x43d4fb */
void __cdecl math_utility_PlaceOnSplineStart(hal_spline *spline, hal_vec3 *offset, hal_vec3 *pos);   /* 0x43d5b0 */
void __cdecl math_utility_PlaceOnSplineUpright(hal_spline *spline, hal_vec3 *offset, hal_vec3 *pos, hal_vec3 *rot, float t);   /* 0x43d5f5 */
float __cdecl math_utility_Bank(float last, float change);   /* not in the original */
void __cdecl math_utility_PlaceOnSpline(hal_spline *spline, hal_vec3 *offset, hal_vec3 *pos, hal_vec3 *rot, float bank, float unused, float t);   /* 0x43d62a */
float __cdecl math_utility_EaseInOut(float t);   /* 0x43d9c4 */
bool __cdecl math_utility_IsBoxVisible(hal_view *view, hal_matrix *m, hal_vec3 *min, hal_vec3 *max, bool edges_only, char *name);   /* 0x43da43 */
void __cdecl math_utility_LerpVec(hal_vec3 *dst, hal_vec3 *from, hal_vec3 *to, float t);   /* 0x43e04e */
void __cdecl medals_LoadRequirements(void);   /* 0x43e0f0 */
medal_requirements * __cdecl medals_GetRequirements(uchar level, uchar medal_type);   /* 0x43e124 */
byte __cdecl medals_GetAccuracy(level_stats *stats);   /* 0x43e1ed */
uchar __cdecl medals_GetMedal(uchar level, level_stats *stats);   /* 0x43e22d */
byte __cdecl medals_CheckRequirements(medal_requirements *req, level_stats *stats);   /* 0x43e29f */
uchar __cdecl medals_GetRank(uchar *level_medals);   /* 0x43e346 */
void __cdecl buttons_Reset(void);   /* 0x43e3d0 */
bool __cdecl buttons_IsControllerPresent(uchar controller);   /* 0x43e41d */
void __cdecl buttons_Poll(void);   /* 0x43e424 */
uint __cdecl buttons_GetPressed(uchar controller);   /* 0x43e4be */
uint __cdecl buttons_GetCurrent(uchar controller);   /* 0x43e4d2 */
void __cdecl buttons_ClearPressed(uchar controller, uint buttons);   /* 0x43e500 */
void __cdecl buttons_WaitRelease(uchar controller);   /* 0x43e52a */
float __cdecl buttons_GetAxisX(uchar controller);   /* 0x43e54b */
float __cdecl buttons_GetAxisY(uchar controller);   /* 0x43e579 */
uint __cdecl buttons_ReadDevices(uchar controller);   /* 0x43e5a7 */
float __cdecl buttons_ReadAxisX(uchar controller);   /* 0x43e932 */
float __cdecl buttons_ReadAxisY(uchar controller);   /* 0x43e969 */
speech_queue * __cdecl queue_Create(ushort *ids, float delay, uchar volume);   /* 0x43e9a0 */
bool __cdecl queue_Update(speech_queue *q, float dt);   /* 0x43ea9e */
void __cdecl queue_Stop(speech_queue *q);   /* 0x43ec20 */
void __cdecl scroller_Run(uchar player, uchar crawl);   /* 0x43ec30 */
void __cdecl scroller_Init(void);   /* 0x43f809 */
void __cdecl scroller_Exit(void);   /* 0x43f8ef */
hal_matrix * __cdecl scroller_SetCamera(float y);   /* 0x43f921 */
float __cdecl scroller_BuildText(uchar crawl, hal_node *node);   /* 0x43f965; custom storage [['stack:0x4'], ['stack:0x8']]: __cdecl here */
void __cdecl scroller_InitLetter(scroller_letter *letter, ushort material, float x, float y, float width, float height, hal_vec3 *verts, ushort first_vert, hal_rgba *color);   /* 0x440135 */
void __cdecl scroller_UncacheText(hal_node *node);   /* 0x4402cb */
void __cdecl scroller_FreeText(hal_node *node);   /* 0x4402f4 */
void __cdecl scroller_AddLetter(scroller_row *row, scroller_letter *letter);   /* 0x440346 */
void __cdecl scroller_AddRow(hal_node *node, scroller_row *row);   /* 0x44038e */
void __cdecl scroller_InitSound(uchar crawl);   /* 0x4403d6 */
void __cdecl scroller_UpdateSound(float dt, float y, uchar crawl);   /* 0x44089d */
void __cdecl scroller_ExitSound(uchar crawl);   /* 0x440b36 */
void __cdecl scroller_LoadModels(uchar crawl);   /* 0x440b40 */
void __cdecl scroller_FreeModels(uchar crawl);   /* 0x44112f */
void __cdecl scroller_SelectPostCrawlCraft(uchar crawl);   /* 0x4411cf */
char * __cdecl select_craft_GetModelName(char *name);   /* 0x441360 */
void __cdecl select_craft_InitHangar(uchar player, uchar craft, uint craft_mask, uchar level);   /* 0x4413d5 */
void __cdecl select_craft_AddObject(ushort *id, char *name, ushort flags);   /* 0x443015 */
int __cdecl select_craft_RunHangarFrame(uchar level);   /* 0x443070 */
void __cdecl select_craft_DrawObject(ushort id);   /* 0x44341d */
void __cdecl select_craft_ExitHangar(void);   /* 0x4435e3 */
void __cdecl select_craft_UpdateShadows(void);   /* 0x443637 */
void __cdecl select_craft_UpdateHangar(uchar level);   /* 0x443b88 */
void __cdecl select_craft_UpdateObjects(void);   /* 0x44624c */
void __cdecl select_craft_LoadShadows(void);   /* 0x446b6d */
void __cdecl select_craft_InitShadow(hangar_shadow *s, ushort material, uchar *color);   /* 0x446c2d */
void __cdecl select_craft_SetShadowAlpha(hal_prim_group *group, int alpha);   /* 0x446f39 */
void __cdecl select_craft_UpdateSpeech(void);   /* 0x446f7d */
void __cdecl select_craft_StartCameraMove(hal_vec3 *eye, hal_vec3 *target);   /* 0x4470b1 */
bool __cdecl select_craft_MoveCamera(hal_vec3 *eye, hal_vec3 *target, float dt);   /* 0x447102 */
void __cdecl select_craft_CreateWeaponText(uchar level, uchar craft);   /* 0x44720a */
void __cdecl select_craft_UpdateWeaponText(uchar level, uchar craft, float dt);   /* 0x447268 */
char * __cdecl select_craft_GetWeaponText(uchar level, uchar craft);   /* 0x4472c4 */
void __cdecl select_craft_SetWingAngle(hal_node *wing_a, hal_node *wing_b, hob_tnode *tmpl_a, hob_tnode *tmpl_b, float angle);   /* 0x447483 */
void __cdecl select_level_InitBridge(int player, uint level_bit, uint level_mask);   /* 0x447680 */
int __cdecl select_level_RunBridgeFrame(void);   /* 0x447f9f */
void __cdecl select_level_ExitBridge(void);   /* 0x44828a */
void __cdecl select_level_HandleInput(void);   /* 0x4482c6 */
void __cdecl select_level_UpdateBeams(void);   /* 0x448cbb */
void __cdecl select_level_HandleCancel(void);   /* 0x44923e */
void __cdecl select_level_StartExit(void);   /* 0x449399 */
void __cdecl select_level_UpdateHologramFade(void);   /* 0x44944a */
void __cdecl select_level_UpdateHologram(float dt);   /* 0x44953f */
void __cdecl select_level_InitBeams(void);   /* 0x449d5d */
void __cdecl select_level_LoadShipImages(layer_pool *pool);   /* 0x44a0e4 */
void __cdecl select_level_ShowCraftIcons(layer_pool *pool, byte level);   /* 0x44a2f2 */
void __cdecl select_level_UpdateSpeech(float dt);   /* 0x44a4c7 */
void __cdecl select_level_PrintLoadout(byte level, int unused);   /* 0x44a4fc */
void __cdecl select_level_UpdateBriefing(float dt);   /* 0x44a6bc */
void __cdecl select_level_InitNameLayers(byte level);   /* 0x44a855 */
void __cdecl select_level_UpdateNameLayers(byte level, byte prev_level, float alpha);   /* 0x44a9aa */
void __cdecl title_RunMenu(uchar player, uchar flags);   /* 0x44aea0 */
void __cdecl title_PrintLogoMarks(title_menu *menu, float fade);   /* 0x44ebb1 */
void __cdecl title_InitLogo(void);   /* 0x44ed23 */
void __cdecl title_LoadSlots(void);   /* 0x44f0c8 */
void __cdecl title_InitSlots(void);   /* 0x44f317 */
void __cdecl title_SetSlotImage(uchar slot, char *image);   /* 0x44f472 */
void __cdecl title_UpdateSlots(uchar slot, char *image, float dt);   /* 0x44f489 */
void __cdecl title_SpinSlots(title_menu *menu, float dt);   /* 0x44f911 */
uchar __cdecl title_SetSlotEntries(title_menu *menu);   /* 0x44faaf */
void __cdecl title_PlaceSlots(float pos);   /* 0x44fb8c */
void __cdecl title_FadeSlots(float alpha, bool slots, bool text, bool current, bool current_only);   /* 0x44fda3 */
void __cdecl title_PrintMedals(uchar *medal_array);   /* 0x44fe79 */
void __cdecl title_SetMedalsAlpha(float alpha);   /* 0x45005a */
void __cdecl title_InitScreen(void);   /* 0x4500a3 */
void __cdecl title_ExitScreen(bool free_speech);   /* 0x45032d */
void __cdecl title_InitMenuSound(void);   /* 0x450348 */
void __cdecl title_DrawControllerModel(hal_view *view, float scale, float time, float wobble);   /* 0x4503e5 */
void __cdecl title_DrawSlotLogos(hal_view *view, float scale, float time);   /* 0x4505f2 */
title_menu * __cdecl title_SetupMenuData(uchar menu_id, uchar player, uchar flags);   /* 0x45085a */
void __cdecl title_PrintMenuEntries(title_menu *menu, uint mask, bool hide);   /* 0x451ee6 */
uchar __cdecl title_AddOptionEntries(uchar player, title_menu *menu, uchar menu_id, uchar first, uchar group);   /* 0x452006 */
void __cdecl title_ClearMenu(title_menu *menu);   /* 0x4521b7 */
void __cdecl title_UpdateMenu(title_menu *menu, float dt, float fade, bool set_alpha, bool slide);   /* 0x4521d2 */
void __cdecl title_SetMenuTitle(title_menu *menu, char *title);   /* 0x45286e */
void __cdecl title_UpdateMenuTitle(title_menu *menu, float dt);   /* 0x452895 */
void __cdecl title_AddConfirmEntries(title_menu *menu, uchar action, bool select_yes);   /* 0x452b04 */
title_menu * __cdecl title_PushConfirmMenu(title_menu *menu);   /* 0x452c01 */
void __cdecl title_ResetSelectGame(title_menu *menu);   /* 0x452cfd */
void __cdecl title_UpdateOptionEntries(title_menu *menu, uchar player);   /* 0x452db8 */
title_swap * __cdecl title_CreateSwap(void);   /* 0x452fa4 */
void __cdecl title_StartSwap(title_swap *swap, uint dir, backdrop *from, backdrop *to);   /* 0x452fe3 */
bool __cdecl title_UpdateSwap(title_swap *swap, float dt);   /* 0x453027 */
title_swap_tiles * __cdecl title_CreateSwapTiles(void);   /* 0x4533a8 */
void __cdecl title_BuildSwapTiles(title_swap *swap);   /* 0x453549 */
void * __cdecl title_CreateButtons(void);   /* 0x453d67 */
void __cdecl title_SetButtonLabels(void *buttons, uchar style);   /* 0x4542ea */
void __cdecl title_DrawButtons(hal_view *view, void *buttons, float alpha);   /* 0x454746 */
short __cdecl title_GetBioIndent(short y);   /* 0x4548e0 */
title_letters * __cdecl title_CreateLetters(void);   /* 0x454944 */
void __cdecl title_PlaceLetter(title_letters *tl, uchar letter, float scale);   /* 0x454d04 */
void __cdecl title_ResetLetters(title_letters *tl, float y, float tilt);   /* 0x454f5b */
uchar __cdecl title_UpdateLetters(hal_view *view, title_letters *tl, uchar player, float fade, float dt, bool input, ushort state, bool pulse);   /* 0x454f92 */
void __cdecl title_DrawPasscodeModel(hal_view *view, float fade);   /* 0x455693 */
void __cdecl title_FadeLetters(title_letters *tl, float alpha);   /* 0x455909 */
ushort __cdecl title_UpdateEraseGame(bool reset, ushort state, float dt, title_menu *menu, float fade, uchar player);   /* 0x455a08 */
void __cdecl title_EnterPasscode(char *code);   /* 0x455d62 */
title_hiscores * __cdecl title_InitHiScores(void);   /* 0x455dc8 */
void __cdecl title_UpdateHiScores(high_score *table, title_hiscores *h_state, uchar player, float dt, float fade, bool input);   /* 0x455dea */
void __cdecl title_CreateSlider(layer_pool *pool, uchar priority);   /* 0x456bf4 */
title_slider * __cdecl title_NewSlider(backdrop *, short x, short y);   /* 0x456c96 */
void __cdecl title_UpdateSlider(layer_pool *pool, float alpha, float y, uchar value);   /* 0x456dde */
void __cdecl title_PrintNoController(bool small);   /* 0x456ee0 */
void __cdecl title_RunTally(uchar player, level_stats *stats, uchar level, uchar mode);   /* 0x457046 */
void __cdecl title_DrawRebelLogo(hal_view *view, float scale, float time);   /* 0x4576e9 */
void __cdecl title_InitTallySound(void);   /* 0x4579a4 */
void __cdecl title_LoadMedal(hal_view *view);   /* 0x457a21 */
void __cdecl title_LoadRebelLogo(bool for_slots, bool reflect);   /* 0x457b6f */
void __cdecl title_DrawMedal(hal_view *view, float scale, float time, float wobble);   /* 0x457cfe */
void __cdecl title_SetMedalColors(object_inst *medal, uchar medal_type);   /* 0x45807e */
void __cdecl title_LoadTallyShadows(bool rebel);   /* 0x4581ae */
void __cdecl title_UpdateTallyShadow(float scale, bool rebel);   /* 0x4582db */
void __cdecl title_LoadTallyHeading(uchar mode);   /* 0x4583e4 */
uchar __cdecl title_SetupTally(level_stats *stats, uchar level, uchar mode);   /* 0x4586be */
void __cdecl title_SetTallyAlpha(float alpha, float dt);   /* 0x459403 */
void __cdecl title_RunCredits(uchar player);   /* 0x459483 */
void __cdecl title_InitCredits(void);   /* 0x4598d2 */
void __cdecl title_InitCreditsSound(void);   /* 0x45998c */
title_credits * __cdecl title_CreateCredits(void);   /* 0x459a29 */
void __cdecl title_UpdateCredits(title_credits *c, float fade, float dt);   /* 0x459b05 */
uint __cdecl title_PrintCreditsPage(title_credits *c);   /* 0x459da0 */
void __cdecl title_AllocCreditColumns(title_credits *c);   /* 0x45a78f */
bool __cdecl title_ScrollCreditColumns(title_credits *c, float dt);   /* 0x45a869; custom storage [['stack:0x4'], ['stack:0x8']]: __cdecl here */
void __cdecl title_FreeCreditColumns(title_credits *c);   /* 0x45aeb4 */
void __cdecl title_MapReflection(hal_mesh *mesh, hal_matrix *matrix, hal_vec3 *eye, float scale);   /* 0x45af08 */
char * __cdecl title_GetRankName(int rank);   /* 0x45b1dc */
void __cdecl title_RunLegal(uchar player);   /* 0x45b1f2 */
void __cdecl title_InitLegal(void);   /* 0x45b612 */
void __cdecl title_PrintLegal(void);   /* 0x45b6f9 */
void __cdecl title_RunShowroom(uchar player);   /* 0x45b880 */
void __cdecl title_InitShowroomSound(void);   /* 0x45c786 */
void __cdecl title_InitShowroom(void);   /* 0x45c823 */
title_craft_show * __cdecl title_CreateCraftShow(void);   /* 0x45c9b9 */
void __cdecl title_UpdateCraftShow(hal_view *view, title_craft_show *mb, float fade, float dt);   /* 0x45ca82 */
void __cdecl title_EnterShowroom(int param);   /* 0x45d066 */
void __cdecl title_LeaveShowroom(void);   /* 0x45d06b */
void __cdecl title_BuildControlsHeading(char *heading);   /* 0x45d070 */
bool __cdecl anim_Init(void);   /* 0x45d0f0 */
bool __cdecl anim_Exit(void);   /* 0x45d129 */
hal_animset * __cdecl anim_Load(char *Name);   /* 0x45d183 */
void __cdecl audio_LoadSndFiles(void);   /* 0x45d2b0 */
void __cdecl audio_InitListener(void);   /* 0x45d380 */
void __cdecl audio_FreeListener(void);   /* 0x45d431 */
void __cdecl audio_FreeSndFiles(void);   /* 0x45d440 */
int __cdecl audio_PushGroup(uint group);   /* 0x45d488 */
int __cdecl audio_LoadSong(int thread_id, int song_id);   /* 0x45d4b4 */
void __cdecl audio_UnloadSong(int song_id);   /* 0x45d624 */
uchar * __cdecl audio_GetSongData(int song_id);   /* 0x45d6c0 */
void __cdecl audio_UpdateListener(float dt);   /* 0x45d6ff */
void __cdecl audio_ResetListener(void);   /* 0x45d89b */
void __cdecl camera_HandOff(int v, camera *src, camera *dst, hal_matrix *target_matrix, float duration, float delay);   /* 0x45d8f0 */
void __cdecl camera_SetView(hal_view *view, camera *cam);   /* 0x45daf0 */
void __cdecl camera_SetPosHpr(camera *cam, hal_vec3 *pos, hal_vec3 *hpr);   /* 0x45db4f */
void __cdecl camera_LookAt(hal_matrix *eye, hal_matrix *target, hal_vec3 *hpr, float roll);   /* 0x45dbc6 */
void __cdecl camera_LookAtPoint(hal_vec3 *eye, hal_vec3 *target, hal_vec3 *hpr, float roll);   /* 0x45dd0c */
void __cdecl camera_Select(int v, int num, bool copy);   /* 0x45de4d */
void __cdecl camera_UpdatePosition(camera *cam, float dt);   /* 0x45e03b */
void __cdecl camera_ClipToWorld(camera *cam);   /* 0x45eb30 */
void __cdecl camera_KeepAboveGround(camera *cam);   /* 0x45edf0 */
void __cdecl camera_UpdateOrbit(camera *cam, float dt);   /* 0x45eea3 */
void __cdecl camera_ReleaseTarget(camera *cam);   /* 0x45f0d1 */
void __cdecl camera_UpdateOrientation(camera_viewport *mv, camera *cam, float dt);   /* 0x45f109 */
void __cdecl camera_UpdateFreeCam(camera *cam, float dt);   /* 0x45fd56 */
void __cdecl camera_UpdateCameras(float dt);   /* 0x4601d3 */
void __cdecl camera_KeepLineOfSight(camera *cam, float dt);   /* 0x4604c6 */
ushort __cdecl camera_FindBlocker(hal_vec3 *start, hal_vec3 *dir, int v, ushort group, ray_hit *hit);   /* 0x4606cb */
void __cdecl camera_UpdateLook(camera *cam, float dt);   /* 0x46078c */
void __cdecl camera_CheckTarget(camera *cam);   /* 0x461223 */
void __cdecl camera_UpdateChase(int v, float dist, float near_dist, hal_matrix *target_matrix, float speed_scale, float dt);   /* 0x46127b */
void __cdecl camera_LerpVec(hal_vec3 *dst, hal_vec3 *to, hal_vec3 *from, float t);   /* 0x4615d7 */
void __cdecl camera_ResetViewportRecords(void);   /* 0x461624 */
void __cdecl camera_Init(void);   /* 0x461711 */
void __cdecl camera_HandleInput(void);   /* 0x4618b5 */
void __cdecl camera_SelectSpecial(int v, int num, bool copy);   /* 0x46227f */
int __cdecl camera_CreateAtstPlayer(int v);   /* 0x462421 */
void __cdecl camera_ResetViewport(int v);   /* 0x46253d */
void __cdecl camera_Reset(camera *cam);   /* 0x462633 */
void __cdecl camera_StartIntro(int v);   /* 0x462882 */
void __cdecl camera_Setup(camera_desc *table, int v, obj_common *common, float scale, int num);   /* 0x46296c */
void __cdecl camera_SetupCraft(int v, int type, obj_common *common);   /* 0x462e52 */
void __cdecl camera_StartExplosionCam(player_craft *cv);   /* 0x462ec7 */
void __cdecl camera_StartCrashCam(player_craft *cv);   /* 0x46314f */
void __cdecl camera_UpdateCableCam(int v, float dt);   /* 0x4638eb */
void __cdecl camera_RequestCableCam(int v);   /* 0x463a47 */
void __cdecl camera_StartCableCam(int v, ushort target_id);   /* 0x463aa8 */
void __cdecl camera_StartCutScene(int v, char *name);   /* 0x463d33 */
void __cdecl camera_SetupCableView(int v, camera *cam);   /* 0x463fe8 */
void __cdecl camera_NextCutScene(int v, char *name);   /* 0x4642db */
void __cdecl camera_ResetCraft(int v);   /* 0x46444d */
void __cdecl camera_ClearViewLists(void);   /* 0x4644c2 */
void __cdecl camera_Update(float dt);   /* 0x4645a1 */
void __cdecl camera_DrawViewports(void);   /* 0x464604 */
int __cdecl bound_RayHitInstance(object_inst *inst, hal_vec3 *origin, hal_vec3 *ray, ray_hit *hit);   /* 0x464840 */
int __cdecl bound_RayHitShapes(object_inst *inst, hal_vec3 *origin, hal_vec3 *ray, ray_hit *hit);   /* 0x464ae4 */
hal_matrix * __cdecl bound_GetNodeWorldMatrix(hal_node *node, hal_matrix *tmp);   /* 0x465e03 */
bound_sphere * __cdecl bound_GetWorldSphere(object_inst *inst);   /* 0x465e74 */
float __cdecl bound_GetRaySphereEntry(object_inst *inst, hal_vec3 *origin, hal_vec3 *ray);   /* 0x465feb */
void __cdecl bound_GetWorldCenter(object_inst *inst, hal_vec3 *out);   /* 0x466142 */
void __cdecl group_AllocIds(void);   /* 0x466160 */
void __cdecl controller_SetupDemoMode(void);   /* 0x4661a0 */
void __cdecl controller_RestoreDemoSettings(void);   /* 0x46620c */
void __cdecl controller_LoadDemo(int demo);   /* 0x46625a */
void __cdecl controller_InitDemo(void);   /* 0x4662c5 */
void __cdecl controller_PlayDemoFrame(int joystick, demo_frame *frames);   /* 0x4663c8 */
float __cdecl controller_GetDemoFrameTime(float dt);   /* 0x466549 */
void __cdecl frame_time_Begin(float dt);   /* not in the original, as the next eight */
float __cdecl frame_time_GetStep(void);
float __cdecl frame_time_Frames(float dt);
float __cdecl frame_time_Keep(float part, float dt);
float __cdecl frame_time_Share(float share, float dt);
int __cdecl frame_time_Whole(float rate, float dt);
int __cdecl frame_time_Count(float dt);
float __cdecl frame_time_Rest(float dt);
float __cdecl frame_time_Tick(float dt);
void __cdecl controller_ResetDevice(control_device device);   /* 0x466570 */
void __cdecl controller_SetControlSet(int player, int set);   /* 0x4667f7 */
void __cdecl controller_SetControls(int player, ushort *joystick_keys, ushort *mouse_keys, ushort *keyboard1_keys, ushort *keyboard2_keys, ushort *keyboard3_keys, ushort *joystick_axes, ushort *mouse_axes, ushort *joystick_misc, ushort *mouse_misc);   /* 0x4668b5 */
void __cdecl controller_InitLevel(void);   /* 0x466a73 */
void __cdecl controller_Update(float dt);   /* 0x466ae7 */
void __cdecl controller_DecayMouseAxis(float dt, short delta, float *axis, float *timer);   /* 0x46811f */
int __cdecl controller_GetButtonIndex(ushort button);   /* 0x46829c */
int __cdecl controller_IsPressed(int player, keyfn fn);   /* 0x46833e */
float __cdecl controller_GetHoldTime(int player, keyfn fn);   /* 0x46841c */
void __cdecl controller_SetHoldTime(int player, keyfn fn, int time);   /* 0x46855c */
int __cdecl controller_LockButton(int player, keyfn fn);   /* 0x46861e */
int __cdecl controller_UnlockButton(int player, keyfn fn);   /* 0x468688 */
void * __cdecl controller_GetAxisPointer(control_device device, axisfn fn);   /* 0x468700 */
short __cdecl controller_GetRawAxis(control_device device, axisfn fn);   /* 0x46884a */
bool __cdecl controller_IsAxisActive(control_device device, axisfn fn);   /* 0x46888a */
int __cdecl controller_IsJoystickButtonPressed(int player, uint button);   /* 0x4688ec */
ushort __cdecl controller_GetPovButtons(void);   /* 0x46893f */
bool __cdecl controller_CheckBindings(void);   /* 0x468ac5 */
void __cdecl controller_AddPovAxis(void);   /* 0x468e90 */
void __cdecl controller_ReadJoystickGUID(void);   /* 0x468f07 */
void * __cdecl data_LoadResourceFlags(char *name, ushort mem_flags);   /* 0x469060 */
void * __cdecl data_LoadResource(char *name);   /* 0x469116 */
bool __cdecl downscale_HalveTexture(hal_tex_info *ti);   /* 0x469130 */
void __cdecl downscale_AverageTexel(ushort *out, byte *src, int width, float x, float y);   /* 0x46996d */
void __cdecl ResetPlayers(void);   /* 0x469b70 */
bool __cdecl GameEvents_Init(void);   /* 0x469c20 */
bool __cdecl GameEvents_Update(float dt);   /* 0x469c51 */
bool __cdecl GameEvents_AddCondition(game_event_callback Func, byte Flag, byte State, byte Counter, int Value, byte CounterLT);   /* 0x469d9d */
bool __cdecl GameEvents_AddTimer(game_event_callback Func, float Time);   /* 0x469f15 */
void __cdecl GameLoop_InitLevel(void);   /* 0x469fa0 */
void __cdecl GameLoop_Run(void);   /* 0x46a3e4 */
void __cdecl GameLoop_ExitLevel(void);   /* 0x46adb5 */
void __cdecl GameLoop_UpdatePlaying(float dt);   /* 0x46ae36 */
void __cdecl GameLoop_UpdateFailed(float dt);   /* 0x46af45 */
void __cdecl GameLoop_UpdateComplete(float dt);   /* 0x46af8a */
void __cdecl GameLoop_UpdatePaused(float dt);   /* 0x46afc8 */
void __cdecl GameLoop_UpdateExit(float dt);   /* 0x46afcd */
void __cdecl GameLoop_UpdateRestart(float dt);   /* 0x46b04a */
int __cdecl GameLoop_BeginExit(int request, float dt);   /* 0x46b141 */
int __cdecl GameLoop_BeginPause(int request, float dt);   /* 0x46b1a4 */
int __cdecl GameLoop_EndPause(int request, float dt);   /* 0x46b2c5 */
int __cdecl GameLoop_BeginMissionEnd(int request, float dt);   /* 0x46b3ac */
int __cdecl GameLoop_EndJingle(int request, float dt);   /* 0x46b4e0 */
int __cdecl GameLoop_BeginCutScene(int request, float dt);   /* 0x46b519 */
int __cdecl GameLoop_EndCutScene(int request, float dt);   /* 0x46b6b3 */
void __cdecl GameLoop_ChoosePlayerCraftAssets(int *craft_ids);   /* 0x46b8ee */
void __stdcall FindD3DDevice(boot_device_list *devices);   /* 0x46bb80 */
boot_config * __stdcall ParseCommandLine(LPSTR cmd_line);   /* 0x46bd9f */
char * __cdecl GetNextToken(char *line, char *token);   /* 0x46c257 */
void __cdecl SetGamePhase(int phase);   /* 0x46c2c4 */
void __cdecl hal_helper_RelocateTexInfo(hal_tex_info *texinfo, int base);   /* 0x46c2d0 */
ushort __cdecl hal_helper_LoadMaterial(char *res_name, char *mat_name, ushort format_flags);   /* 0x46c343 */
ushort * __cdecl hal_helper_LoadMaterialList(char *res_name, char *mat_prefix, ushort *ids, ushort format_flags, int share);   /* 0x46c416 */
void __cdecl hal_helper_LoadMaterialStrips(char *res_name, char *mat_prefix, ushort strip_height, ushort *ids, int max_count, ushort format_flags);   /* 0x46c68d */
void __cdecl params_InitLevel(void);   /* 0x46c920 */
uint __cdecl params_GetTerrainFormat(void);   /* 0x46c925 */
uint __cdecl params_GetTerrainFormat2(void);   /* 0x46c971 */
uint __cdecl params_GetHorizonFormat0(void);   /* 0x46c9b0 */
uint __cdecl params_GetHorizonFormat1(void);   /* 0x46c9c5 */
float __cdecl params_GetSkyYOffset(void);   /* 0x46c9da */
float __cdecl params_GetSkyYDivisor(void);   /* 0x46c9ef */
void __cdecl params_GetClearColor(hal_rgb *rgb);   /* 0x46ca04 */
void __cdecl params_GetHorizonColor(uint *colour);   /* 0x46ca4a */
int __cdecl params_GetHorizonYOffset(void);   /* 0x46ca64 */
ushort __cdecl params_GetScreenWidth(void);   /* 0x46ca7a */
ushort __cdecl params_GetScreenHeight(void);   /* 0x46ca85 */
void __cdecl params_GetOverlayScale(float *scale_x, float *scale_y);   /* not in the original */
void __cdecl params_GetTextScale(float *scale_x, float *scale_y);   /* not in the original */
void __cdecl params_PlaceOverlay(float *x, float *y);   /* not in the original */
int __cdecl params_GetModelVariant(int id);   /* 0x46ca90 */
int __cdecl params_GetTilePoolSize(void);   /* 0x46caf9 */
int __cdecl params_GetExtraMapNodes(void);   /* 0x46cb62 */
void __stdcall game_start_part1(gsys_thread *thread);   /* 0x46cc00 */
void __cdecl game_start_part2(void);   /* 0x46cc75 */
void __cdecl message_InitNodes(void);   /* 0x46d250 */
void __cdecl message_ExitNodes(void);   /* 0x46d342 */
ushort __cdecl message_AllocNode(message_obj *obj);   /* 0x46d35c */
ushort __cdecl message_JoinGroup(ushort group_id, message_obj *obj);   /* 0x46d459 */
void __cdecl message_LeaveGroup(ushort node, message_obj *obj);   /* 0x46d679 */
int __cdecl message_Send(ushort node, ushort msg, void *param);   /* 0x46d80a */
void __cdecl message_InitObjects(void);   /* 0x46d9c8 */
void __cdecl message_ExitObjects(void);   /* 0x46da88 */
void __cdecl message_EvictObject(void);   /* 0x46db18 */
ushort __cdecl message_CreateObject(message_handler_fn handler, void *param, ushort flags, char priority);   /* 0x46db96 */
void __cdecl message_AllocUmem(message_obj *obj);   /* 0x46dccb */
ushort __cdecl message_CreateClone(message_handler_fn handler, void *param, ushort flags, char priority);   /* 0x46df1c */
void __cdecl message_DeleteObject(ushort id);   /* 0x46e051 */
void __cdecl message_FreeUmem(message_obj *obj);   /* 0x46e263 */
message_obj * __cdecl message_GetObject(ushort id);   /* 0x46e422 */
obj_common * __cdecl message_GetCommon(ushort id);   /* 0x46e438 */
ushort __cdecl message_GetFirstObject(ushort group, message_iter *iter);   /* 0x46e464 */
ushort __cdecl message_GetNextObject(message_iter *iter);   /* 0x46e537 */
obj_common * __cdecl message_GetFirstCommon(ushort group, message_iter *iter);   /* 0x46e69a */
obj_common * __cdecl message_GetNextCommon(message_iter *iter);   /* 0x46e76f */
ushort __cdecl message_CreateWatchGroup(ushort owner, ushort id);   /* 0x46e8d2 */
void __cdecl message_FreeGroup(ushort group);   /* 0x46e945 */
ushort __cdecl message_GetWatchedObject(ushort group);   /* 0x46eacf */
ushort __cdecl message_GetNextNode(ushort node);   /* 0x46eb29 */
ushort __cdecl message_CreateAttachedPoint(ushort parent, hal_vec3 *offset);   /* 0x46eb57 */
int __cdecl message_AttachHandler(message_obj *obj, ushort msg, void *data);   /* 0x46ebdd */
ushort __cdecl message_CreateAttached(ushort parent, obj_common *common);   /* 0x46f10c */
ushort __cdecl message_CreateAttachedNode(ushort parent, char *name, hal_vec3 *offset);   /* 0x46f18b */
void __cdecl obj_common_MakeMatrix(hal_matrix *m, obj_common *common, float scale);   /* 0x46f260 */
void __cdecl obj_common_MakeMatrixPerAxis(hal_matrix *m, obj_common *common, hal_vec3 *scale);   /* 0x46f34a */
void __cdecl obj_common_SetFromMatrix(obj_common *common, hal_matrix *m);   /* 0x46f44c */
void __cdecl obj_common_Orthonormalize(obj_common *common);   /* 0x46f4c8 */
void __cdecl obj_common_OrthonormalizeSnap(obj_common *common);   /* 0x46f513 */
void __cdecl obj_common_SetAngles(obj_common *common, float x, float y, float z);   /* 0x46f626 */
void __cdecl obj_common_GetAngles(obj_common *common, float *hpr);   /* 0x46f68a */
int __cdecl obj_common_IsPointInBox(hal_vec3 *point, l3d_object *, int ignore_y);   /* 0x46f76e */
void __cdecl object_Init(void);   /* 0x46f820 */
void __cdecl object_FreePackages(void);   /* 0x46f942 */
void __cdecl object_CacheNodeMeshes(hal_node *node, hob_snode *snodes);   /* 0x46f9ba */
void __cdecl object_LoadHMTAndHOB(char *name, float *scale, ushort flags, uint set_bits);   /* 0x46fa6c */
bool __cdecl object_IsLoaded(char *name);   /* 0x4705eb */
object_inst * __cdecl object_CreateInstance(char *name);   /* 0x4706d7 */
object_simple_inst * __cdecl object_InitSimpleInstance(hob_object *obj, object_simple_inst *inst);   /* 0x470b6f */
object_simple_inst * __cdecl object_CreateInstanceCopy(char *name);   /* 0x470c63 */
void __cdecl object_TintInstance(object_inst *inst, hal_rgba *rgba);   /* 0x470e81 */
void __cdecl object_FreeInstance(object_inst *inst);   /* 0x4710e0 */
void __cdecl object_UncacheMeshLists(hob_object *obj);   /* 0x47121d */
void __cdecl object_UncacheObjects(object_inst *inst);   /* 0x4712d5 */
hob_object * __cdecl object_FindObject(char *name);   /* 0x47136c */
float __cdecl object_GetLodDistScale(void);   /* not in the original */
void __cdecl object_SetInstanceLod(object_inst *inst, int lod);   /* 0x47147e */
int __cdecl object_DrawInstance(hal_view *view, object_inst *inst, hal_vec3 *center, float radius);   /* 0x4715b2 */
int __cdecl object_IsInstanceVisible(hal_view *view, object_inst *inst, hal_vec3 *center, float radius);   /* 0x4719a6 */
int __cdecl object_DrawInstanceScaled(hal_view *view, object_inst *inst, obj_common *common, float scale, float grow);   /* 0x4719c9 */
void __cdecl object_FreeBoundSphereSlot(object_inst *inst);   /* 0x471c01 */
hal_node * __cdecl object_FindTNode(object_inst *inst, char *name, hob_tnode **node);   /* 0x471c50 */
hob_snode * __cdecl object_FindSNode(object_inst *inst, char *name);   /* 0x471cfc */
float __cdecl object_GetScale(object_inst *inst);   /* 0x471d73 */
void __cdecl object_SetMeshFormat(object_inst *inst, hal_mesh *meshes, uint set_bits, uint clear_bits);   /* 0x471d89 */
void __cdecl object_ReplaceFaceMaterial(hal_mesh *mesh, ushort old_mat, ushort new_mat);   /* 0x471dcc */
int __cdecl object_GetPointCount(object_inst *inst, char *name, int *group);   /* 0x471e76 */
int __cdecl object_GetPoint(object_inst *inst, char *name, int index, obj_common *out, hal_matrix *matrix, int matrix_valid);   /* 0x471f3f */
int __cdecl object_GetGroupPoint(object_inst *inst, char *name, int index, int *group, obj_common *out, hal_matrix *matrix, int matrix_valid);   /* 0x47213f */
hob_point * __cdecl object_FindPoint(object_inst *inst, char *name, int index);   /* 0x472398 */
bool __cdecl object_GetFirstPointGroup(object_inst *inst, object_point_iter *iter);   /* 0x47244e */
bool __cdecl object_GetNextPointGroup(object_point_iter *iter);   /* 0x4724c7 */
void __cdecl object_SetMeshListFormat(hal_mesh *meshes, uint set_bits, uint clear_bits);   /* 0x47253e */
void __cdecl object_SetNodeMeshFormat(hal_node *node, uint set_bits, uint clear_bits);   /* 0x472574 */
void __cdecl object_RelocateMeshes(hal_mesh *meshes, int base, int data_base, ushort *mat_map, hob_snode *snodes);   /* 0x4725d4 */
void __cdecl object_RelocateNodes(hob_tnode *node, int base, int data_base, ushort *mat_map, hob_snode *snodes);   /* 0x4727a4 */
void __cdecl object_ScaleFaceColors(hal_mesh *meshes, float *scale);   /* 0x4729d4 */
void __cdecl object_ScaleNodeFaceColors(hal_node *node, float *scale);   /* 0x4730ec */
void __cdecl object_UncacheInstance(object_inst *inst);   /* 0x473139 */
void __cdecl object_UncacheNodeMeshes(hal_node *node);   /* 0x47314f */
void __cdecl particle_Init(void);   /* 0x4731e0 */
void __cdecl particle_Exit(void);   /* 0x47331c */
ushort __cdecl particle_CreateEmitter(particle_desc *desc);   /* 0x473344 */
void __cdecl particle_DeleteEmitter(ushort id);   /* 0x473369 */
void __cdecl particle_AddAttachment(ushort emitter, particle_force *attachment);   /* 0x47337b */
void __cdecl particle_FollowObject(ushort emitter, ushort target, hal_vec3 *offset, float velocity_scale);   /* 0x473404 */
void __cdecl particle_SetEmitterPos(ushort emitter, hal_vec3 *pos);   /* 0x4734b1 */
particle_emitter * __cdecl particle_GetEmitter(ushort id);   /* 0x473504 */
int __cdecl particle_EmitterHandler(message_obj *obj, ushort msg, void *param);   /* 0x473545 */
ushort __cdecl particle_AddParticle(particle_emitter *emitter, hal_vec3 *vel, ushort *list, hal_vec3 *pos);   /* 0x473ca7 */
void __cdecl particle_UpdateParticles(particle_emitter *emitter, float dt, hal_vec3 *move, sfx_sprite **draw_list, DRAW_MSG *draw);   /* 0x4742cb */
void __cdecl particle_InitDesc(particle_desc *desc, obj_common *common, int unused);   /* 0x474b52 */
void __cdecl particle_CreateFollowEmitter(ushort obj);   /* 0x474cd7 */
void __cdecl DebugPrint(char *text);   /* 0x474de0 */
bool __cdecl AdjustViewDists(float dt);   /* 0x474ded */
void __cdecl CheckSnapKey(void);   /* 0x475037 */
void __cdecl UpdateDebugKeys(void);   /* 0x475082 */
bool __cdecl SetDetailLevel(int level);   /* 0x4752ad */
void __cdecl PickDetailSettings(void);   /* 0x475368 */
bool __cdecl TestTextureDepth(void);   /* 0x47542f */
ushort __cdecl radar_GetGroupCount(uint group);   /* 0x4754d0 */
radar_vars * __cdecl radar_Create(hal_node **part_out, hal_matrix **matrix_out);   /* 0x475533; custom storage [['stack:0x4'], ['stack:0x8']]: __cdecl here */
void __cdecl radar_RenderColumn(radar_vars *radar, int column);   /* 0x475fb3 */
uchar __cdecl radar_HasCockpit(radar_vars *radar);   /* 0x47616d */
void __cdecl radar_Update(radar_vars *radar);   /* 0x47617b */
void __cdecl radar_RenderRow(radar_vars *radar, int row);   /* 0x4764b1 */
void __cdecl radar_MapTerrain(radar_vars *radar, hal_vec3 *pos, float dir_x, float dir_z, float visible);   /* 0x47666c */
void __cdecl radar_RestoreBlips(radar_vars *radar);   /* 0x47696a */
void __cdecl radar_DrawBlips(radar_vars *radar, hal_vec3 *pos);   /* 0x476a58 */
void __cdecl radar_UpdateTarget(radar_vars *radar, hal_vec3 *pos, hal_vec3 *dir, float visible);   /* 0x476f4a */
void __cdecl radar_DrawPointer(radar_vars *radar, hal_vec3 *pos, float dir_x, float dir_z);   /* 0x47730a */
void __cdecl radar_UpdateTargetTimer(radar_vars *radar, float dt);   /* 0x477871 */
void __cdecl radar_Reset(void);   /* 0x4778b0 */
void __cdecl radar_ClearMarkers(void);   /* 0x477981 */
void __cdecl radar_AddMarker(void *marker);   /* 0x47798f */
void __cdecl rsmath_Normalize(hal_vec3 *v);   /* 0x477a20 */
void __cdecl rsmath_ScaleVec(hal_vec3 *dst, float scale, hal_vec3 *v);   /* 0x477a6b */
void __cdecl rsmath_AddScaledVec(hal_vec3 *dst, hal_vec3 *a, float scale, hal_vec3 *v);   /* 0x477a9b */
void __cdecl rsmath_DecomposeMatrix(hal_matrix *m, hal_vec3 *pos, hal_vec3 *hpr);   /* 0x477adc */
void __cdecl rsmath_SetMatrixRotation(hal_matrix *m, float heading, float pitch, float roll);   /* 0x477d7b */
void __cdecl rsmath_SinCos(float degrees, float *sin_out, float *cos_out);   /* 0x477e5a */
void __cdecl rsmath_MakeRotationMatrix(hal_matrix *m, float heading, float pitch, float roll);   /* 0x477e97 */
void __cdecl rsmath_ComposeMatrix(hal_matrix *m, hal_vec3 *pos, hal_vec3 *hpr);   /* 0x477ed2 */
void __cdecl rsmath_LerpHpr(hal_vec3 *from, hal_vec3 *to, float t, hal_vec3 *hpr);   /* 0x477f1a */
float __cdecl rsmath_LerpAngle(float from, float to, float t);   /* 0x477f7c */
void __cdecl rsmath_InitVars(rsFoovars *unused, ushort flags);   /* 0x4780ca */
void __cdecl rsmath_UpdateCamera(rsFoovars *foo, float dt);   /* 0x478330 */
int __cdecl rsmath_FooHandler(message_obj *obj, ushort msg, void *param);   /* 0x4783a7 */
void __cdecl rsmath_UpdateControls(rsFoovars *foo, float dt);   /* 0x478fc4 */
int __cdecl rsmath_FireGun(rsFoovars *foo, int gun);   /* 0x479d64 */
bool __cdecl rsmath_IsBlocked(rsFoovars *foo, float dt);   /* 0x47a0bb */
int __cdecl score_TryResourceVariant(char *name, char *src, int variant);   /* 0x47a310 */
void __cdecl score_InitGaugeFace(score_gauge *gauge, hob_snode *snode, uchar translucent);   /* 0x47a3ab */
void __cdecl score_SetFaceMaterial(score_gauge *gauge, ushort mat_id, hal_rgba *color);   /* 0x47a664 */
int __cdecl score_HudHandler(message_obj *obj, ushort msg, void *param);   /* 0x47a6b5 */
void __cdecl score_InitSprite(score_vars *sv, int index, ushort *map, layer_pos *offsets, short x, short y, float scale, uint flags);   /* 0x47bbaa */
void __cdecl score_UpdateHealthColors(score_vars *sv, float dt);   /* 0x47bd10 */
void __cdecl score_SetMissileOverlay(score_vars *sv);   /* 0x47c1af */
bool __cdecl score_IsMenuPressed(int player, int action);   /* 0x47c2cc */
void __cdecl score_UpdatePauseMenu(score_vars *sv, float dt);   /* 0x47c45d */
void __cdecl score_DrawPauseMenu(DRAW_MSG *draw, score_vars *sv);   /* 0x47d455 */
void __cdecl score_CreateHud(void);   /* 0x47eecc */
void __cdecl score_ResetHud(void);   /* 0x47ef36 */
void __cdecl score_StartWipe(hal_rgba *color, float speed);   /* 0x47ef53 */
float __cdecl score_GetHealthFraction(int player);   /* 0x47ef78 */
ushort __cdecl sfx_holger_CreateExplosionTrail(ushort parent, obj_common *common, float life, float rate, float size);   /* 0x47efc0 */
void __cdecl sfx_holger_CreateDebris(hal_vec3 *pos, hal_vec3 *vel, float rate, float size, float life);   /* 0x47f124 */
int __cdecl sfx_holger_DebrisHandler(message_obj *obj, ushort msg, void *data);   /* 0x47f169 */
void __cdecl sfx_holger_GetRandomDir(hal_vec3 *pos, hal_vec3 *dir, float radius, int spread, int tilt_x, int tilt_y);   /* 0x47f7d4 */
void __cdecl sfx_holger_GetRandomDirOffset(hal_vec3 *pos, hal_vec3 *dir, float radius, int spread, int base_x, int tilt_x, int tilt_y);   /* 0x47f894 */
void __cdecl sfx_holger_ScaleRandom(hal_vec3 *v, float min, float max);   /* 0x47f95d */
void __cdecl sfx_holger_CreateShockObject(int kind, obj_common *common, hal_rgba *color, float start_size, float end_size, float duration);   /* 0x47f9b6 */
int __cdecl sfx_holger_ShockHandler(message_obj *obj, ushort msg, void *data);   /* 0x47fa1b */
void __cdecl sfx_holger_CreateShock(int kind, hal_vec3 *pos, hal_vec3 *world_down, hal_rgba *color, float start_size, float end_size, float y_scale, float duration);   /* 0x47fe00 */
void __cdecl sfx_holger_CreateSmallShock(hal_vec3 *pos, hal_vec3 *world_down, hal_rgba *color, float start_size, float end_size, float duration);   /* 0x47fecd */
void __cdecl sfx_holger_CreatePointShock(hal_vec3 *pos, hal_vec3 *world_down, hal_rgba *color, float end_size, float duration);   /* 0x47ff7d */
ushort __cdecl sfx_holger_CreateTrail(ushort parent, float width, short life, hal_vec3 *offset, hal_rgba *color, char parent_cant_die, char color_list);   /* 0x47ffa3 */
int __cdecl sfx_holger_TrailHandler(message_obj *obj, ushort msg, void *data);   /* 0x48003f */
ushort __cdecl sfx_holger_CreateNodeTrail(ushort parent, float width, short life, char *group_name, uchar point, hal_rgba *color, char parent_cant_die);   /* 0x481277 */
void __cdecl sfx_holger_FadeOutTrail(ushort trail_id);   /* 0x481352 */
bool __cdecl sfx_holger_AddGlow(sfx_glow *gv, object_inst *inst, char *node_name, uint kind, int point, ushort phase);   /* 0x481377 */
bool __cdecl sfx_holger_InitGlows(sfx_glow *gv, object_inst *inst);   /* 0x4815a1 */
void __cdecl sfx_holger_FreeGlows(sfx_glow *gv, object_inst *inst);   /* 0x481b7b */
void __cdecl sfx_holger_UpdateGlows(sfx_glow *gv, object_inst *inst, float dt);   /* 0x481c4e */
void __cdecl sfx_holger_DrawGlows(sfx_glow *gv, object_inst *inst, DRAW_MSG *draw);   /* 0x481d18 */
void __cdecl sfx_holger_Init(void);   /* 0x482082 */
void __cdecl sfx_jens_InitWaterSpray(void);   /* 0x482450 */
ushort __cdecl sfx_jens_CreateWaterSpray(ushort parent, hal_vec3 *scale);   /* 0x48266d */
int __cdecl sfx_jens_WaterSprayHandler(message_obj *obj, ushort msg, void *data);   /* 0x4826c4 */
void __cdecl sfx_jens_CreateWaterColumn(hal_vec3 *pos, float start_size, float end_size, float base_height, float height, float duration);   /* 0x4830a1 */
ushort __cdecl sfx_jens_CreateSmoke(hal_vec3 *pos, ushort parent, float size, float puff_size, float speed, float duration);   /* 0x483197 */
ushort __cdecl sfx_jens_CreateWaterDrops(hal_vec3 *pos, float size, float speed);   /* 0x48335d */
ushort __cdecl sfx_jens_CreateFire(hal_vec3 *pos, ushort parent, float size, float puff_size, float speed, float duration);   /* 0x48351c */
float __cdecl sfx_jens_GetCameraDistance(hal_vec3 *pos);   /* 0x4836f3 */
ushort __cdecl sfx_jens_CreateSparks(hal_vec3 *pos, float size, float speed);   /* 0x48373c */
bool __cdecl sfx_jens_IsInView(hal_vec3 *pos, float *dist);   /* 0x48393b */
bool __cdecl sfx_jens_CreateLaserHit(hal_vec3 *pos, hal_vec3 *dir, ushort shooter, int unused);   /* 0x4839d9 */
void __cdecl sfx_jens_CreateWaterSplash(hal_vec3 *pos, float start_size, float end_size, float height, float duration);   /* 0x483c0f */
void __cdecl sfx_jens_CreateBlobSplash(hal_vec3 *pos, float size, float unused1, float unused2);   /* 0x483c7e */
int __cdecl sfx_jens_BlobHandler(message_obj *obj, ushort msg, void *data);   /* 0x483dec */
void __cdecl sfx_jens_CreateColorSplash(hal_vec3 *pos, hal_rgba *rgba, float start_size, float end_size, float base_height, float height, float duration);   /* 0x484243 */
void __cdecl sfx_jens_GetObjectBox(ushort id, hal_vec3 *size, hal_vec3 *center);   /* 0x4842b8 */
void __cdecl sfx_jens_CreateIonEffect(hal_vec3 *pos, ushort parent, float size, bool sparks);   /* 0x4844ce */
int __cdecl sfx_jens_IonSparkHandler(message_obj *obj, ushort msg, void *data);   /* 0x484534 */
void __cdecl sfx_jens_GetCameraTiltDir(hal_vec3 *vel, hal_vec3 *dir, float speed, int spread, int angle, bool around_down);   /* 0x484be7 */
void __cdecl sfx_jens_CreateBombBlast(hal_vec3 *pos, float size);   /* 0x484ea2 */
ushort __cdecl sfx_jens_CreateFlash(hal_vec3 *pos, ushort parent, float start_size, float end_size, float scale, float x_scale, float y_scale, float approach, float fade, float duration);   /* 0x484fd5 */
int __cdecl sfx_jens_FlashHandler(message_obj *obj, ushort msg, void *data);   /* 0x48505f */
void __cdecl sfx_jens_CreateSimpleFlash(hal_vec3 *pos, ushort parent, float start_size, float end_size, float duration);   /* 0x485508 */
void __cdecl sfx_jens_GetPosInFront(ray_hit *hit, int unused, hal_vec3 *out, float dist);   /* 0x485543 */
void __cdecl sfx_jens_GetRandomBoxPos(ushort id, hal_vec3 *pos, float spread);   /* 0x485585 */
void __cdecl sfx_jens_GetRandomBoxPoint(ushort id, hal_vec3 *pos, hal_vec3 *offset, float spread);   /* 0x4855a1 */
void __cdecl sfx_jens_GetRandomBoxOffset(ushort id, hal_vec3 *offset, float spread);   /* 0x4858c4 */
void __cdecl sfx_jens_GetObjectBoxFace(ushort id, hal_vec3 *corner, hal_vec3 *edge1, hal_vec3 *edge2, float scale);   /* 0x4858e7 */
void __cdecl sfx_jens_CreateHitEffect(DAMAGE_MSG *hit);   /* 0x485a4a */
void __cdecl sfx_jens_UpdateBlobBursts(void);   /* 0x485b34 */
void __cdecl sfx_jens_CreateWake(ushort parent, obj_common *common, float width, float yaw, float roll, float length, float duration, hal_vec3 *spray_offset, float spray_size);   /* 0x486054 */
int __cdecl sfx_jens_WakeHandler(message_obj *obj, ushort msg, void *data);   /* 0x486107 */
ushort __cdecl sfx_jens_CreateWakeSpray(ushort Parent, hal_vec3 *pos, hal_vec3 *offset, float size, float speed, hal_rgba *colors);   /* 0x4867f3 */
void __cdecl sfx_jens_CreateCraftWake(ushort parent, obj_common *common, float width, float yaw, float roll, float length, float duration, hal_vec3 *spray_offset, float spray_size);   /* 0x4869eb */
void __cdecl sfx_obj_GetNodeMatrix(hal_node *node, hal_matrix *out);   /* 0x486c70 */
void __cdecl sfx_obj_GetRandomDir(hal_vec3 *dir, short max_angle);   /* 0x486cfe */
int __cdecl sfx_obj_DetachHandler(message_obj *obj, ushort msg, void *data);   /* 0x486d5d */
void __cdecl sfx_obj_InitDetachMsg(SFX_DETACH_NEW_MSG *msg);   /* 0x487627 */
ushort __cdecl sfx_obj_CreateDetach(SFX_DETACH_NEW_MSG *new_msg, message_obj *parent, char *node_name);   /* 0x4876b9 */
void __cdecl sfx_obj_Init(void);   /* 0x4876f2 */
void __cdecl shadows_Load(int);   /* 0x487710 */
shadow * __cdecl shadows_Create(float size_x, float size_z, ushort type);   /* 0x48785b */
void __cdecl shadows_InitMesh(shadow *sv, float unused1, float unused2, ushort mat_id);   /* 0x487927 */
void __cdecl shadows_Draw(hal_node **list, hal_view *view, obj_common *common, shadow *sv);   /* 0x487b58 */
void __cdecl shadows_BuildVertices(hal_vec3 *pos, shadow *sv, obj_common *common, float unused1, float unused2);   /* 0x487f49 */
void __cdecl shadows_SetFaceAlpha(hal_prim_group *group, int alpha);   /* 0x488412 */
void __cdecl shadows_CreateMark(obj_common *common, float size_x, float size_z, ushort type);   /* 0x488456 */
int __cdecl shadows_MarkHandler(message_obj *obj, ushort msg, void *data);   /* 0x48848f */
void __cdecl shadows_CreateFadingMark(float x, float z, float size_x, float size_z, ushort type);   /* 0x4885f3 */
int __cdecl shadows_FadingMarkHandler(message_obj *obj, ushort msg, void *data);   /* 0x488632 */
void __cdecl shadows_InitMaterials(void);   /* 0x48882e */
void __cdecl FUN_00488860(int mode);   /* 0x488860 */
void __cdecl FUN_0048886a(void);   /* 0x48886a */
bool __cdecl sm_Init(void);   /* 0x488870 */
void __cdecl sm_Reset(bool full);   /* 0x488b55 */
bool __cdecl sm_Exit(void);   /* 0x488c9b */
bool __cdecl sm_LoadLevel(void);   /* 0x488cd7 */
void __cdecl sm_LoadLevelSongs(void);   /* 0x488ce3 */
int __cdecl sm_FindLevelSong(int level);   /* 0x489104 */
bool __cdecl sm_RestartLevelSong(void);   /* 0x489141 */
void __cdecl sm_PlayNextSong(void);   /* 0x48918e */
songmgr_paused * __cdecl sm_FindPausedSong(ushort group, ushort song);   /* 0x4896ea */
void __cdecl sm_AgePausedSongs(void);   /* 0x48973f */
void __cdecl sm_FreeOldestPausedSong(void);   /* 0x48978b */
void __cdecl sm_AddPausedSong(bool muted);   /* 0x489810 */
void __cdecl sm_RemovePausedSong(songmgr_paused *entry);   /* 0x489933 */
void __cdecl sm_FadeOut(float seconds);   /* 0x489961 */
void __cdecl sm_Update(float dt);   /* 0x489a15 */
void __cdecl sm_UpdateSong(float dt);   /* 0x489b9f */
bool __cdecl sm_TestCondition(void);   /* 0x489da2 */
void __cdecl sm_ApplyLevelSong(bool change);   /* 0x489e58 */
void __cdecl sm_ChooseSong(void);   /* 0x489f71 */
bool __cdecl sm_CheckChoice(void);   /* 0x48a49a */
void __cdecl sm_SetDefaultBox(songmgr_box_request *);   /* 0x48a571 */
void __cdecl sm_PlayJingleSong(ushort group, ushort song, int unused3, int unused4);   /* 0x48a6d1 */
void __cdecl sm_PlayJingle(int jingle);   /* 0x48a737 */
uchar __cdecl sm_GetVolume(void);   /* 0x48a786 */
bool __cdecl sm_SetBoxInfo(songmgr_box_request *);   /* 0x48a790 */
void __cdecl sm_Push(void);   /* 0x48aa5c */
void __cdecl sm_Pop(void);   /* 0x48ab06 */
void __cdecl sm_SetMusic(char *box_name, int which);   /* 0x48abb1 */
int __cdecl sm_FindSong(ushort group, ushort song);   /* 0x48ad25 */
void __cdecl sm_SetMusicNow(char *box_name, int which);   /* 0x48ad7a */
void __cdecl sm_NotifyPlayerHit(int arg1, int arg2);   /* 0x48aeea */
void __cdecl sm_AddActivity(int value);   /* 0x48aeef */
bool __cdecl SpeechLoadPackage(uchar package_id, uchar volume);   /* 0x48af00 */
void __cdecl SpeechClearQueue(void);   /* 0x48b0a0 */
bool __cdecl SpeechFreePackage(void);   /* 0x48b0d8 */
byte __cdecl SpeechStartLine(int id, uchar volume);   /* 0x48b10d */
void __cdecl SpeechStopSlot(byte slot);   /* 0x48b1c8 */
void __cdecl SpeechStopAllSlots(void);   /* 0x48b225 */
void __cdecl SpeechStopLastSlot(void);   /* 0x48b260 */
void __cdecl SpeechStop(byte handle);   /* 0x48b2a0 */
bool __cdecl SpeechIsBusy(byte handle);   /* 0x48b2d5 */
void __cdecl SpeechSetVolumeScale(float scale);   /* 0x48b312 */
void __cdecl SpeechSetMix(byte handle, uchar vol);   /* 0x48b397 */
void __cdecl SpeechSetBaseVolume(uchar volume);   /* 0x48b3cc */
void __cdecl SpeechQueueLineWhilePlaying(int id, uchar volume, float delay, bool only_when_empty);   /* 0x48b3fd */
void __cdecl SpeechQueueLine(int id, uchar volume, float delay, ushort flags);   /* 0x48b44b */
void __cdecl SpeechQueueLineFirst(int id, uchar volume, float delay, ushort flags);   /* 0x48b5c5 */
void __cdecl SpeechUpdate(float dt);   /* 0x48b717 */
int __cdecl SpeechIsIdle(void);   /* 0x48ba54 */
void __cdecl SpeechDisable(void);   /* 0x48ba8d */
void __cdecl SpeechFadeOut(void);   /* 0x48baac */
void __cdecl SpeechEnable(void);   /* 0x48badb */
void __cdecl SpeechPause(void);   /* 0x48baee */
void __cdecl SpeechResume(void);   /* 0x48bb04 */
int __cdecl SpeechGetPlayingText(float *time_left);   /* 0x48bb10 */
void __cdecl Subtitles_Init(void);   /* 0x48bb70 */
void __cdecl Subtitles_SetPosition(short x, short y);   /* 0x48bc6e */
void __cdecl Subtitles_Exit(void);   /* 0x48bcec */
void __cdecl Subtitles_Start(ushort text_id, uint voice);   /* 0x48bd0c */
void __cdecl Subtitles_Stop(void);   /* 0x48bd4d */
void __cdecl Subtitles_Draw(hal_view *ctx);   /* 0x48bd5c */
void __cdecl Subtitles_Update(float dt);   /* 0x48be89 */
void __cdecl tex_anim_Init(int count);   /* 0x48c380 */
void __cdecl tex_anim_Exit(void);   /* 0x48c3ee */
void __cdecl tex_anim_Start(ushort id, float speed, ushort flags);   /* 0x48c451 */
void __cdecl tex_anim_SetSpeed(ushort id, float speed);   /* 0x48c4b3 */
uint __cdecl tex_anim_GetFrame(ushort id);   /* 0x48c4f0 */
void __cdecl tex_anim_Update(float dt);   /* 0x48c52a */
ushort __cdecl tex_anim_Load(char *mat_name, char *res_name);   /* 0x48c617 */
void __cdecl tex_anim_ClearPaletteCycles(void);   /* 0x48c8aa */
ushort __cdecl tex_anim_AddPaletteCycle(char *mat_name, uchar first, uchar count, float speed, ushort flags);   /* 0x48c8db */
void __cdecl tex_anim_UpdatePaletteCycles(float dt);   /* 0x48c9b0 */
int __cdecl TextResource_Load(char *res_name, bool voice);   /* 0x48ca90 */
void __cdecl TextResource_LoadText(char *res_name);   /* 0x48ccf2 */
void __cdecl TextResource_LoadVoice(char *res_name);   /* 0x48cd17 */
char * __cdecl TextResource_GetText(int id);   /* 0x48cd2a */
void __cdecl TextResource_DecodeVoiceText(int id);   /* 0x48cd69 */
char * __cdecl TextResource_GetVoiceText(int id);   /* 0x48ce1a */
void __cdecl TextResource_Free(void);   /* 0x48ce2c */
ushort __cdecl atat_FindNearestPoint(float range, float *dist, obj_common *points, int *index);   /* 0x48ce80 */
int __cdecl atat_Handler(message_obj *obj, ushort msg, void *data);   /* 0x48d0b2 */
void __cdecl atat_InitAI(message_obj *obj, void *vars, void *data);   /* 0x48ee89 */
void __cdecl atat_PlayHitSound(ATAT_OBJECT_VARS *atat);   /* 0x48f043 */
void __cdecl atat_PlayFallSoundA(ATAT_OBJECT_VARS *atat);   /* 0x48f06b */
void __cdecl atat_PlayFallSoundB(ATAT_OBJECT_VARS *atat);   /* 0x48f093 */
void __cdecl atat_PlayCrashSound(ATAT_OBJECT_VARS *atat);   /* 0x48f0bb */
void __cdecl atat_StopHeadSound(ATAT_OBJECT_VARS *atat);   /* 0x48f0e3 */
void __cdecl atat_UpdateSteps(ATAT_OBJECT_VARS *atat, float dt, bool silent);   /* 0x48f110 */
void __cdecl atat_PlayStepSoundA(ATAT_OBJECT_VARS *atat);   /* 0x48f230 */
void __cdecl atat_PlayStepSoundB(ATAT_OBJECT_VARS *atat);   /* 0x48f258 */
int __cdecl atat_FireGun(message_obj *obj, int shot);   /* 0x48f280 */
bool __cdecl atat_IsTargetInGunCone(ATAT_OBJECT_VARS *atat);   /* 0x48f39b */
void __cdecl atat_AimHead(ATAT_OBJECT_VARS *atat, float dt);   /* 0x48f41e */
float __cdecl atat_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x48f8ec */
float __cdecl atat_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x48f991 */
void __cdecl atat_StartHeadSound(ATAT_OBJECT_VARS *atat);   /* 0x48f9f4 */
void __cdecl atat_StartFall(ATAT_OBJECT_VARS *atat);   /* 0x48fa3e */
void __cdecl atat_PlayFallSound(ATAT_OBJECT_VARS *atat);   /* 0x48fb88 */
void __cdecl atat_CreateAttachedNodes(ATAT_OBJECT_VARS *atat, message_obj *obj);   /* 0x48fbb0 */
void __cdecl atat_DeleteAttachedNodes(ATAT_OBJECT_VARS *atat, int part);   /* 0x48fc2b */
void __cdecl atat_CrushTroopers(ATAT_OBJECT_VARS *atat);   /* 0x48fca1 */
void __cdecl atat_Explode(ATAT_OBJECT_VARS *atat, int part);   /* 0x48fdc1 */
void __cdecl atat_PlayExplosionSound(ATAT_OBJECT_VARS *atat);   /* 0x4903d0 */
void __cdecl atat_CreateCrashDust(ATAT_OBJECT_VARS *atat);   /* 0x4903f8 */
void __cdecl atat_CreateDustEmitter(hal_vec3 *pos);   /* 0x490554 */
void __cdecl atpt_Reset(void);   /* 0x4906c0 */
int __cdecl atpt_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4906cf */
void __cdecl atpt_InitAI(message_obj *obj, void *vars, void *data);   /* 0x491e4f */
void __cdecl atpt_PlayExplosionSound(ATPT_OBJECT_VARS *atpt);   /* 0x491fdd */
void __cdecl atpt_PlayHitSound(ATPT_OBJECT_VARS *atpt);   /* 0x492005 */
void __cdecl atpt_UpdateSteps(ATPT_OBJECT_VARS *atpt, float dt, bool silent);   /* 0x49202d */
void __cdecl atpt_PlayStepSoundA(ATPT_OBJECT_VARS *atpt);   /* 0x492155 */
void __cdecl atpt_PlayStepSoundB(ATPT_OBJECT_VARS *atpt);   /* 0x49217d */
int __cdecl atpt_FireGun(message_obj *obj, int shot);   /* 0x4921a5 */
void __cdecl atpt_UpdateTarget(ATPT_OBJECT_VARS *atpt, float dt);   /* 0x4922bb */
bool __cdecl atpt_IsTargetInGunCone(ATPT_OBJECT_VARS *atpt);   /* 0x49230a */
void __cdecl atpt_AimGuns(ATPT_OBJECT_VARS *atpt, float dt);   /* 0x4923b1 */
float __cdecl atpt_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x49280c */
float __cdecl atpt_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4928b1 */
void __cdecl atpt_UpdateRecoil(ATPT_OBJECT_VARS *atpt, float dt);   /* 0x492914 */
void __cdecl atpt_ChangeAnimation(ATPT_OBJECT_VARS *atpt);   /* 0x4929a9 */
int __cdecl atst_Handler(message_obj *obj, ushort msg, void *data);   /* 0x492bc0 */
void __cdecl atst_InitAI(message_obj *obj, void *vars, void *data);   /* 0x494365 */
void __cdecl atst_PlayHitSound(ATST_OBJECT_VARS *atst);   /* 0x4944ca */
void __cdecl atst_StopBodySound(ATST_OBJECT_VARS *atst);   /* 0x4944f2 */
void __cdecl atst_UpdateSteps(ATST_OBJECT_VARS *atst, float dt, bool silent);   /* 0x49451f */
void __cdecl atst_PlayStepSoundA(ATST_OBJECT_VARS *atst);   /* 0x494667 */
void __cdecl atst_PlayStepSoundB(ATST_OBJECT_VARS *atst);   /* 0x49468f */
int __cdecl atst_FireGun(message_obj *obj, int shot);   /* 0x4946b7 */
void __cdecl atst_UpdateTarget(ATST_OBJECT_VARS *atst, float dt);   /* 0x494804 */
bool __cdecl atst_IsTargetInGunCone(ATST_OBJECT_VARS *atst);   /* 0x494854 */
void __cdecl atst_AimBody(ATST_OBJECT_VARS *atst, float dt);   /* 0x4948fb */
float __cdecl atst_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x494d61 */
float __cdecl atst_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x494e06 */
void __cdecl atst_StartBodySound(ATST_OBJECT_VARS *atst);   /* 0x494e69 */
void __cdecl atst_Explode(ATST_OBJECT_VARS *atst);   /* 0x494eb3 */
void __cdecl atst_PlayExplosionSound(ATST_OBJECT_VARS *atst);   /* 0x4952af */
void __cdecl atst_UpdateRecoil(ATST_OBJECT_VARS *atst, float dt);   /* 0x4952d7 */
void __cdecl atst_ChangeAnimation(ATST_OBJECT_VARS *atst);   /* 0x49536c */
int __cdecl attackcraft_Handler(message_obj *obj, ushort msg, void *data);   /* 0x495570 */
void __cdecl attackcraft_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4966cd */
void __cdecl attackcraft_PlayHitSound(ACRAFT_OBJECT_VARS *acraft);   /* 0x4969ab */
void __cdecl attackcraft_StartEngineSound(ACRAFT_OBJECT_VARS *acraft);   /* 0x496a15 */
void __cdecl attackcraft_StopEngineSound(ACRAFT_OBJECT_VARS *acraft);   /* 0x496abc */
int __cdecl attackcraft_FireAssaultBoatGunA(message_obj *obj, int shot);   /* 0x496ae9 */
int __cdecl attackcraft_FireAssaultBoatGunB(message_obj *obj, int shot);   /* 0x496d21 */
int __cdecl attackcraft_FireWaveskimmerGun(message_obj *obj, int shot);   /* 0x496e3e */
void __cdecl attackcraft_UpdateGuns(ACRAFT_OBJECT_VARS *acraft, float dt);   /* 0x497022 */
void __cdecl attackcraft_AimTurrets(ACRAFT_OBJECT_VARS *acraft, float dt);   /* 0x49718c */
float __cdecl attackcraft_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x497aed */
float __cdecl attackcraft_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x497b92 */
void __cdecl attackcraft_UpdateRecoil(ACRAFT_OBJECT_VARS *acraft, float dt);   /* 0x497bf5 */
void __cdecl attackcraft_UpdateTurretNodes(ACRAFT_OBJECT_VARS *acraft, float dt);   /* 0x497cff */
void __cdecl attackcraft_UpdateBob(ACRAFT_OBJECT_VARS *acraft, float dt);   /* 0x498252 */
void __cdecl attackcraft_Explode(ACRAFT_OBJECT_VARS *acraft);   /* 0x498349 */
void __cdecl attackcraft_PlayExplosionSound(ACRAFT_OBJECT_VARS *acraft);   /* 0x4987ab */
void __cdecl convoy_Reset(void);   /* 0x498820 */
int __cdecl convoy_Handler(message_obj *obj, ushort msg, void *data);   /* 0x49882f */
void __cdecl convoy_InitAI(message_obj *obj, void *vars, void *data);   /* 0x499ae0 */
void __cdecl convoy_PlayExplosionSound(CONVOY_OBJECT_VARS *convoy);   /* 0x499e1a */
void __cdecl convoy_PlayHitSound(CONVOY_OBJECT_VARS *convoy);   /* 0x499eaf */
void __cdecl convoy_StopTurretSound(CONVOY_OBJECT_VARS *convoy);   /* 0x499f44 */
void __cdecl convoy_StartEngineSound(CONVOY_OBJECT_VARS *convoy);   /* 0x499f77 */
void __cdecl convoy_StopEngineSound(CONVOY_OBJECT_VARS *convoy);   /* 0x49a040 */
int __cdecl convoy_FireTransportGun(message_obj *obj, int shot);   /* 0x49a06d */
int __cdecl convoy_FireCargoGun(message_obj *obj, int shot);   /* 0x49a199 */
int __cdecl convoy_FireCombatGunB(message_obj *obj, int shot);   /* 0x49a2c5 */
int __cdecl convoy_FireCombatGunA(message_obj *obj, int shot);   /* 0x49a445 */
void __cdecl convoy_UpdateGuns(CONVOY_OBJECT_VARS *convoy, float dt);   /* 0x49a571 */
void __cdecl convoy_AimTurrets(CONVOY_OBJECT_VARS *convoy, float dt);   /* 0x49a67e */
float __cdecl convoy_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x49acae */
float __cdecl convoy_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x49ad53 */
void __cdecl convoy_StartTurretSound(CONVOY_OBJECT_VARS *convoy);   /* 0x49adb6 */
void __cdecl convoy_UpdateRecoil(CONVOY_OBJECT_VARS *convoy, float dt);   /* 0x49ae85 */
void __cdecl convoy_UpdateTurretNodes(CONVOY_OBJECT_VARS *convoy, float dt);   /* 0x49afa0 */
void __cdecl convoy_UpdateBob(CONVOY_OBJECT_VARS *convoy, float dt);   /* 0x49b336 */
int __cdecl genericdestroyable_Handler(message_obj *obj, ushort msg, void *data);   /* 0x49b430 */
void __cdecl genericdestroyable_PlaySound(GENERIC_OBJECT_VARS *generic, ushort fx_id);   /* 0x49c36e */
bool __cdecl genericdestroyable_CreateDestroyedInstance(message_obj *obj, GENERIC_OBJECT_VARS *generic);   /* 0x49c399 */
int __cdecl genericvehicle_Handler(message_obj *obj, ushort msg, void *data);   /* 0x49c5f0 */
void __cdecl genericvehicle_InitAI(message_obj *obj, void *vars, void *data);   /* 0x49d057 */
void __cdecl genericvehicle_PlayExplosionSound(GENV_OBJECT_VARS *genv);   /* 0x49d0e9 */
void __cdecl genericvehicle_PlayHitSound(GENV_OBJECT_VARS *genv);   /* 0x49d1dd */
void __cdecl genericvehicle_StartEngineSound(GENV_OBJECT_VARS *genv);   /* 0x49d2d1 */
void __cdecl genericvehicle_StopEngineSound(GENV_OBJECT_VARS *genv);   /* 0x49d404 */
void __cdecl genericvehicle_UpdateBob(GENV_OBJECT_VARS *genv, float dt);   /* 0x49d42e */
void __cdecl genericvehicle_Explode(GENV_OBJECT_VARS *genv);   /* 0x49d510 */
int __cdecl gunturret_Handler(message_obj *obj, ushort msg, void *data);   /* 0x49d9a0 */
void __cdecl gunturret_InitAI(message_obj *obj, void *vars, void *data);   /* 0x49efde */
void __cdecl gunturret_PlayExplosionSound(GTURRET_OBJECT_VARS *turret);   /* 0x49f2c8 */
void __cdecl gunturret_PlayHitSound(GTURRET_OBJECT_VARS *turret);   /* 0x49f2f0 */
void __cdecl gunturret_StopTurretSound(GTURRET_OBJECT_VARS *turret);   /* 0x49f318 */
int __cdecl gunturret_FireTwinLasers(message_obj *obj, int shot);   /* 0x49f345 */
int __cdecl gunturret_FireLaser(message_obj *obj, int shot);   /* 0x49f4a4 */
int __cdecl gunturret_FireMissiles(message_obj *obj, int shot);   /* 0x49f557 */
int __cdecl gunturret_FireLasersOrMissiles(message_obj *obj, int shot);   /* 0x49f97a */
void __cdecl gunturret_UpdateTarget(GTURRET_OBJECT_VARS *turret, float dt);   /* 0x49fea5 */
void __cdecl gunturret_AimTurret(GTURRET_OBJECT_VARS *turret, float dt);   /* 0x49fed5 */
float __cdecl gunturret_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4a02f4 */
float __cdecl gunturret_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4a0399 */
void __cdecl gunturret_StartTurretSound(GTURRET_OBJECT_VARS *turret);   /* 0x4a03fc */
void __cdecl gunturret_CreateDestroyedInstance(GTURRET_OBJECT_VARS *turret);   /* 0x4a0452 */
void __cdecl gunturret_UpdateRecoil(GTURRET_OBJECT_VARS *turret, float dt);   /* 0x4a0588 */
int __cdecl nondestructibles_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4a0630 */
void __cdecl nondestructibles_PlaySound(OBSTACLE_OBJECT_VARS *obstacle, ushort fx_id);   /* 0x4a0b21 */
void __cdecl nondestructibles_PlayHitSpeech(OBSTACLE_OBJECT_VARS *obstacle, DAMAGE_MSG *hit);   /* 0x4a0b4f */
int __cdecl objgenerator_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4a0bc0 */
int __cdecl powergenerator_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4a10e0 */
void __cdecl powergenerator_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4a2b81 */
void __cdecl powergenerator_ExplodePart(PGEN_OBJECT_VARS *pgen, uchar part);   /* 0x4a2c13 */
int __cdecl probedroid_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4a2fd0 */
void __cdecl probedroid_StartEngineSound(DROID_OBJECT_VARS *droid);   /* 0x4a41e3 */
void __cdecl probedroid_PlayHitSound(DROID_OBJECT_VARS *droid);   /* 0x4a4214 */
void __cdecl probedroid_PlayExplosionSound(DROID_OBJECT_VARS *droid);   /* 0x4a423c */
void __cdecl probedroid_PlaySplashSound(DROID_OBJECT_VARS *droid);   /* 0x4a4264 */
void __cdecl probedroid_PlayCollisionSound(DROID_OBJECT_VARS *droid);   /* 0x4a428c */
void __cdecl probedroid_UpdateProximitySound(DROID_OBJECT_VARS *droid, float dt);   /* 0x4a42b4 */
void __cdecl probedroid_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4a4394 */
int __cdecl probedroid_FireGun(message_obj *obj, int shot);   /* 0x4a44f8 */
void __cdecl probedroid_PlayFireSound(DROID_OBJECT_VARS *droid);   /* 0x4a4679 */
void __cdecl probedroid_UpdateTarget(DROID_OBJECT_VARS *droid, float dt);   /* 0x4a46a1 */
void __cdecl probedroid_UpdateGuns(DROID_OBJECT_VARS *droid, float dt);   /* 0x4a46d3 */
void __cdecl probedroid_ChooseDestination(DROID_OBJECT_VARS *droid);   /* 0x4a4707 */
void __cdecl probedroid_UpdateMovement(DROID_OBJECT_VARS *droid, float dt);   /* 0x4a4886 */
void __cdecl probedroid_UpdateHover(DROID_OBJECT_VARS *droid, float dt);   /* 0x4a4cc9 */
int __cdecl radardish_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4a4dc0 */
void __cdecl radardish_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4a5b00 */
void __cdecl radardish_PlayExplosionSound(RDISH_OBJECT_VARS *rdish);   /* 0x4a5bc0 */
void __cdecl radardish_PlayHitSound(RDISH_OBJECT_VARS *rdish);   /* 0x4a5be8 */
void __cdecl radardish_StopMotorSound(RDISH_OBJECT_VARS *rdish);   /* 0x4a5c10 */
void __cdecl radardish_AimDish(RDISH_OBJECT_VARS *rdish, float dt);   /* 0x4a5c3a */
float __cdecl radardish_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4a5ec5 */
float __cdecl radardish_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4a5f6a */
void __cdecl radardish_StartMotorSound(RDISH_OBJECT_VARS *rdish);   /* 0x4a5fcd */
int __cdecl shield_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4a6020 */
void __cdecl shield_InitFX(shield_fx *fx, object_inst *inst);   /* 0x4a69e5 */
void __cdecl shield_ApplyRipples(shield_fx *fx);   /* 0x4a6b8a */
void __cdecl shield_UpdateRipples(shield_fx *fx, float dt);   /* 0x4a6fbe */
void __cdecl shield_FreeFX(shield_fx *fx);   /* 0x4a7181 */
shield_ripple * __cdecl shield_GetFreeRipple(shield_fx *fx);   /* 0x4a7191 */
void __cdecl shield_InitRipple(shield_ripple *r, hal_rgba *colors, int num_colors);   /* 0x4a71d8 */
int __cdecl shield_AttachedHandler(message_obj *obj, ushort msg, void *data);   /* 0x4a7327 */
void __cdecl shield_LoadPalette(void);   /* 0x4a79e2 */
int __cdecl shuttle_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4a7a20 */
void __cdecl shuttle_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4a9295 */
int __cdecl shuttle_FireImpShuttleLasers(message_obj *obj, int shot);   /* 0x4a955e */
int __cdecl shuttle_FireLasers(message_obj *obj, int shot);   /* 0x4a971f */
int __cdecl shuttle_FireMissile(message_obj *obj, int shot);   /* 0x4a990e */
void __cdecl shuttle_PlayExplosionSound(SHUTTLE_OBJECT_VARS *shuttle);   /* 0x4a9a7a */
void __cdecl shuttle_PlayHitSound(SHUTTLE_OBJECT_VARS *shuttle);   /* 0x4a9ad7 */
void __cdecl shuttle_StartEngineSound(SHUTTLE_OBJECT_VARS *shuttle);   /* 0x4a9b34 */
void __cdecl shuttle_PlayWingsOpenSound(SHUTTLE_OBJECT_VARS *shuttle);   /* 0x4a9bb7 */
void __cdecl shuttle_PlayWingsCloseSound(SHUTTLE_OBJECT_VARS *shuttle);   /* 0x4a9bef */
void __cdecl shuttle_UpdateWings(SHUTTLE_OBJECT_VARS *shuttle, float dt);   /* 0x4a9c27 */
void __cdecl shuttle_ShootDown(SHUTTLE_OBJECT_VARS *shuttle, ushort weapon_id, ushort shooter_id, int weapon_kind);   /* 0x4a9d3f */
void __cdecl shuttle_UpdateFall(SHUTTLE_OBJECT_VARS *shuttle, float dt);   /* 0x4aa13e */
int __cdecl soundboxes_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4aa290 */
bool __cdecl soundboxes_UpdateBox(SOUNDBOX_OBJECT_VARS *soundbox, float dt);   /* 0x4aa410 */
void __cdecl soundboxes_InitInnerBox(SOUNDBOX_OBJECT_VARS *soundbox);   /* 0x4aa8e0 */
void __cdecl soundboxes_ResetBoxes(void);   /* 0x4aaa7e */
int __cdecl stormtrooper_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4aaaa0 */
void __cdecl stormtrooper_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4abb89 */
void __cdecl stormtrooper_PlayDeathSound(TROOPER_OBJECT_VARS *trooper);   /* 0x4abcc2 */
void __cdecl stormtrooper_PlayHitSound(TROOPER_OBJECT_VARS *trooper);   /* 0x4abcea */
int __cdecl stormtrooper_FireGun(message_obj *obj, int shot);   /* 0x4abd12 */
void __cdecl stormtrooper_UpdateTarget(TROOPER_OBJECT_VARS *trooper, float dt);   /* 0x4abdd2 */
void __cdecl stormtrooper_UpdateGuns(TROOPER_OBJECT_VARS *trooper, float dt);   /* 0x4abe16 */
void __cdecl stormtrooper_CheckFireCone(TROOPER_OBJECT_VARS *trooper, float dt);   /* 0x4abe94 */
void __cdecl stormtrooper_AimGun(TROOPER_OBJECT_VARS *trooper, float dt);   /* 0x4abf58 */
float __cdecl stormtrooper_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4ac2e3 */
float __cdecl stormtrooper_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4ac388 */
void __cdecl stormtrooper_SwitchInst(TROOPER_OBJECT_VARS *trooper, int running);   /* 0x4ac3eb */
int __cdecl tankdroid_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4ac490 */
void __cdecl tankdroid_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4ad304 */
void __cdecl tankdroid_PlayExplosionSound(TDROID_OBJECT_VARS *tdroid);   /* 0x4ad4bb */
void __cdecl tankdroid_PlayHitSound(TDROID_OBJECT_VARS *tdroid);   /* 0x4ad4e3 */
void __cdecl tankdroid_StopTurretSound(TDROID_OBJECT_VARS *tdroid);   /* 0x4ad50b */
void __cdecl tankdroid_StartEngineSound(TDROID_OBJECT_VARS *tdroid);   /* 0x4ad535 */
void __cdecl tankdroid_StopEngineSound(TDROID_OBJECT_VARS *tdroid);   /* 0x4ad570 */
int __cdecl tankdroid_FireGunA(message_obj *obj, int shot);   /* 0x4ad59d */
int __cdecl tankdroid_FireGun(message_obj *obj, int shot, int gun);   /* 0x4ad5b4 */
int __cdecl tankdroid_FireGunB(message_obj *obj, int shot);   /* 0x4ad797 */
void __cdecl tankdroid_UpdateTarget(TDROID_OBJECT_VARS *tdroid, float dt);   /* 0x4ad7ae */
void __cdecl tankdroid_UpdateGuns(TDROID_OBJECT_VARS *tdroid, float dt);   /* 0x4ad7fe */
void __cdecl tankdroid_AimGuns(TDROID_OBJECT_VARS *tdroid, float dt);   /* 0x4ad8fd */
float __cdecl tankdroid_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4add33 */
float __cdecl tankdroid_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4addd8 */
void __cdecl tankdroid_StartTurretSound(TDROID_OBJECT_VARS *tdroid);   /* 0x4ade3b */
void __cdecl tankdroid_UpdateRecoil(TDROID_OBJECT_VARS *tdroid, float dt);   /* 0x4ade82 */
int __cdecl technologyitem_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4adf40 */
int __cdecl tie_fighter_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4ae850 */
void __cdecl tie_fighter_StartEngineSound(TIE_OBJECT_VARS *tie);   /* 0x4afca0 */
void __cdecl tie_fighter_StartTccEngineSound(TIE_OBJECT_VARS *tie);   /* 0x4afce4 */
void __cdecl tie_fighter_PlayExplosionSound(TIE_OBJECT_VARS *tie);   /* 0x4afd28 */
void __cdecl tie_fighter_PlaySplashSound(TIE_OBJECT_VARS *tie);   /* 0x4afd50 */
void __cdecl tie_fighter_PlayTccExplosionSound(TIE_OBJECT_VARS *tie);   /* 0x4afd78 */
void __cdecl tie_fighter_PlayTccSplashSound(TIE_OBJECT_VARS *tie);   /* 0x4afda0 */
void __cdecl tie_fighter_PlayHitSound(TIE_OBJECT_VARS *tie);   /* 0x4afdc8 */
void __cdecl tie_fighter_PlayTccHitSound(TIE_OBJECT_VARS *tie);   /* 0x4afdf0 */
void __cdecl tie_fighter_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4afe18 */
int __cdecl tie_fighter_FireGun(message_obj *obj, int shot);   /* 0x4aff2d */
void __cdecl tie_fighter_PlayLaserSound(TIE_OBJECT_VARS *tie);   /* 0x4b031c */
void __cdecl tie_fighter_PlayTccLaserSound(TIE_OBJECT_VARS *tie);   /* 0x4b0344 */
void __cdecl tie_fighter_UpdateFall(TIE_OBJECT_VARS *tie, float dt);   /* 0x4b036c */
void __cdecl tie_fighter_UpdateBombs(TIE_OBJECT_VARS *tie, float dt);   /* 0x4b0520 */
void __cdecl tie_fighter_PlayBombSound(TIE_OBJECT_VARS *tie);   /* 0x4b071f */
void __cdecl tie_fighter_Die(TIE_OBJECT_VARS *tie, ushort shot, ushort shooter, int weapon);   /* 0x4b0747 */
void __cdecl tie_fighter_PlayDeathSound(TIE_OBJECT_VARS *tie);   /* 0x4b0bb9 */
int __cdecl train_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4b0c10 */
void __cdecl train_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4b2421 */
void __cdecl train_PlayExplosionSound(TRAIN_OBJECT_VARS *train);   /* 0x4b2916 */
void __cdecl train_PlayHitSound(TRAIN_OBJECT_VARS *train);   /* 0x4b293e */
void __cdecl train_PlayIonHitSound(TRAIN_OBJECT_VARS *train);   /* 0x4b2966 */
void __cdecl train_StopTurretSound(TRAIN_OBJECT_VARS *train);   /* 0x4b298e */
void __cdecl train_StartEngineSound(TRAIN_OBJECT_VARS *train);   /* 0x4b29ca */
void __cdecl train_StopEngineSound(TRAIN_OBJECT_VARS *train);   /* 0x4b2a79 */
int __cdecl train_FireEngineGunA(message_obj *obj, int shot);   /* 0x4b2ab5 */
int __cdecl train_FireEngineGunB(message_obj *obj, int shot);   /* 0x4b2c02 */
int __cdecl train_FireEngineMissile(message_obj *obj, int shot);   /* 0x4b2d49 */
int __cdecl train_FireDefenseGunA(message_obj *obj, int shot);   /* 0x4b2e96 */
int __cdecl train_FireDefenseGun(message_obj *obj, int shot, int gun);   /* 0x4b2ead */
int __cdecl train_FireDefenseGunB(message_obj *obj, int shot);   /* 0x4b323a */
int __cdecl train_FireDefenseMissile(message_obj *obj, int shot);   /* 0x4b3251 */
void __cdecl train_UpdateGuns(TRAIN_OBJECT_VARS *train, float dt);   /* 0x4b33f5 */
void __cdecl train_AimTurrets(TRAIN_OBJECT_VARS *train, float dt);   /* 0x4b385e */
float __cdecl train_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4b4312 */
float __cdecl train_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4b43b7 */
void __cdecl train_StartTurretSound(TRAIN_OBJECT_VARS *train);   /* 0x4b441a */
void __cdecl train_AimEngineGuns(TRAIN_OBJECT_VARS *train, float dt);   /* 0x4b4473 */
void __cdecl train_UpdateRecoil(TRAIN_OBJECT_VARS *train, float dt);   /* 0x4b49d4 */
void __cdecl train_FindLinkIDs(TRAIN_OBJECT_VARS *train);   /* 0x4b4ace */
void __cdecl train_DerailDeadCoaches(TRAIN_OBJECT_VARS *train);   /* 0x4b4e00 */
void __cdecl train_UpdateTurretNodes(TRAIN_OBJECT_VARS *train, float dt);   /* 0x4b4ee8 */
bool __cdecl train_UpdateFall(TRAIN_OBJECT_VARS *train, float dt);   /* 0x4b5453 */
void __cdecl train_CreateDestroyedInstance(TRAIN_OBJECT_VARS *train);   /* 0x4b56a5 */
void __cdecl train_StartSmoke(TRAIN_OBJECT_VARS *train);   /* 0x4b5760 */
void __cdecl train_HandleDamage(TRAIN_OBJECT_VARS *train);   /* 0x4b5910 */
void __cdecl train_UpdateBob(TRAIN_OBJECT_VARS *train, float dt);   /* 0x4b5915 */
void __cdecl train_PlayHitSpeech(TRAIN_OBJECT_VARS *train, DAMAGE_MSG *hit);   /* 0x4b59a0 */
int __cdecl wingmen_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4b5ac0 */
void __cdecl wingmen_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4b6930 */
void __cdecl wingmen_SetupGun(WINGMAN_OBJECT_VARS *wman);   /* 0x4b6abe */
void __cdecl wingmen_PlayHitSound(WINGMAN_OBJECT_VARS *wman);   /* 0x4b6de6 */
void __cdecl wingmen_PlayCollisionSound(WINGMAN_OBJECT_VARS *wman);   /* 0x4b6e0e */
int __cdecl wingmen_FireXwing(message_obj *obj, int shot);   /* 0x4b6e36 */
bool __cdecl wingmen_FireWeapon(WINGMAN_OBJECT_VARS *wman, obj_common *from, int unused, int weapon);   /* 0x4b6ffb */
int __cdecl wingmen_FireYwing(message_obj *obj, int shot);   /* 0x4b727e */
int __cdecl wingmen_FireAwing(message_obj *obj, int shot);   /* 0x4b7488 */
int __cdecl wingmen_FireVwing(message_obj *obj, int shot);   /* 0x4b7567 */
int __cdecl wingmen_FireSpeeder(message_obj *obj, int shot);   /* 0x4b7646 */
int __cdecl wingmen_FireFalcon(message_obj *obj, int shot);   /* 0x4b7714 */
int __cdecl wingmen_FireTie(message_obj *obj, int shot);   /* 0x4b781d */
int __cdecl wingmen_FireT16(message_obj *obj, int shot);   /* 0x4b7827 */
void __cdecl wingmen_PlaySpeech(WINGMAN_OBJECT_VARS *wman, float dt, int event);   /* 0x4b7906 */
void __cdecl wingmen_CreateCrashSmoke(WINGMAN_OBJECT_VARS *wman);   /* 0x4b80f4 */
int __cdecl wingmen_UpdateCrash(WINGMAN_OBJECT_VARS *wman, float dt);   /* 0x4b83d4 */
void __cdecl wingmen_PlayCrashSound(WINGMAN_OBJECT_VARS *wman);   /* 0x4b88d8 */
void __cdecl wingmen_PlayExplosionSound(WINGMAN_OBJECT_VARS *wman);   /* 0x4b8900 */
void __cdecl wingmen_UpdateWings(WINGMAN_OBJECT_VARS *wman, float dt);   /* 0x4b8928 */
void __cdecl wingmen_StopWingSound(WINGMAN_OBJECT_VARS *wman);   /* 0x4b8b10 */
void __cdecl worlddevastator_Reset(void);   /* 0x4b8b60 */
void __cdecl worlddevastator_CreateVortices(WDEV_OBJECT_VARS *wdev, object_inst *inst);   /* 0x4b8b6c */
int __cdecl worlddevastator_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4b8fa2 */
void __cdecl worlddevastator_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4ba556 */
void __cdecl worlddevastator_PlayExplosionSound(WDEV_OBJECT_VARS *wdev);   /* 0x4ba736 */
void __cdecl worlddevastator_CreateChildren(WDEV_OBJECT_VARS *wdev);   /* 0x4ba75e */
void __cdecl worlddevastator_UpdateBob(WDEV_OBJECT_VARS *wdev, float dt);   /* 0x4bac53 */
void __cdecl worlddevastator_ApplyVacuum(WDEV_OBJECT_VARS *wdev, float dt);   /* 0x4bad35 */
void __cdecl worlddevastator_UpdateDamageTilt(WDEV_OBJECT_VARS *wdev, float dt);   /* 0x4bae1b */
void __cdecl worlddevastator_UpdateFall(WDEV_OBJECT_VARS *wdev, float dt);   /* 0x4bb603 */
void __cdecl worlddevastator_PlayCrashSound(WDEV_OBJECT_VARS *wdev);   /* 0x4bb7e2 */
void __cdecl worlddevastator_CreateLandingDust(WDEV_OBJECT_VARS *wdev);   /* 0x4bb82d */
void __cdecl worlddevastator_CreateDustEmitter(hal_vec3 *pos);   /* 0x4bb9dc */
void __cdecl worlddevastator_UpdateCrashed(WDEV_OBJECT_VARS *wdev, float dt);   /* 0x4bbb40 */
void __cdecl worlddevastator_SpawnVacuumDebris(WDEV_OBJECT_VARS *wdev);   /* 0x4bbca5 */
int __cdecl worlddevastator_DebrisHandler(message_obj *obj, ushort msg, void *data);   /* 0x4bc353 */
int __cdecl worlddevastator_GunHandler(message_obj *obj, ushort msg, void *data);   /* 0x4bc67c */
void __cdecl worlddevastator_InitGunAI(message_obj *obj, void *vars, void *data);   /* 0x4bdf56 */
int __cdecl worlddevastator_FireTpt(message_obj *obj, int shot);   /* 0x4be329 */
int __cdecl worlddevastator_FireSdh(message_obj *obj, int shot);   /* 0x4be4dc */
int __cdecl worlddevastator_FireSpt(message_obj *obj, int shot);   /* 0x4be68f */
int __cdecl worlddevastator_FireBtg(message_obj *obj, int shot);   /* 0x4be7a7 */
int __cdecl worlddevastator_FireBtm(message_obj *obj, int shot);   /* 0x4be8a4 */
void __cdecl worlddevastator_AimGun(WDEV_GUN_OBJECT_VARS *wgun, float dt);   /* 0x4beb1d */
float __cdecl worlddevastator_GetYaw(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4beed3 */
float __cdecl worlddevastator_GetPitch(hal_vec3 *ref, hal_vec3 *dir);   /* 0x4bef78 */
bool __cdecl worlddevastator_IsTargetInGunCone(WDEV_GUN_OBJECT_VARS *wgun);   /* 0x4befdb */
void __cdecl worlddevastator_UpdateGunRecoil(WDEV_GUN_OBJECT_VARS *wgun, float dt);   /* 0x4bf088 */
int __cdecl worlddevastator_ShldGenHandler(message_obj *obj, ushort msg, void *data);   /* 0x4bf142 */
void __cdecl worlddevastator_InitShldGenAI(message_obj *obj, void *vars, void *data);   /* 0x4bf9a0 */
int __cdecl worlddevastator_VortexHandler(message_obj *obj, ushort msg, void *data);   /* 0x4bf9f8 */
bool __cdecl worldobjects_LoadDatFileAssets(void);   /* 0x4c0100 */
bool __cdecl worldobjects_FreeDatFileAssets(void);   /* 0x4c0caf */
ushort __cdecl worldobjects_CreateObject(void *param);   /* 0x4c0cb6 */
ushort __cdecl worldobjects_CreateClone(OBJGEN_NEW_MSG *nm);   /* 0x4c1145 */
int __cdecl worldobjects_GetGridPlacement(void *p, int difficulty);   /* 0x4c12c3 */
int __cdecl worldobjects_Validate(void *param);   /* 0x4c1435 */
void __cdecl worldobjects_SetFlagAndModCounters(int Flag, int State, int Counter, int Amount, int Counter2, int Amount2);   /* 0x4c1717 */
void __cdecl worldobjects_ApplyTriggerEvent(void *sphere, bool enter);   /* 0x4c17fd */
int __cdecl yachts_Handler(message_obj *obj, ushort msg, void *data);   /* 0x4c19d0 */
void __cdecl yachts_InitAI(message_obj *obj, void *vars, void *data);   /* 0x4c2927 */
void __cdecl yachts_PlayExplosionSound(YACHT_OBJECT_VARS *yacht);   /* 0x4c2afd */
void __cdecl yachts_PlayHitSound(YACHT_OBJECT_VARS *yacht);   /* 0x4c2b25 */
void __cdecl yachts_PlayIonHitSound(YACHT_OBJECT_VARS *yacht);   /* 0x4c2b4d */
void __cdecl yachts_PlayDisabledSound(YACHT_OBJECT_VARS *yacht);   /* 0x4c2b75 */
void __cdecl yachts_StartEngineSound(YACHT_OBJECT_VARS *yacht);   /* 0x4c2b9d */
void __cdecl yachts_UpdateRocking(YACHT_OBJECT_VARS *yacht, float dt);   /* 0x4c2bd8 */
void __cdecl explosions_CreateDefaultExplosion(hal_vec3 *pos);   /* 0x4c2d50 */
int __cdecl explosions_ExplosionHandler(message_obj *obj, ushort msg, void *data);   /* 0x4c2da8 */
void __cdecl explosions_CreateExplosion(hal_vec3 *pos, float size);   /* 0x4c300b */
void __cdecl explosions_CreateIonExplosion(hal_vec3 *pos, float size);   /* 0x4c3068 */
int __cdecl explosions_IonExplosionHandler(message_obj *obj, ushort msg, void *data);   /* 0x4c30dc */
void __cdecl explosions_CreateColoredIonExplosion(hal_vec3 *pos, float size, float end_size, uchar *color);   /* 0x4c3534 */
void __cdecl explosions_CreateSmokeExplosion(hal_vec3 *pos, float size, hal_rgba *color);   /* 0x4c359b */
int __cdecl explosions_SmokeExplosionHandler(message_obj *obj, ushort msg, void *data);   /* 0x4c35f8 */
void __cdecl explosions_LoadTextures(void);   /* 0x4c38ca */
ushort __cdecl weapons_FindNearestHit(obj_common *common, float dt, ushort ignore, ushort group, ray_hit *hit);   /* 0x4c3a70 */
ushort __cdecl weapons_FindFirstHit(obj_common *common, ushort self, float dt, ushort ignore, ushort group, ray_hit *hit);   /* 0x4c3b73 */
void __cdecl weapons_CreateExplosionLight(hal_vec3 *pos);   /* 0x4c3c64 */
void __cdecl weapons_CreateExplosionLightColor(hal_vec3 *pos, int color);   /* 0x4c3cc8 */
ushort __cdecl weapons_Fire(int type, ushort owner, obj_common *launch, hal_vec3 *scale, short light, float speed, float power);   /* 0x4c3d33 */
int __cdecl weapons_LaserHandler(message_obj *obj, ushort msg, void *data);   /* 0x4c418f */
void __cdecl weapons_UpdateLaserHoming(LASER_VARS *laser, float dt);   /* 0x4c546f */
int __cdecl weapons_BombHandler(message_obj *obj, ushort msg, void *data);   /* 0x4c56d3 */
void __cdecl weapons_ApplyBlastDamage(BOMB_VARS *wv, ushort hit);   /* 0x4c619b */
void __cdecl weapons_LoadTieBombSprite(void);   /* 0x4c6313 */
void __cdecl weapons_Init(void);   /* 0x4c632f */
void __cdecl weapons_Exit(void);   /* 0x4c64c8 */
int __cdecl weapons_TestHitAhead(player_craft *cv, int unused, hal_vec3 *hit_dir, ushort group);   /* 0x4c64e4 */
int __cdecl wpn_missile_Handler(message_obj *missile, ushort msg, void *data);   /* 0x4c6630 */
void __cdecl wpn_missile_StopWarningSound(MISSILE_VARS *mv);   /* 0x4c7657 */
void __cdecl wpn_missile_UpdateHoming(MISSILE_VARS *mv, hal_vec3 *targetPos, float dt);   /* 0x4c767b */
void __cdecl wpn_missile_UpdateWarningSound(MISSILE_VARS *mv, float dist, float dt);   /* 0x4c7bfc */
void __cdecl wpn_missile_StartWarningSound(MISSILE_VARS *mv);   /* 0x4c7c8c */
void __cdecl wpn_missile_UpdateFall(MISSILE_VARS *mv, float dt);   /* 0x4c7cd0 */
bool __cdecl wpn_missile_Split(MISSILE_VARS *mv, float dt);   /* 0x4c7ec5 */
int __cdecl wpn_missile_FindTargets(obj_common *common, int count, float maxRange, float angle, ushort *ids);   /* 0x4c80f7 */
void __cdecl wpn_missile_InitSndSlots(void);   /* 0x4c81cd */
int __cdecl lngm_Load(char *file);   /* 0x4c8210 */
int __cdecl lngm_CompareKeys(void *a, void *b);   /* 0x4c84c9 */
void __cdecl lngm_Free(void);   /* 0x4c84e2 */
char * __cdecl lngm_Translate(char *text);   /* 0x4c8516 */
int __cdecl lngm_UnescapeString(char *dst, char *src);   /* 0x4c863d */
float __cdecl hmap_GetHeight(float x, float z, void *reserved, ray_hit *hit);   /* 0x4c8ba0 */
float __cdecl hmap_GetHeightSmooth(float x, float z, void *reserved, ray_hit *hit);   /* 0x4c8fb1 */
int __cdecl hmap_CastRay(hal_vec3 *origin, hal_vec3 *ray, void *reserved, ray_hit *hit);   /* 0x4c9973 */
float __cdecl hmap_IntersectTile(float x, float y, float z, float dx, float dy, float dz, hmp_tile *tile);   /* 0x4ca507 */
int __cdecl hmap_IsLiquid(float x, float z, void *reserved);   /* 0x4ca7e6 */
void __cdecl l3d_AddMapNode(void *l3dParam, hal_vec3 *pos);   /* 0x4ca9d0 */
l3d_dat * __cdecl l3d_LoadDatFile(char *level);   /* 0x4cab56 */
void __cdecl l3d_FreeDatFile(void);   /* 0x4cba16 */
void * __cdecl l3d_Find(char *name);   /* 0x4cba48 */
void * __cdecl l3d_FindInDat(l3d_dat *dat, char *name);   /* 0x4cba60 */
l3d_spline * __cdecl l3d_FindSplineInDat(l3d_dat *dat, hal_spline *spline, char *name);   /* 0x4cbb36 */
void __cdecl l3d_CreateObjectsAtView(void);   /* 0x4cbb8e */
void __cdecl l3d_CreateObjectsAt(hal_vec3 *pos);   /* 0x4cbbcc */
int __cdecl l3d_IsObjectInRange(obj_common *obj);   /* 0x4cc03b */
int __cdecl l3d_IsInRange(hal_vec3 *view, hal_vec3 *pos);   /* 0x4cc0a3 */
int __cdecl l3d_StaticHandler(message_obj *obj, ushort msg, void *data);   /* 0x4cc0fc */
int __cdecl trigger_UpdateSpheres(obj_common *common, float dt, ushort *spheres);   /* 0x4cc520 */
void __cdecl trigger_BuildSphereLists(void **records, int count);   /* 0x4cc6f5 */
int __cdecl sky_Handler(message_obj *obj, ushort msg, void *param);   /* 0x4cc990 */
void __cdecl sky_CreateClouds(sky_vars *sv);   /* 0x4cd254 */
void __cdecl sky_DrawClouds(hal_node **list, hal_view *view, sky_vars *sv, obj_common *cam, hal_vec3 *center);   /* 0x4cd807 */
void __cdecl sky_BuildHorizon(sky_vars *sv);   /* 0x4cdf16 */
void __cdecl sky_LinkPieMeshes(obj_common *cam, sky_vars *sv);   /* 0x4ce8d0 */
void __cdecl sky_PlaceMoon(hal_vec3 *pos, float height_div, float pitch, float yaw, float roll);   /* 0x4cea38 */
void __cdecl sky_AddHorizonRects(DRAW_MSG *draw, sky_vars *sv, obj_common *cam);   /* 0x4ceb01 */
void __cdecl tile_cache_Init(int count);   /* 0x4cf5e0 */
void __cdecl tile_cache_Exit(void);   /* 0x4cf964 */
void __cdecl FUN_004cf997(int unused);   /* 0x4cf997 */
void __cdecl FUN_004cf99c(void);   /* 0x4cf99c */
void __cdecl FUN_004cf9a1(void);   /* 0x4cf9a1 */
tile_cache_tile * __cdecl tile_cache_GetTile(int x, int z, int use_cached);   /* 0x4cf9a6 */
tile_cache_tile * __cdecl tile_cache_GetOutsideTile(int x, int z);   /* 0x4cfe84 */
void __cdecl tile_cache_TouchTile(tile_cache_tile *tile, float priority);   /* 0x4d01ca */
void __cdecl tile_cache_AgeTiles(void);   /* 0x4d079b */
void __cdecl tile_light_CalcCornerNormals(tile_cache_tile *tile, struct world_hmap *hmap);   /* 0x4d0920 */
int __cdecl tile_light_FreeNormals(void);   /* 0x4d0d89 */
void __cdecl tile_light_CalcMidNormals(tile_cache_tile *tile, struct world_hmap *hmap);   /* 0x4d0eba */
void __cdecl tile_light_CalcFineNormals(tile_cache_tile *tile, struct world_hmap *hmap);   /* 0x4d139e */
void __cdecl tile_light_LightTile(tile_cache_tile *tile);   /* 0x4d1d3b */
void __cdecl tile_light_LightVertex(hal_rgba *color, D3DVECTOR *normal, hmp_light **lights, float x, float y, float z);   /* 0x4d27e1 */
int __cdecl tile_light_LinkHmpLight(hmp_light *light, int);   /* 0x4d2ba7 */
void __cdecl tile_light_SetTileColors(tile_cache_tile *draw);   /* 0x4d3101 */
void __cdecl tile_light_UpdateTileColors(tile_cache_tile *tile);   /* 0x4d3205 */
void __cdecl tile_light_AddVertexLights(hal_rgba *color, D3DVECTOR *normal, DLIGHT_VARS **lights, hal_rgba *base, float x, float y, float z);   /* 0x4d3e73 */
int __cdecl tile_light_DLightHandler(message_obj *obj, ushort msg, void *data);   /* 0x4d40e1 */
void __cdecl tile_light_LinkLight(DLIGHT_VARS *dlight, ushort *nodes);   /* 0x4d4774 */
void __cdecl world_FixLod2Area(float x0, float x1, float z0, float z1);   /* 0x4d4c90 */
void __cdecl world_FixLod1Area(float x0, float x1, float z0, float z1);   /* 0x4d4e2b */
int __cdecl world_Handler(message_obj *obj, ushort msg, void *param);   /* 0x4d4fc6 */
hal_hmtile * __cdecl world_BuildVisibleTiles(hal_vec3 *origin, hal_hmtile **faces, float fov);   /* 0x4d5543 */
void __cdecl world_AgeTileCache(void);   /* 0x4d57d2 */
void __cdecl world_ScanViewVolume(hal_vec3 *volume);   /* 0x4d57dc */
void __cdecl world_ScanTriangle(hal_vec3 *a, hal_vec3 *b, hal_vec3 *c, float scale);   /* 0x4d5b20 */
int __cdecl world_ScanMinEdge(hal_vec3 *from, hal_vec3 *to, int row);   /* 0x4d616a */
int __cdecl world_ScanMaxEdge(hal_vec3 *from, hal_vec3 *to, int row);   /* 0x4d62b4 */
world_sorted_tile * __cdecl world_CollectVisibleTiles(hal_vec3 *view_tile, hal_vec3 *origin);   /* 0x4d63ff */
int __cdecl world_SetTileLods(world_sorted_tile *sorted, hal_hmtile **near_faces);   /* 0x4d6a50 */
void __cdecl world_BlendTileEdges(void);   /* 0x4d72e8 */
void __cdecl world_LoadLevel(int num_tiles);   /* 0x4d7be6 */
int __cdecl world_LoadLevelHmp(int skip_lights, char *level, char *unused);   /* 0x4d7dd9 */
void __cdecl world_InitMapNodes(int count);   /* 0x4d8948 */
void __cdecl world_UnloadLevel(void);   /* 0x4d8a11 */
void __cdecl world_ExitMapNodes(void);   /* 0x4d8a6f */
void __cdecl world_SetViewScale(float scale);   /* 0x4d8a7f */
void __cdecl world_SetViewDists(float dist_cam_hi, float dist_cam_lo);   /* 0x4d8a8c */
void __cdecl world_SetLodDists(float *dists);   /* 0x4d8aa2 */
void __cdecl world_UpdateViewDist(hal_view *view);   /* 0x4d8aaf */
ushort __cdecl world_pc_GetTextureMaterial(world_pc_text *texts, ushort *mat_ids, int num);   /* 0x4d8bc0 */
void __cdecl world_pc_LoadTextures(struct world_hmap *hmap, uint tex_count, char *res_name);   /* 0x4d8c87 */
void __cdecl world_water_Init(struct world_hmap *hmap, int tile_count);   /* 0x4d8e50 */
void __cdecl world_water_Update(float dt);   /* 0x4d92a3 */
void __cdecl world_water_SetTileHeights(tile_cache_tile *tile);   /* 0x4d9713 */
hal_rgba * __cdecl world_water_GetTileColors(tile_cache_tile *tile);   /* 0x4d98ed */
void __cdecl world_water_InitTexAnims(uint tex_count);   /* 0x4d99bc */
void __cdecl world_water_AnimateTextures(float dt);   /* 0x4d9b71 */
uint __cdecl world_water_GetTexAnimFrames(int anim, ushort **frames);   /* 0x4d9ceb */
obj_common * __cdecl add_craft_GetPlayerPos(int player);   /* 0x4d9d30 */
obj_common * __cdecl add_craft_GetPlayerCommon(int player);   /* 0x4d9d43 */
int __cdecl add_craft_GetPlayerCraft(int player);   /* 0x4d9d56 */
ushort * __cdecl add_craft_GetPlayerSpheres(int player);   /* 0x4d9d6a */
ushort __cdecl add_craft_GetPlayerID(int player);   /* 0x4d9d7d */
int __cdecl add_craft_CheckKoelschHMT(int result);   /* 0x4d9d92 */
byte __cdecl ReadRegistryValue(void *lpData, char *lpValueName, DWORD cbData);   /* 0x4d9f40 */
int __cdecl WriteRegistryValue(void *lpData, LPCSTR lpValueName, DWORD cbData);   /* 0x4da085 */
void __cdecl CopySettings(boot_config *dst, boot_config src);   /* 0x4da1db */
void __cdecl ApplyStartResolution(void);   /* not in the original */
void __cdecl ApplySettingsToGame(void);   /* 0x4da20b */
void __cdecl CopySettingsFromGame(void);   /* 0x4da4d6 */
void __cdecl ResetSettingsToDefaults(int unused);   /* 0x4da5bb */
void __cdecl AssignPlayerSlotId(int player);   /* 0x4da7fc */
void __cdecl InitFettDefaults(void);   /* 0x4da876 */
void __cdecl FindResModes(void);   /* not in the original */
void __cdecl AddResMode(int width, int height);   /* not in the original */
void __cdecl AddScriptConstants(void);   /* 0x4daa83 */
void __cdecl GetPlayerData(int item, int player, int field, void *dst);   /* 0x4daaa2 */
int __cdecl CountMedals(saved_game save, uchar medal_type);   /* 0x4dac3a */
void __cdecl SetPlayerData(int item, int player, int field, char *value);   /* 0x4dac97 */
void __cdecl ClonePlayer(int dst, int src, bool assign_slot, char *name);   /* 0x4daf0c */
void __cdecl DeletePlayer(int player);   /* 0x4dafd6 */
void __cdecl SaveCurrentPlayer(void);   /* 0x4db037 */
void __cdecl BackupFile(_TSCHAR__ACCESS *src, _TSCHAR__ACCESS *dst);   /* 0x4db1df */
void __cdecl LoadPlayers(void);   /* 0x4db2df */
void __cdecl GetPlayerLoadOrder(int *slots);   /* 0x4db616 */
bool __cdecl LoadPlayer(int player, _TSCHAR__ACCESS *file);   /* 0x4db751 */
bool __cdecl SavePlayer(int player, _TSCHAR__ACCESS *file);   /* 0x4db8c4 */
bool __cdecl SaveHighScores(void);   /* 0x4dba0b */
bool __cdecl LoadHighScores(void);   /* 0x4dbad0 */
char * __cdecl GetVDEVICE(void);   /* 0x4dbb95 */
void __cdecl TestVolume(int group, int volume, int play_sample);   /* 0x4dbbc5 */
int __cdecl GetNumResModes(void);   /* 0x4dbc42 */
int __cdecl GetResModeInfo(int index, char *, int *mode);   /* 0x4dbc4c */
int __cdecl GetCheatName(int index, char *dst);   /* 0x4dbcff */
bool __cdecl AddCheat(char *code);   /* 0x4dbd78 */
bool __cdecl RemoveCheat(char *code);   /* 0x4dbe0f */
bool __cdecl IsFastGlideMachine(void);   /* 0x4dbea7 */
void __cdecl FettMain_StartupFett(void);   /* 0x4dbf00 */
void __cdecl FettMain_ShutdownFett(void);   /* 0x4dc052 */
ushort __cdecl FettMain_FruteLoop(uint load_flags, uint free_flags);   /* 0x4dc09a */
void __cdecl FettMain_FreeResources(uint mask);   /* 0x4dc4d8 */
void __cdecl FettMain_LoadResources(uint mask);   /* 0x4dc54e */
int __cdecl IsGameInProgress(void);   /* 0x4dc5d7 */
void __cdecl video_CreateTileLayer(void);   /* 0x4dc5f0 */
void __cdecl video_DrawTileLayer(void);   /* 0x4dc896 */
void __cdecl video_FreeTileLayer(void);   /* 0x4dc91a */
int __cdecl game_module_initialize(LecShare_ServiceTable *lecshare, char *);   /* 0x4dc980 */
void __cdecl game_module_terminate(void);   /* 0x4dc9c1 */
int __cdecl game_module_startup(void);   /* 0x4dc9e7 */
void __cdecl game_module_shutdown(void);   /* 0x4dca03 */
int __cdecl game_start_game(void);   /* 0x4dca08 */
int __cdecl game_pause_game(void);   /* 0x4dca3a */
int __cdecl game_get_saved_games(void *p1);   /* 0x4dca6c */
int __cdecl game_set_saved_game(int p1, int p2, int p3);   /* 0x4dca73 */
int __cdecl game_get_high_scores(void *p1);   /* 0x4dca7a */
int __cdecl game_set_high_score(int p1, int p2, int p3, int p4);   /* 0x4dca81 */
int __cdecl game_get_game_data(int kind, int p2, int p3, int p4, void *dst);   /* 0x4dca88 */
int __cdecl game_set_game_data(int kind, int p2, int p3, int p4, int value);   /* 0x4dcf42 */
int __cdecl ApplicationRun(int argc, char **argv);   /* 0x4dd07c */
int __cdecl game_quit_game(void);   /* 0x4dd0c4 */
int __cdecl UpdateExplanationLine(char *name);   /* 0x4dd0d2 */
void __cdecl CapitalizeWords(char *text);   /* 0x4dd400 */
int __cdecl EnableExplanationLine(int state);   /* 0x4dd46b */
int __cdecl GotoCredits(void);   /* 0x4dd47a */
int __cdecl GotoBiographies(void);   /* 0x4dd498 */
int __cdecl GotoHighScores(void);   /* 0x4dd4b6 */
void __cdecl pc_cifr_ResetProject(cifr_project *proj);   /* 0x4dd500 */
void __cdecl pc_cifr_ReleaseProject(cifr_project *proj);   /* 0x4dd5ec */
int __cdecl pc_cifr_LoadProject(cifr_project *proj, char *file_name, int *name_index_last, char **names);   /* 0x4dd62f */
int __cdecl pc_cifr_CreateProjectEffects(cifr_project *proj);   /* 0x4dd70c */
int __cdecl pc_cifr_ReleaseProjectEffects(cifr_project *proj);   /* 0x4dd7a2 */
bool __cdecl pc_cifr_CreateEffect(cifr_effect *e, char *name, void *project);   /* 0x4dd82e */
bool __cdecl pc_cifr_ReleaseEffect(cifr_effect *e, void *project);   /* 0x4dd9ae */
int __cdecl pc_cifr_StartEffect(cifr_effect *e, bool restart);   /* 0x4dd9f3 */
bool __cdecl pc_cifr_StopEffect(cifr_effect *e);   /* 0x4ddaa0 */
bool __cdecl pc_cifr_IsEffectPlaying(cifr_effect *e);   /* 0x4ddb17 */
int __cdecl pc_cifr_GetDirection(cifr_effect *e);   /* 0x4ddba3 */
int __cdecl pc_cifr_SetDirection(cifr_effect *e, int direction, bool start);   /* 0x4ddbd6 */
int __cdecl pc_cifr_GetGain(cifr_effect *e);   /* 0x4ddcb9 */
int __cdecl pc_cifr_SetGain(cifr_effect *e, int gain, bool start);   /* 0x4ddceb */
int __cdecl pc_cifr_GetDuration(cifr_effect *e);   /* 0x4dddc8 */
int __cdecl pc_cifr_SetDuration(cifr_effect *e, int duration, bool start);   /* 0x4dddfa */
void * __cdecl pc_cifr_GetTypeParams(cifr_effect *e);   /* 0x4dded0 */
bool __cdecl pc_cifr_SetTypeParams(cifr_effect *e, uint dwSize, void *src, bool start);   /* 0x4ddefa */
bool __cdecl pc_cifr_GetEffectGuid(cifr_effect *e, GUID *guid);   /* 0x4ddfe8 */
void __cdecl pc_cifr_ResetEffectDesc(cifr_effect *e);   /* 0x4de035 */
bool __cdecl pc_cifr_LoadCraftEffects(int craft);   /* 0x4de0e0 */
bool __cdecl pc_cifr_PlayEffect(uint id, int gain, int direction, int duration, byte axes);   /* 0x4de1dd */
bool __cdecl pc_cifr_StopEffectById(uint id);   /* 0x4de3ae */
void __cdecl pc_cifr_StopAllEffects(void);   /* 0x4de423 */
int __cdecl pc_cifr_FindEffectSlot(uint id);   /* 0x4de45d */
int __cdecl pc_cifr_CompareSlotEffect(int slot, uint id);   /* 0x4de49f */
bool __cdecl pc_cifr_PrepareEffect(uint id, bool force);   /* 0x4de53a */
bool __cdecl pc_cifr_SetConditionCoefficient(uint id, int coefficient);   /* 0x4de601 */
void __cdecl pc_cifr_ClampAxes(byte axes, int id);   /* 0x4de6de */
int __cdecl lv0_Init(void);   /* 0x4dec60 */
int __cdecl lv0_Restart(void);   /* 0x4ded52 */
int __cdecl lv0_CheckComplexObjectives(float dt);   /* 0x4ded59 */
int __cdecl lv0_CalculateFriendliesSaved(void);   /* 0x4df3d7 */
void __cdecl lv0_PlayR2_03(void);   /* 0x4df40f */
void __cdecl lv0_SetCounter115(void);   /* 0x4df44a */
int __cdecl lv1_Init(void);   /* 0x4df460 */
int __cdecl lv1_Restart(void);   /* 0x4df55d */
int __cdecl lv1_CalculateFriendliesSaved(void);   /* 0x4df564 */
int __cdecl lv1_CheckComplexObjectives(float dt);   /* 0x4df5a8 */
void __cdecl lv1_PlayCM15I10(void);   /* 0x4df60d */
void __cdecl lv1_PlayGR12I05(void);   /* 0x4df61e */
void __cdecl lv1_PlayWE00R68OnCounter10(void);   /* 0x4df650 */
void __cdecl lv1_PlayGR12I06(void);   /* 0x4df667 */
void __cdecl lv1_PlayWE00R37(void);   /* 0x4df67b */
void __cdecl lv1_PlayWE12I11a(void);   /* 0x4df692 */
void __cdecl lv1_PlayWE00R68OnFlag14(void);   /* 0x4df6a9 */
int __cdecl lv2_Init(void);   /* 0x4df6d0 */
int __cdecl lv2_Restart(void);   /* 0x4df86a */
int __cdecl lv2_CalculateFriendliesSaved(void);   /* 0x4df871 */
int __cdecl lv2_CheckComplexObjectives(float dt);   /* 0x4df899 */
void __cdecl lv2_ClearFlags110To112(void);   /* 0x4dffa4 */
void __cdecl lv2_PlayJA22I10(void);   /* 0x4dffc7 */
void __cdecl lv2_PlayLU13I10OnFlag4(void);   /* 0x4dffdb */
void __cdecl lv2_PlayLU13I10OnFlag5(void);   /* 0x4dffef */
void __cdecl lv2_PlayLU13I10OnFlag6(void);   /* 0x4e0003 */
void __cdecl lv2_PlayWE00R34OnFlag64(void);   /* 0x4e0017 */
void __cdecl lv2_PlayWE00R34OnFlag65(void);   /* 0x4e002b */
void __cdecl lv2_PlayWE00R34OnFlag66(void);   /* 0x4e003f */
void __cdecl lv2_PlayLU13I05OnFlag1(void);   /* 0x4e0053 */
void __cdecl lv2_PlayLU13I05OnFlag2(void);   /* 0x4e0088 */
void __cdecl lv2_PlayLU13I05OnFlag3(void);   /* 0x4e00bd */
void __cdecl lv2_SetFlag110(void);   /* 0x4e00f2 */
void __cdecl lv2_SetFlag111(void);   /* 0x4e0121 */
void __cdecl lv2_SetFlag112(void);   /* 0x4e014a */
void __cdecl lv2_StartCamera04Timer(void);   /* 0x4e0173 */
void __cdecl lv2_SetCamera04(void);   /* 0x4e018a */
void __cdecl lv2_StartCamera05Timer(void);   /* 0x4e01c7 */
void __cdecl lv2_SetCamera05(void);   /* 0x4e01de */
void __cdecl lv2_StartCamera06Timer(void);   /* 0x4e021b */
void __cdecl lv2_SetCamera06(void);   /* 0x4e0232 */
int __cdecl lv3_Init(void);   /* 0x4e0270 */
int __cdecl lv3_Restart(void);   /* 0x4e042d */
int __cdecl lv3_CalculateFriendliesSaved(void);   /* 0x4e0434 */
int __cdecl lv3_CheckComplexObjectives(float dt);   /* 0x4e046f */
void __cdecl lv3_StartCameraGvtBldgTimer(void);   /* 0x4e05b3 */
void __cdecl lv3_SetCameraGvtBldg(void);   /* 0x4e05ca */
void __cdecl lv3_ClearFlag6(void);   /* 0x4e065e */
void __cdecl lv3_SetFlag33(void);   /* 0x4e066f */
void __cdecl lv3_AddCounter12(void);   /* 0x4e06a1 */
void __cdecl lv3_PlayWE11C02b(void);   /* 0x4e06fd */
void __cdecl lv3_PlayWE14I06(void);   /* 0x4e0720 */
void __cdecl lv3_PlayLU14I10(void);   /* 0x4e0734 */
void __cdecl lv3_StartFlag40Timer(void);   /* 0x4e0757 */
void __cdecl lv3_SetFlag40(void);   /* 0x4e076e */
void __cdecl lv3_SetCameraCM1(void);   /* 0x4e07be */
void __cdecl lv3_SetFlag9(void);   /* 0x4e081c */
void __cdecl lv3_AddCounter17(void);   /* 0x4e0839 */
void __cdecl lv3_SetCameraSoloNew(void);   /* 0x4e0868 */
void __cdecl lv3_PlayJingle5(void);   /* 0x4e094f */
void __cdecl lv3_SetFlag31(void);   /* 0x4e095e */
void __cdecl lv3_SetFlag16(void);   /* 0x4e096f */
void __cdecl lv3_AddCounter20(void);   /* 0x4e0980 */
void __cdecl lv3_SetFlag17(void);   /* 0x4e09b8 */
void __cdecl lv3_StartCameraHLShuttleTimer(void);   /* 0x4e09c9 */
void __cdecl lv3_SetCameraHLShuttle(void);   /* 0x4e09e0 */
void __cdecl lv3_AddCounter24(void);   /* 0x4e0a3a */
void __cdecl lv3_PlayGP00R15(void);   /* 0x4e0a66 */
void __cdecl lv3_PlayGP14I02(void);   /* 0x4e0a7d */
void __cdecl lv3_PlayLU00R37(void);   /* 0x4e0a91 */
void __cdecl lv3_DamageGvtBldgMainOnFlag36(void);   /* 0x4e0ab4 */
void __cdecl lv3_DamageTechCenterMain(void);   /* 0x4e0acb */
void __cdecl lv3_DamageGvtBldgMainOnFlag38(void);   /* 0x4e0ae2 */
void __cdecl lv3_ClearFlag111(void);   /* 0x4e0af9 */
int __cdecl lv4_Init(void);   /* 0x4e0b10 */
int __cdecl lv4_Restart(void);   /* 0x4e0c5d */
int __cdecl lv4_CalculateFriendliesSaved(void);   /* 0x4e0c64 */
int __cdecl lv4_CheckComplexObjectives(float dt);   /* 0x4e0c9c */
void __cdecl lv4_PlayCM15I06(void);   /* 0x4e0ed1 */
void __cdecl lv4_PlayCM15I10(void);   /* 0x4e0ee0 */
void __cdecl lv4_PlayDA15I11(void);   /* 0x4e0f23 */
void __cdecl lv4_PlayDA15I12(void);   /* 0x4e0f66 */
void __cdecl lv4_PlayDA00R22(void);   /* 0x4e0f7a */
void __cdecl lv4_PlayDA00R21(void);   /* 0x4e0f8e */
void __cdecl lv4_SetCameraCut(void);   /* 0x4e0fa2 */
void __cdecl lv4_SwitchPathYWingIntercity(void);   /* 0x4e1018 */
void __cdecl lv4_DamageCutTieInt1(void);   /* 0x4e1053 */
void __cdecl lv4_CompleteObjective3(void);   /* 0x4e1076 */
void __cdecl lv4_PlayDA15I09(void);   /* 0x4e109e */
void __cdecl lv4_PlayLU00R02(void);   /* 0x4e10b2 */
void __cdecl lv4_SetYWingUnoReady(void);   /* 0x4e10c9 */
void __cdecl lv4_SetCM15I10Ready(void);   /* 0x4e10d8 */
void __cdecl lv4_DamageYWingUno(void);   /* 0x4e10e7 */
void __cdecl lv4_DamageYWingDos(void);   /* 0x4e10fe */
void __cdecl lv4_DamageYWingTres(void);   /* 0x4e1115 */
int __cdecl lv5_Init(void);   /* 0x4e1130 */
int __cdecl lv5_Restart(void);   /* 0x4e121d */
int __cdecl lv5_CalculateFriendliesSaved(void);   /* 0x4e1224 */
int __cdecl lv5_CheckComplexObjectives(float dt);   /* 0x4e125c */
void __cdecl lv5_SetCamera1(void);   /* 0x4e12f8 */
void __cdecl lv5_PlayCM15I10OnCounter2Value1(void);   /* 0x4e13e1 */
void __cdecl lv5_PlayCM15I10OnCounter2Value2(void);   /* 0x4e13f0 */
void __cdecl lv5_PlayLU25I16(void);   /* 0x4e1404 */
void __cdecl lv5_PlayKM00R08(void);   /* 0x4e141b */
void __cdecl lv5_PlayKM21I09(void);   /* 0x4e1432 */
void __cdecl lv5_PlayWE21I03(void);   /* 0x4e1481 */
void __cdecl lv5_PlayCM21I08(void);   /* 0x4e14c5 */
void __cdecl lv5_PlayLU26I15(void);   /* 0x4e14e7 */
void __cdecl lv5_PlayGP21I02(void);   /* 0x4e14fe */
void __cdecl lv5_SetTurretActive0(void);   /* 0x4e1515 */
int __cdecl lv6_Init(void);   /* 0x4e1530 */
int __cdecl lv6_Restart(void);   /* 0x4e1598 */
int __cdecl lv6_CalculateFriendliesSaved(void);   /* 0x4e159f */
int __cdecl lv6_CheckComplexObjectives(float dt);   /* 0x4e15a6 */
void __cdecl lv6_PlayGR22I06(void);   /* 0x4e176b */
void __cdecl lv6_PlayLU22I08(void);   /* 0x4e1791 */
void __cdecl lv6_PlayGP00R08(void);   /* 0x4e17a3 */
void __cdecl lv6_SetMusicLevelSettings(void);   /* 0x4e17b5 */
int __cdecl lv7_Init(void);   /* 0x4e17d0 */
int __cdecl lv7_Restart(void);   /* 0x4e1816 */
int __cdecl lv7_CalculateFriendliesSaved(void);   /* 0x4e181d */
int __cdecl lv7_CheckComplexObjectives(float dt);   /* 0x4e1858 */
int __cdecl lv8_Init(void);   /* 0x4e1d90 */
int __cdecl lv8_Restart(void);   /* 0x4e1e42 */
int __cdecl lv8_CalculateFriendliesSaved(void);   /* 0x4e1e70 */
int __cdecl lv8_CheckComplexObjectives(float dt);   /* 0x4e1e98 */
void __cdecl lv8_PlayLU00R11(void);   /* 0x4e20a7 */
void __cdecl lv8_PlayKM00R37(void);   /* 0x4e20b9 */
void __cdecl lv8_PlayKM25I17(void);   /* 0x4e20cb */
void __cdecl lv8_PlayR2_01(void);   /* 0x4e20dd */
void __cdecl lv8_ResetMusic(void);   /* 0x4e2119 */
void __cdecl lv8_UpdateMusic(float dt);   /* 0x4e2132 */
int __cdecl lv9_Init(void);   /* 0x4e21e0 */
int __cdecl lv9_Restart(void);   /* 0x4e2397 */
int __cdecl lv9_CalculateFriendliesSaved(void);   /* 0x4e239e */
int __cdecl lv9_CheckComplexObjectives(float dt);   /* 0x4e23d9 */
void __cdecl lv9_SetFlag33(void);   /* 0x4e24df */
void __cdecl lv9_PlayR2_02(void);   /* 0x4e256b */
void __cdecl lv9_DelayCameraGenTimer(void);   /* 0x4e258e */
void __cdecl lv9_StartCameraGenTimer(void);   /* 0x4e25a5 */
void __cdecl lv9_SetCameraGen(void);   /* 0x4e260f */
void __cdecl lv9_StartCounter6Timer(void);   /* 0x4e2639 */
void __cdecl lv9_AddCounter6(void);   /* 0x4e2650 */
void __cdecl lv9_SetFlag121(void);   /* 0x4e26a1 */
void __cdecl lv9_SetFlag122(void);   /* 0x4e26da */
void __cdecl lv9_SetFlag123(void);   /* 0x4e2713 */
void __cdecl lv9_PlayCM26I10(void);   /* 0x4e273a */
void __cdecl lv9_SetFlag124(void);   /* 0x4e274b */
void __cdecl lv9_PlayCM14I27(void);   /* 0x4e2772 */
void __cdecl lv9_PlayCM15I10(void);   /* 0x4e278c */
void __cdecl lv9_StartCounter16Timer(void);   /* 0x4e27ac */
void __cdecl lv9_AddCounter16(void);   /* 0x4e27c3 */
void __cdecl lv9_AddCounter19(void);   /* 0x4e27e6 */
void __cdecl lv9_AddCounter17(void);   /* 0x4e2809 */
void __cdecl lv9_AddCounter18(void);   /* 0x4e282c */
void __cdecl lv9_SetFlag20(void);   /* 0x4e284f */
void __cdecl lv9_StartCounter20Timer(void);   /* 0x4e2860 */
void __cdecl lv9_AddCounter20(void);   /* 0x4e2886 */
void __cdecl lv9_AddCounter23(void);   /* 0x4e28a9 */
void __cdecl lv9_AddCounter21(void);   /* 0x4e28cc */
void __cdecl lv9_AddCounter22(void);   /* 0x4e28ef */
void __cdecl lv9_SetFlag21(void);   /* 0x4e2912 */
void __cdecl lv9_StartCounter24Timer(void);   /* 0x4e2923 */
void __cdecl lv9_AddCounter24(void);   /* 0x4e2946 */
void __cdecl lv9_AddCounter27(void);   /* 0x4e2969 */
void __cdecl lv9_AddCounter25(void);   /* 0x4e298c */
void __cdecl lv9_AddCounter26(void);   /* 0x4e29af */
void __cdecl lv9_SetFlag22(void);   /* 0x4e29d2 */
void __cdecl lv9_StartCounter28Timer(void);   /* 0x4e29e3 */
void __cdecl lv9_AddCounter28(void);   /* 0x4e2a06 */
void __cdecl lv9_AddCounter31(void);   /* 0x4e2a29 */
void __cdecl lv9_AddCounter29(void);   /* 0x4e2a4c */
void __cdecl lv9_AddCounter30(void);   /* 0x4e2a6f */
void __cdecl lv9_SetFlag23(void);   /* 0x4e2a92 */
void __cdecl lv9_PlayGP00R11(void);   /* 0x4e2aa3 */
void __cdecl lv9_SetFlag120(void);   /* 0x4e2ab7 */
int __cdecl lva_Init(void);   /* 0x4e2ad0 */
int __cdecl lva_Restart(void);   /* 0x4e2cb2 */
int __cdecl lva_CalculateFriendliesSaved(void);   /* 0x4e2cb9 */
int __cdecl lva_CheckComplexObjectives(float dt);   /* 0x4e2ce1 */
void __cdecl lva_PlayLU00R30(void);   /* 0x4e2d2b */
void __cdecl lva_PlayWE00R63(void);   /* 0x4e2d3d */
void __cdecl lva_PlayKM00R03OnCounter102(void);   /* 0x4e2d4f */
void __cdecl lva_PlayKM00R15(void);   /* 0x4e2d61 */
void __cdecl lva_PlayKM00R29OnCounter104(void);   /* 0x4e2d73 */
void __cdecl lva_PlayKM00R03OnCounter105(void);   /* 0x4e2d85 */
void __cdecl lva_AddCounter99OnCounter50(void);   /* 0x4e2d97 */
void __cdecl lva_AddCounter99OnCounter49(void);   /* 0x4e2db5 */
void __cdecl lva_AddCounter99OnCounter53(void);   /* 0x4e2dd3 */
void __cdecl lva_AddCounter99OnCounter54(void);   /* 0x4e2df1 */
void __cdecl lva_AddCounter99OnCounter55(void);   /* 0x4e2e0f */
void __cdecl lva_AddCounter99OnCounter56(void);   /* 0x4e2e2d */
void __cdecl lva_PlayWE00R68(void);   /* 0x4e2e4b */
void __cdecl lva_PlayZE00R06(void);   /* 0x4e2e5d */
void __cdecl lva_PlayKM31I10(void);   /* 0x4e2e6f */
void __cdecl lva_PlayKM33I09(void);   /* 0x4e2e81 */
void __cdecl lva_PlayLU31I05(void);   /* 0x4e2e98 */
void __cdecl lva_PlayKM00R29OnCounter51(void);   /* 0x4e2eaa */
void __cdecl lva_PlayKM31I06(void);   /* 0x4e2ebc */
void __cdecl lva_PlayWE31I07(void);   /* 0x4e2ece */
void __cdecl lva_PlayWE31I11(void);   /* 0x4e2ef4 */
void __cdecl lva_PlayLU25I11(void);   /* 0x4e2f1a */
int __cdecl lvb_Init(void);   /* 0x4e2f30 */
int __cdecl lvb_Restart(void);   /* 0x4e3067 */
int __cdecl lvb_CheckComplexObjectives(float dt);   /* 0x4e306e */
int __cdecl lvb_CalculateFriendliesSaved(void);   /* 0x4e36e0 */
void __cdecl lvb_PlayKM00R06(void);   /* 0x4e3718 */
void __cdecl lvb_PlayWE00R37(void);   /* 0x4e373b */
void __cdecl lvb_PlayGP00R14(void);   /* 0x4e375e */
void __cdecl lvb_UpdateMusic(float dt);   /* 0x4e3775 */
int __cdecl lvc_Init(void);   /* 0x4e3910 */
int __cdecl lvc_Restart(void);   /* 0x4e39ff */
int __cdecl lvc_CalculateFriendliesSaved(void);   /* 0x4e3a06 */
int __cdecl lvc_CheckComplexObjectives(float dt);   /* 0x4e3a2e */
void __cdecl lvc_PlayDA33I07(void);   /* 0x4e3b2c */
void __cdecl lvc_PlayDA33I08(void);   /* 0x4e3b5e */
void __cdecl lvc_StartFlag120Timer(void);   /* 0x4e3b81 */
void __cdecl lvc_SetFlag120(void);   /* 0x4e3b98 */
void __cdecl lvc_StartCameraATSTTimer(void);   /* 0x4e3be8 */
void __cdecl lvc_SetCameraATST(void);   /* 0x4e3bff */
void __cdecl lvc_StartCityCam02Timer(void);   /* 0x4e3c2d */
void __cdecl lvc_SetCityCam02(void);   /* 0x4e3c44 */
void __cdecl lvc_PlayWE00R19(void);   /* 0x4e3c6f */
void __cdecl lvc_StopTrainEngine(void);   /* 0x4e3c92 */
void __cdecl lvc_PlayKM00R04(void);   /* 0x4e3cb7 */
void __cdecl lvc_PlayGP00R08(void);   /* 0x4e3cda */
void __cdecl lvc_UpdateMusic(float dt);   /* 0x4e3cee */
int __cdecl lvd_Init(void);   /* 0x4e3dd0 */
int __cdecl lvd_Restart(void);   /* 0x4e3e18 */
int __cdecl lvd_CalculateFriendliesSaved(void);   /* 0x4e3e1f */
int __cdecl lvd_CheckComplexObjectives(float dt);   /* 0x4e3e26 */
void __cdecl lvd_PlayLU34I05(void);   /* 0x4e3eb4 */
void __cdecl lvd_PlayGP00R14(void);   /* 0x4e3ec6 */
int __cdecl lve_Init(void);   /* 0x4e3ee0 */
int __cdecl lve_Restart(void);   /* 0x4e40f7 */
int __cdecl lve_CheckComplexObjectives(float dt);   /* 0x4e40fe */
int __cdecl lve_CalculateFriendliesSaved(void);   /* 0x4e49f4 */
int __cdecl lvf_Init(void);   /* 0x4e4a30 */
int __cdecl lvf_Restart(void);   /* 0x4e4b3b */
int __cdecl lvf_CalculateFriendliesSaved(void);   /* 0x4e4b42 */
int __cdecl lvf_CheckComplexObjectives(float dt);   /* 0x4e4b7a */
void __cdecl lvf_SetFlag7(void);   /* 0x4e4d61 */
void __cdecl lvf_SetFlag6(void);   /* 0x4e4d7f */
void __cdecl lvf_PlayWE13I14(void);   /* 0x4e4d9d */
void __cdecl lvf_PlayGP41I04(void);   /* 0x4e4daf */
void __cdecl lvf_PlayGE41C02(void);   /* 0x4e4dd2 */
void __cdecl lvf_PlayGP00R05(void);   /* 0x4e4de1 */
void __cdecl lvf_PlayKM00R19(void);   /* 0x4e4df5 */
void __cdecl lvf_UpdateMusic(float dt);   /* 0x4e4e09 */
void __cdecl lvf_ClearMusicHold(void);   /* 0x4e4f27 */
int __cdecl lvg_Init(void);   /* 0x4e4f40 */
int __cdecl lvg_Restart(void);   /* 0x4e4f97 */
int __cdecl lvg_CalculateFriendliesSaved(void);   /* 0x4e4f9e */
int __cdecl lvg_CheckComplexObjectives(float dt);   /* 0x4e4fa5 */
void __cdecl lvg_ClearAboveCeiling(void);   /* 0x4e54a0 */
void __cdecl lvg_UpdateMusic(float dt);   /* 0x4e54af */
int __cdecl lvh_Init(void);   /* 0x4e5570 */
int __cdecl lvh_Restart(void);   /* 0x4e562c */
int __cdecl lvh_CalculateFriendliesSaved(void);   /* 0x4e5633 */
int __cdecl lvh_CheckComplexObjectives(float dt);   /* 0x4e566e */
void __cdecl lvh_SetCamera01(void);   /* 0x4e56e8 */
void __cdecl lvh_PlayGP52I01(void);   /* 0x4e575d */
void __cdecl lvh_PlayJA00R01(void);   /* 0x4e57a1 */
void __cdecl lvh_PlayWE00R24(void);   /* 0x4e57c7 */
void __cdecl lvh_PlayWE31I11(void);   /* 0x4e57ed */
void __cdecl lvh_PlayWE13I04(void);   /* 0x4e5813 */
void __cdecl lvh_PlayWE00R36(void);   /* 0x4e582a */
void __cdecl lvh_PlayWE00R65(void);   /* 0x4e584d */
int __cdecl lvi_Init(void);   /* 0x4e5870 */
int __cdecl lvi_Restart(void);   /* 0x4e5917 */
int __cdecl lvi_CalculateFriendliesSaved(void);   /* 0x4e591e */
int __cdecl lvi_CheckComplexObjectives(float dt);   /* 0x4e5925 */
void __cdecl lvi_StartFlag120Timer(void);   /* 0x4e5a54 */
void __cdecl lvi_SetFlag120(void);   /* 0x4e5a6b */
void __cdecl lvi_StartCameraOnRogueTimer(void);   /* 0x4e5b1b */
void __cdecl lvi_SetCameraOnRogue(void);   /* 0x4e5b4f */
void __cdecl lvi_PlayWE00R68(void);   /* 0x4e5ba5 */
void __cdecl lvi_PlayWE13I14(void);   /* 0x4e5bcb */
void __cdecl lvi_PlayWE11I05(void);   /* 0x4e5bf1 */
void __cdecl lvi_DamageRebGeneratorOnLowHealth(void);   /* 0x4e5c27 */
void __cdecl lvi_DamageRebGeneratorOnFlag7(void);   /* 0x4e5c3b */
int __cdecl lvk_Init(void);   /* 0x4e5c60 */
void __cdecl lvk_SetFlags10To24(void);   /* 0x4e5c86 */
int __cdecl lvk_Restart(void);   /* 0x4e5cb6 */
int __cdecl lvk_CalculateFriendliesSaved(void);   /* 0x4e5cbd */
int __cdecl lvk_CheckComplexObjectives(float dt);   /* 0x4e5cc4 */
void __cdecl lvk_Complete(void);   /* 0x4e5dcb */
void __cdecl lvk_Fail(void);   /* 0x4e5dd5 */
int __cdecl lvj_Init(void);   /* 0x4e5de0 */
int __cdecl lvj_Restart(void);   /* 0x4e5de7 */
int __cdecl lvj_CalculateFriendliesSaved(void);   /* 0x4e5dee */
int __cdecl lvj_CheckComplexObjectives(float dt);   /* 0x4e5df5 */
int __cdecl vid_sprite_Alloc(int *sprite, int width, int height, int flags);   /* 0x4e5e00 */
void __cdecl vid_sprite_Free(int *sprite);   /* 0x4e5ffd */
void __cdecl vid_sprite_TrimRect(bitmap_clip_rect *rect, bitmap *);   /* 0x4e6128 */
void __cdecl vid_sprite_SetImage(int sprite, bitmap *, bitmap_clip_rect *rect);   /* 0x4e636d */
bitmap * __cdecl vid_sprite_GetBitmap(int sprite);   /* 0x4e6615 */
void __cdecl vid_sprite_Show(int sprite);   /* 0x4e662c */
void __cdecl vid_sprite_Hide(int sprite);   /* 0x4e6669 */
void __cdecl vid_sprite_Move(int sprite, int x, int y, int flags);   /* 0x4e66a6 */
int __cdecl vid_sprite_Startup(void);   /* 0x4e67b3 */
void __cdecl vid_sprite_Shutdown(void);   /* 0x4e681b */
void __cdecl vid_sprite_Update(void);   /* 0x4e6854 */
void __cdecl vid_sprite_handler(void);   /* 0x4e6f13 */
void __cdecl vid_sprite_EraseInRect(bitmap *, int x, int y, bitmap_clip_rect *rect);   /* 0x4e6f87 */
void __cdecl vid_sprite_GrabInRect(bitmap *, int x, int y);   /* 0x4e72e8 */
void __cdecl vid_sprite_EraseFromBitmap(bitmap *, int x, int y, bitmap_clip_rect *rect);   /* 0x4e74b9 */
void __cdecl vid_sprite_ClearAll(void);   /* 0x4e758a */
int __cdecl video_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x4e7640 */
int __cdecl video_config(int key, ...);   /* 0x4e7696 */
void __cdecl video_Unregister(void);   /* 0x4e76f3 */
int __cdecl video_Startup(void);   /* 0x4e772a */
void __cdecl video_Shutdown(void);   /* 0x4e7821 */
bool __cdecl vid_video_Lock(char *caller);   /* 0x4e7867 */
void __cdecl vid_video_Unlock(char *caller);   /* 0x4e78ac */
int __cdecl vid_video_IsFrameBufferLocked(void);   /* 0x4e78ea */
int __cdecl vid_video_LockFrameBuffer(void);   /* 0x4e78f4 */
int __cdecl vid_video_UnlockFrameBuffer(void);   /* 0x4e7948 */
int __cdecl video_Initialize(int mode);   /* 0x4e796d */
void __cdecl video_FreeTiles(void);   /* 0x4e7b45 */
void __cdecl vid_video_GetSize(int *width, int *height);   /* 0x4e7b79 */
bitmap * __cdecl vid_video_GetBitmap(void);   /* 0x4e7b9f */
void __cdecl vid_video_Blit(bitmap *, int x, int y, bitmap_clip_rect *rect);   /* 0x4e7ba9 */
void __cdecl vid_video_BlitLookup(bitmap *, int x, int y, bitmap_clip_rect *rect, void *table);   /* 0x4e7bc8 */
void __cdecl vid_video_Grab(bitmap *, int x, int y, bitmap_clip_rect *rect);   /* 0x4e7cfe */
void __cdecl vid_PaletteShow(uint *palette);   /* 0x4e7e11 */
void __cdecl vid_PaletteShowRange(uint *palette, int start, int count);   /* 0x4e7e29 */
int __cdecl vid_PaletteUpload(uint *palette, int start, int count);   /* 0x4e7f0b */
void __cdecl vid_PaletteFillRange(uint color, int start, int count);   /* 0x4e7f12 */
uint * __cdecl vid_PaletteGet(void);   /* 0x4e7f87 */
void __cdecl vid_PaletteSetGamma(int gamma);   /* 0x4e7f91 */
int __cdecl vid_PaletteGetGamma(void);   /* 0x4e802f */
int __cdecl FUN_004e8039(void);   /* 0x4e8039 */
void __cdecl vid_video_BlitLines(bitmap *, int dst_x, int dst_y, int src_x, int src_y, int width, int height, void *table);   /* 0x4e8043 */
void __cdecl vid_video_GrabLines(bitmap *, int dst_x, int dst_y, int src_x, int src_y, int width, int height);   /* 0x4e8198 */
void __cdecl video_SetGamma(int gamma);   /* 0x4e82e2 */
void __cdecl video_useBuffer(bool on);   /* 0x4e831c */
int __cdecl rogue_joystick_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x4e8350 */
int __cdecl rogue_joystick_config(void);   /* 0x4e8391 */
void __cdecl rogue_joystick_Unregister(void);   /* 0x4e8398 */
int __cdecl rogue_joystick_Startup(void);   /* 0x4e83be */
void __cdecl rogue_joystick_Shutdown(void);   /* 0x4e83c8 */
int __cdecl rogue_joystick_Update(void);   /* 0x4e83d2 */
int __cdecl rogue_joystick_Open(void);   /* 0x4e87c7 */
void __cdecl rogue_joystick_Close(void);   /* 0x4e87ee */
void __cdecl FUN_004e8800(void);   /* 0x4e8800 */
int __cdecl FUN_004e8805(void);   /* 0x4e8805 */
void __cdecl FUN_004e880f(void);   /* 0x4e880f */
void __cdecl rogue_joystick_WaitButton(int pressed);   /* 0x4e8814 */
int __cdecl rogue_joystick_Read(int *x, int *y, int *buttons, int mask);   /* 0x4e884c */
int __cdecl rogue_joystick_ReadAll(int *x, int *y, int *z, int *xrot, int *yrot, int *zrot, int *pov, int *buttons, int mask);   /* 0x4e8885 */
int __cdecl rogue_keyboard_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x4e8920 */
int __cdecl rogue_keyboard_config(int option, ...);   /* 0x4e8961 */
void __cdecl rogue_keyboard_Unregister(void);   /* 0x4e898b */
int __cdecl rogue_keyboard_Startup(void);   /* 0x4e89b1 */
void __cdecl rogue_keyboard_Shutdown(void);   /* 0x4e89bb */
int __cdecl rogue_keyboard_Update(void);   /* 0x4e89c5 */
int __cdecl rogue_keyboard_Open(void);   /* 0x4e8c84 */
void __cdecl rogue_keyboard_Close(void);   /* 0x4e8cd9 */
void __cdecl rogue_keyboard_Flush(void);   /* 0x4e8ceb */
int __cdecl rogue_keyboard_Read(int remove);   /* 0x4e8cfa */
int __cdecl rogue_keyboard_ReadScanCode(int remove);   /* 0x4e8d47 */
int __cdecl rogue_keyboard_GetKeyState(int key);   /* 0x4e8d94 */
int __cdecl rogue_keyboard_Query(int key);   /* 0x4e8da6 */
int __cdecl rogue_keyboard_TranslateKey(UINT uVirtKey, UINT uScanCode);   /* 0x4e8edb */
int __cdecl ctl_KeyboardScanToString(int scancode, char *dst);   /* 0x4e933b */
int __cdecl rogue_mouse_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x4e93b0 */
int __cdecl rogue_mouse_config(int option, ...);   /* 0x4e9405 */
void __cdecl rogue_mouse_Unregister(void);   /* 0x4e9477 */
int __cdecl rogue_mouse_Startup(void);   /* 0x4e949d */
void __cdecl rogue_mouse_Shutdown(void);   /* 0x4e957d */
int __cdecl rogue_mouse_Update(void);   /* 0x4e95be */
int __cdecl rogue_mouse_UpdateState(void);   /* 0x4e95c8 */
int __cdecl rogue_mouse_Open(int width, int height);   /* 0x4e97f2 */
void __cdecl rogue_mouse_Close(void);   /* 0x4e9952 */
void __cdecl rogue_mouse_SetXY(int x, int y, int buttons);   /* 0x4e9993 */
void __cdecl rogue_mouse_SetPointer(int shape);   /* 0x4e9a09 */
int __cdecl rogue_mouse_SetPointerImage(bitmap *, bitmap_clip_rect *rect, int hot_x, int hot_y);   /* 0x4e9bcc */
void __cdecl rogue_mouse_Show(void);   /* 0x4e9d03 */
void __cdecl rogue_mouse_Hide(void);   /* 0x4e9d62 */
void __cdecl rogue_mouse_Restore(void);   /* 0x4e9dc1 */
void __cdecl rogue_mouse_WaitButton(int pressed);   /* 0x4e9e33 */
void __cdecl rogue_mouse_Read(int *x, int *y, uint *buttons, uint mask);   /* 0x4e9e6f */
void __cdecl rogue_mouse_ReadZ(int *z, uint mask);   /* 0x4e9f82 */
bool __cdecl rogue_mouse_IsVisible(void);   /* 0x4ea002 */
int __cdecl rogue_mouse_WasUsed(void);   /* 0x4ea013 */
int __cdecl rogue_memory_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x4ea020 */
void __cdecl rogue_memory_Unregister(void);   /* 0x4ea080 */
void * __cdecl rogue_memory_Alloc(int size);   /* 0x4ea0b7 */
void __cdecl rogue_memory_Free(void *ptr);   /* 0x4ea0fc */
void * __cdecl rogue_memory_Realloc(void *ptr, int size);   /* 0x4ea135 */
void __cdecl rogue_memory_LogUsage(char *where);   /* 0x4ea1e6 */
void __cdecl rogue_memory_Copy(void *dst, void *src, int size);   /* 0x4ea239 */
void __cdecl rogue_add_script_constants(clami_constant *table);   /* 0x4ea2f0 */
int __cdecl main(int argc, char **argv);   /* 0x4ea42c; `void` in the database, and C's `main` returns int: 0 where it ends without a value */
void __cdecl fett_lecshare_cleanup(void);   /* 0x4ea707 */
void __cdecl fett_main(int argc, char **argv, int run_game);   /* 0x4ea726 */
void __cdecl fett_module_initialize(int argc, char **argv);   /* 0x4ea9f0 */
int __cdecl RunEditorFrame(void);   /* 0x4eac08 */
void __cdecl fett_module_terminate(void);   /* 0x4eac5e */
int __cdecl RunFrame(uint flags);   /* 0x4eac82 */
int __cdecl RunScrollFrame(int unused);   /* 0x4eaf35 */
void __cdecl RunFrameAndLoadView(uint flags);   /* 0x4eb0ac */
void __cdecl RequestFullRefresh(void);   /* 0x4eb153 */
int __cdecl gra_BlitRawScreen(void);   /* 0x4eb162 */
void __cdecl ShowDebugBox(char *text);   /* 0x4eb181 */
void __cdecl UpdateDebugBox(char *text);   /* 0x4eb20c */
int __cdecl HandleInputProc(void *win, int event, int part, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x4eb2d4 */
int __cdecl QuitProc(void *win, int event, int part, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x4eb360 */
int __cdecl FileMenuProc(void *win, int event, int part, void *user, void *item, int param_6, int param_7, int param_8);   /* 0x4eb3cd */
int __cdecl ObjectMenuProc(void *win, int event, int part, void *user, void *item, int param_6, int param_7, int param_8);   /* 0x4eb68c */
int __cdecl ToolsMenuProc(void *win, int event, int part, void *user, void *item, int param_6, int param_7, int param_8);   /* 0x4eb938 */
int __cdecl ConfigMenuProc(void *win, int event, int part, void *user, void *item, int param_6, int param_7, int param_8);   /* 0x4eba88 */
int __cdecl gra_RefreshRect(int x, int y, int width, int height);   /* 0x4ebc0b */
int __cdecl ctl_MouseSet(int enable);   /* 0x4ebc34 */
int __cdecl ctl_MouseGetX(void);   /* 0x4ebc4c */
int __cdecl ctl_MouseGetY(void);   /* 0x4ebc56 */
int __cdecl ctl_MouseGetZ(void);   /* 0x4ebc60 */
int __cdecl ctl_MouseGetB(void);   /* 0x4ebc6a */
int __cdecl ctl_MouseSetXY(int x, int y);   /* 0x4ebc74 */
int __cdecl ctl_MouseDeselectOn(void);   /* 0x4ebc90 */
int __cdecl ctl_MouseDeselectOff(void);   /* 0x4ebca1 */
int __cdecl ctl_MouseShow(void);   /* 0x4ebcb2 */
int __cdecl ctl_MouseHide(void);   /* 0x4ebcc1 */
int __cdecl ctl_MouseRestore(void);   /* 0x4ebcd0 */
int __cdecl ctl_JoystickGetX(void);   /* 0x4ebcdf */
int __cdecl ctl_JoystickGetY(void);   /* 0x4ebce9 */
int __cdecl ctl_JoystickGetZ(void);   /* 0x4ebcf3 */
int __cdecl ctl_JoystickGetXRot(void);   /* 0x4ebcfd */
int __cdecl ctl_JoystickGetYRot(void);   /* 0x4ebd07 */
int __cdecl ctl_JoystickGetZRot(void);   /* 0x4ebd11 */
int __cdecl ctl_JoystickGetPOV(void);   /* 0x4ebd1b */
int __cdecl ctl_JoystickGetB(void);   /* 0x4ebd25 */
int __cdecl ctl_JoystickRead(void);   /* 0x4ebd2f */
int __cdecl Exit(int unused1);   /* 0x4ebdb6 */
int __cdecl ViewSet(char *dir, char *file, uint flags);   /* 0x4ebdca */
int __cdecl ViewGoto(clami_native_context *ctx, char *dir, char *file, uint flags);   /* 0x4ebe97 */
int __cdecl ViewForward(clami_native_context *ctx, int mode);   /* 0x4ebebc */
int __cdecl ViewBackward(clami_native_context *ctx, int mode);   /* 0x4ebf4b */
int __cdecl ViewGetPrev(char *dir, char *file, int unused3);   /* 0x4ebff5 */
int __cdecl ViewGetNext(char *dir, char *file, uint flags);   /* 0x4ec082 */
int __cdecl ctl_KeyboardRead(void);   /* 0x4ec10e */
int __cdecl ctl_KeyboardReadScanCode(void);   /* 0x4ec118 */
int __cdecl ctl_KeyboardGetKeyState(int key);   /* 0x4ec122 */
int __cdecl GetTime(void);   /* 0x4ec133 */
int __cdecl wor_GetStartupDisk(void);   /* 0x4ec13d */
int __cdecl wor_GetCurrentDisk(void);   /* 0x4ec147 */
void __cdecl HandleInput(void);   /* 0x4ec2b4 */
int __cdecl WhichController(void);   /* 0x4ec2f6 */
void __cdecl ClearScreen(void);   /* 0x4ec40c */
int __cdecl CheckCD(void);   /* 0x4ec466 */
int __cdecl obj_ObjectRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4ec790 */
void __cdecl obj_ObjectUnregister(void);   /* 0x4ec7bd */
int __cdecl obj_ObjectStartup(void);   /* 0x4ec7d2 */
void __cdecl obj_ObjectShutdown(void);   /* 0x4ec7dc */
int __cdecl obj_ObjectSubscribeTypes(void);   /* 0x4ec7e6 */
void __cdecl obj_ObjectUnsubscribeTypes(void);   /* 0x4ec973 */
void __cdecl obj_ObjectFreeAll(void);   /* 0x4ec9b8 */
swe_object * __cdecl obj_ObjectCreate(void);   /* 0x4ec9e3 */
void __cdecl obj_ObjectSetHilite(swe_object *object);   /* 0x4eca7c */
swe_object * __cdecl obj_ObjectAlloc(char *name, int type);   /* 0x4ecac2 */
void __cdecl obj_ObjectFree(swe_object *object);   /* 0x4ecc05 */
int __cdecl obj_ObjectActivate(swe_object *object, int x, int y, int buttons, int old_buttons, int p6);   /* 0x4ecca3 */
int __cdecl obj_ObjectSetVal(swe_object *object, int prop, int p3, int p4, int p5, int p6);   /* 0x4ecd46 */
int __cdecl obj_ObjectGetVal(swe_object *object, int prop, void *dst, void *p4, void *p5, void *p6);   /* 0x4ed0a1 */
swe_object * __cdecl obj_ObjectLoadList(void *file, int symtab, int append);   /* 0x4ed304 */
void __cdecl obj_ObjectSaveList(void *file, int indent, int all);   /* 0x4ed828 */
int __cdecl obj_ObjectCount(void);   /* 0x4edb86 */
void __cdecl obj_ObjectHideSelected(void);   /* 0x4edbc1 */
void __cdecl obj_ObjectMoveSelected(void);   /* 0x4edc3b */
void __cdecl obj_ObjectHold(int mode);   /* 0x4edd60 */
void __cdecl obj_ObjectShowAll(void);   /* 0x4eddc3 */
void __cdecl obj_ObjectShowSelected(void);   /* 0x4ede13 */
void __cdecl obj_ObjectHandleInput(bitmap *, bitmap_clip_rect *rect, int x, int y, uint buttons, uint old_buttons, int time, int edit, int *deselect);   /* 0x4ede73 */
void __cdecl obj_ObjectUpdateLinks(void);   /* 0x4eec5d */
void __cdecl obj_ObjectDrawAll(bitmap *, bitmap_clip_rect *rect, int time, int edit);   /* 0x4eed39 */
void __cdecl obj_ObjectRename(void);   /* 0x4eef5d */
void __cdecl obj_ObjectSetSlave(void);   /* 0x4eefc1 */
swe_object * __cdecl obj_ObjectFind(char *name);   /* 0x4ef02a */
swe_object * __cdecl obj_ObjectGetCurrent(void);   /* 0x4ef0b3 */
swe_object * __cdecl obj_ObjectGetHilite(void);   /* 0x4ef0bd */
void __cdecl obj_ObjectModify(void);   /* 0x4ef0c7 */
void __cdecl obj_ObjectProperties(void);   /* 0x4ef118 */
void __cdecl obj_ObjectSetSounds(void);   /* 0x4ef169 */
void __cdecl obj_ObjectSetAction(int action, swe_object *object);   /* 0x4ef27a */
void __cdecl obj_ObjectSetLayer(int);   /* 0x4ef3ae */
void __cdecl obj_ObjectDelete(void);   /* 0x4ef4c9 */
void __cdecl obj_ObjectImport(void);   /* 0x4ef545 */
void __cdecl obj_ObjectExport(void);   /* 0x4ef596 */
void __cdecl obj_ObjectSelectAll(swe_object *object, int time, int edit, int select);   /* 0x4ef5e7 */
swe_object * __cdecl obj_ObjectFindByIndex(int index, int selected);   /* 0x4ef6db */
void __cdecl obj_ObjectSelect(int time, int edit, int select);   /* 0x4ef74b */
char * __cdecl obj_ObjectSelectProc(int index);   /* 0x4ef890 */
void __cdecl obj_ObjectDeselectOthers(swe_object *keep, swe_object *keep2, int time, int edit);   /* 0x4ef997 */
void __cdecl obj_ObjectDrag(swe_object *object, int handle, int x, int y, int width, int height, int begin);   /* 0x4efa38 */
int __cdecl obj_ObjectFindHandle(swe_object *object, int x, int y);   /* 0x4f00a7 */
int __cdecl obj_ObjectHitTest(swe_object *object, int x, int y, int edit, int hitpoly, int slack);   /* 0x4f0251 */
void __cdecl obj_ObjectAnimate(swe_object *object, int time, int force, int dirty);   /* 0x4f03c8 */
void __cdecl obj_ObjectDraw(bitmap *, bitmap_clip_rect *screen_rect, swe_object *object, uint color, int edit);   /* 0x4f05f6 */
void __cdecl obj_ObjectDrawBackground(swe_object *object, bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, int alpha);   /* 0x4f09a7 */
void __cdecl obj_ObjectDrawBorder(swe_object *object, bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, int alpha);   /* 0x4f0c44 */
void __cdecl obj_ObjectMarkAutoHide(int on);   /* 0x4f11a4 */
void __cdecl ShowAutoHideObjects(int show);   /* 0x4f1214 */
int __cdecl swe_LinkRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4f1370 */
void __cdecl swe_LinkUnregister(void);   /* 0x4f13c6 */
int __cdecl swe_LinkStartup(void);   /* 0x4f13fd */
void __cdecl swe_LinkShutdown(void);   /* 0x4f1476 */
int __cdecl swe_LinkAllocIndexEntry(list_header *index, index_entry **entry, char *keyword, size_t keyword_len, char *target, size_t target_len);   /* 0x4f1485 */
int __cdecl swe_LinkLoadIndex(char *dir, char *filename);   /* 0x4f1564 */
void __cdecl swe_LinkFreeIndex(void);   /* 0x4f19ab */
void __cdecl swe_LinkFreeAllLinks(void);   /* 0x4f1a14 */
int __cdecl swe_LinkAllocLocalLinks(char *str, uint link_color, uint hilite_color, int link_owner, swe_object *object);   /* 0x4f1aae */
int __cdecl swe_LinkAllocUserLink(char *text, size_t text_len, char *target, size_t target_len, uint link_color, uint hilite_color, int link_owner, swe_object *object);   /* 0x4f1da8 */
int __cdecl swe_LinkNewOwner(void);   /* 0x4f1e90 */
void __cdecl swe_LinkFreeLocalLinks(int link_owner);   /* 0x4f1ea7 */
void __cdecl swe_LinkClearOwnerRects(int owner);   /* 0x4f1f87 */
char * __cdecl swe_LinkFindAtXY(int x, int y, swe_object **object);   /* 0x4f1fc1 */
int __cdecl swe_LinkGetHiliteOwner(int *changed);   /* 0x4f220a */
int __cdecl swe_LinkGetWidth(void *res, int index);   /* 0x4f2225 */
int __cdecl swe_LinkDraw(void *res, bitmap *, bitmap_clip_rect *clip, int x, int y, uint color, int back_color, int index, uint flags, char *text_pos);   /* 0x4f2265 */
char * __cdecl swe_LinkDebugDescribe(int index);   /* 0x4f265a */
void __cdecl swe_LinkDebugSetFlags(uint flags);   /* 0x4f2696 */
uint __cdecl swe_LinkDebugGetFlags(void);   /* 0x4f26a3 */
int __cdecl swe_DebugRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4f26b0 */
void __cdecl swe_DebugUnregister(void);   /* 0x4f26dd */
int __cdecl swe_DebugStartup(void);   /* 0x4f26f2 */
void __cdecl swe_DebugShutdown(void);   /* 0x4f2872 */
void __cdecl swe_DebugUpdate(void);   /* 0x4f28e8 */
int __cdecl swe_DebugWindowProc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x4f2a55 */
void __cdecl swe_DebugShow(int show);   /* 0x4f2beb */
int __cdecl swe_AnimRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4f2c20 */
void __cdecl swe_AnimUnregister(void);   /* 0x4f2c61 */
int __cdecl swe_AnimStartup(void);   /* 0x4f2c87 */
void __cdecl swe_AnimShutdown(void);   /* 0x4f2c8e */
char * __cdecl swe_AnimDescribe(int what);   /* 0x4f2c93 */
int __cdecl swe_AnimAlloc(swe_anim **object);   /* 0x4f2cf8 */
void __cdecl swe_AnimFree(swe_anim **handle);   /* 0x4f2d80 */
int __cdecl swe_AnimLoad(void *file, swe_anim *object);   /* 0x4f2e21 */
int __cdecl swe_AnimSave(void *file, swe_anim *object, int indent);   /* 0x4f2fab */
void __cdecl swe_AnimBeginUpdateLinks(void);   /* 0x4f30e4 */
void __cdecl swe_AnimEndUpdateLinks(void);   /* 0x4f30e9 */
void __cdecl swe_AnimUpdateLinks(void *object);   /* 0x4f30ee */
void __cdecl swe_AnimUpdate(swe_anim *object, int flag);   /* 0x4f30fc */
void __cdecl swe_AnimAnimate(swe_anim *object, int progress, int force, int time);   /* 0x4f3201 */
void __cdecl swe_AnimDraw(swe_anim *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4f3412 */
void __cdecl swe_AnimModify(swe_anim *object);   /* 0x4f3630 */
void __cdecl swe_AnimProperties(swe_anim *object);   /* 0x4f3643 */
void __cdecl swe_AnimImportBackgroundAnimation(swe_anim *object);   /* 0x4f3806 */
void __cdecl swe_AnimExport(void *object);   /* 0x4f389b */
int __cdecl swe_AnimDrag(void *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x4f38a0 */
int __cdecl swe_AnimActivate(void *object, int x, int y, int buttons);   /* 0x4f38a7 */
int __cdecl swe_AnimSetVal(swe_anim *object, int what, int p3, int p4, int p5, int p6);   /* 0x4f38ae */
int __cdecl swe_AnimGetVal(swe_anim *object, int what, void *p3, void *p4, void *p5, void *p6);   /* 0x4f3976 */
void __cdecl FUN_004f39cc(void);   /* 0x4f39cc */
int __cdecl swe_AnimBlit(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, void *table);   /* 0x4f39d1 */
int __cdecl swe_AnimBlitVideo(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, void *table);   /* 0x4f3a55 */
int __cdecl swe_ScrollRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4f3ac0 */
void __cdecl swe_ScrollUnregister(void);   /* 0x4f3b01 */
int __cdecl swe_ScrollStartup(void);   /* 0x4f3b27 */
void __cdecl swe_ScrollShutdown(void);   /* 0x4f3b2e */
char * __cdecl swe_ScrollDescribe(int what);   /* 0x4f3b33 */
int __cdecl swe_ScrollAlloc(swe_scroll **object);   /* 0x4f3b98 */
void __cdecl swe_ScrollFree(swe_scroll **handle);   /* 0x4f3c65 */
int __cdecl swe_ScrollLoad(void *file, swe_scroll *object);   /* 0x4f3d22 */
int __cdecl swe_ScrollSave(void *file, swe_scroll *object, int indent);   /* 0x4f3ebd */
void __cdecl swe_ScrollBeginUpdateLinks(void);   /* 0x4f4033 */
void __cdecl swe_ScrollEndUpdateLinks(void);   /* 0x4f4038 */
void __cdecl swe_ScrollUpdateLinks(void *object);   /* 0x4f403d */
void __cdecl swe_ScrollUpdate(swe_scroll *object, int flag);   /* 0x4f4042 */
int __cdecl swe_ScrollScrollProc(void *win, int event, int part, void *object, void *value, int param_6, int param_7, int param_8);   /* 0x4f4487 */
void __cdecl swe_ScrollLoadLines(swe_scroll *object);   /* 0x4f4538 */
void __cdecl swe_ScrollAnimate(swe_scroll *object, int progress, int force, int time);   /* 0x4f4757 */
void __cdecl swe_ScrollDraw(swe_scroll *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4f499b */
void __cdecl swe_ScrollModify(swe_scroll *object);   /* 0x4f4e08 */
void __cdecl swe_ScrollProperties(swe_scroll *object);   /* 0x4f4e7e */
int __cdecl swe_ScrollPropertiesProc(bitmap *, bitmap_clip_rect *rect, int item);   /* 0x4f51d5 */
void __cdecl swe_ScrollAppearance(swe_scroll *object);   /* 0x4f5250 */
void __cdecl swe_ScrollAnimation(swe_scroll *object);   /* 0x4f55f7 */
void __cdecl swe_ScrollImport(void *object);   /* 0x4f571a */
void __cdecl swe_ScrollExport(void *object);   /* 0x4f571f */
int __cdecl swe_ScrollDrag(void *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x4f5724 */
int __cdecl swe_ScrollActivate(swe_scroll *object, int x, int y, int buttons);   /* 0x4f572b */
int __cdecl swe_ScrollSetVal(swe_scroll *object, int what, int p3, int p4, int p5, int p6);   /* 0x4f57c0 */
int __cdecl swe_ScrollGetVal(swe_scroll *object, int what, void *p3, void *p4, void *p5, void *p6);   /* 0x4f5b1b */
int __cdecl swe_MapNodeRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4f5bb0 */
void __cdecl swe_MapNodeUnregister(void);   /* 0x4f5c06 */
int __cdecl swe_MapNodeStartup(void);   /* 0x4f5c3d */
void __cdecl swe_MapNodeShutdown(void);   /* 0x4f5c72 */
char * __cdecl swe_MapNodeDescribe(int what);   /* 0x4f5c77 */
int __cdecl swe_MapNodeAlloc(swe_mapnode_node **object);   /* 0x4f5cdc */
void __cdecl swe_MapNodeFree(swe_mapnode_node **handle);   /* 0x4f5e11 */
int __cdecl swe_MapNodeLoad(void *file, swe_mapnode_node *object);   /* 0x4f5eab */
int __cdecl swe_MapNodeSave(void *file, swe_mapnode_node *object, int indent);   /* 0x4f6080 */
void __cdecl swe_MapNodeBeginUpdateLinks(void);   /* 0x4f6239 */
void __cdecl swe_MapNodeEndUpdateLinks(void);   /* 0x4f623e */
void __cdecl swe_MapNodeUpdateLinks(void *object);   /* 0x4f6243 */
void __cdecl swe_MapNodeUpdate(swe_mapnode_node *object, int flag);   /* 0x4f6251 */
void __cdecl swe_MapNodeAnimate(swe_mapnode_node *object, int progress, int force, int time);   /* 0x4f665c */
void __cdecl swe_MapNodeDraw(swe_mapnode_node *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4f6b3b */
void __cdecl swe_MapNodeRename(swe_mapnode_node *object);   /* 0x4f6d29 */
void __cdecl swe_MapNodeProperties(swe_mapnode_node *object);   /* 0x4f6e9c */
int __cdecl swe_MapNodePropertiesProc(bitmap *, bitmap_clip_rect *rect, int item);   /* 0x4f7190 */
char * __cdecl swe_MapNodeChoose(char *title);   /* 0x4f7538 */
char * __cdecl swe_MapNodeChooseProc(int index);   /* 0x4f7581 */
int __cdecl swe_MapNodeChooseLink(char *title, swe_mapnode_node *node);   /* 0x4f75d3 */
char * __cdecl swe_MapNodeChooseLinkProc(int index);   /* 0x4f7620 */
void __cdecl swe_MapNodeImport(void *object);   /* 0x4f7638 */
void __cdecl swe_MapNodeExport(void *object);   /* 0x4f763d */
int __cdecl swe_MapNodeDrag(void *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x4f7642 */
int __cdecl swe_MapNodeActivate(void *object, int x, int y, int buttons);   /* 0x4f7650 */
int __cdecl swe_MapNodeSetVal(void *object, int what, int p3, int p4, int p5, int p6);   /* 0x4f7657 */
int __cdecl swe_MapNodeGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6);   /* 0x4f765e */
char * __cdecl swe_MapDescribe(int what);   /* 0x4f7665 */
int __cdecl swe_MapAlloc(swe_mapnode_map **object);   /* 0x4f76ca */
void __cdecl swe_MapFree(swe_mapnode_map **handle);   /* 0x4f7875 */
int __cdecl swe_MapLoad(void *file, swe_mapnode_map *object);   /* 0x4f797e */
int __cdecl swe_MapSave(void *file, swe_mapnode_map *object, int indent);   /* 0x4f7b6f */
void __cdecl swe_MapBeginUpdateLinks(void);   /* 0x4f7ce4 */
void __cdecl swe_MapEndUpdateLinks(void);   /* 0x4f7ce9 */
void __cdecl swe_MapUpdateLinks(void *object);   /* 0x4f7cee */
void __cdecl swe_MapUpdate(swe_mapnode_map *object, int flag);   /* 0x4f7cfc */
void __cdecl swe_MapAnimate(swe_mapnode_map *object, int progress, int force, int time);   /* 0x4f803d */
void __cdecl swe_MapDraw(swe_mapnode_map *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4f82b7 */
void __cdecl swe_MapMoveToNode(swe_mapnode_map *object);   /* 0x4f940e */
void __cdecl swe_MapProperties(swe_mapnode_map *object);   /* 0x4f9458 */
int __cdecl swe_MapPropertiesProc(bitmap *, bitmap_clip_rect *rect, int item);   /* 0x4f9910 */
void __cdecl swe_MapAnimation(swe_mapnode_map *object);   /* 0x4f9964 */
void __cdecl swe_MapUseMapView(swe_mapnode_map *object);   /* 0x4f9a87 */
void __cdecl swe_MapExport(void *object);   /* 0x4f9afe */
int __cdecl swe_MapDrag(void *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x4f9b03 */
int __cdecl swe_MapActivate(void *object, int x, int y, int buttons);   /* 0x4f9b0a */
int __cdecl swe_MapSetVal(void *object, int what, int p3, int p4, int p5, int p6);   /* 0x4f9b11 */
int __cdecl swe_MapGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6);   /* 0x4f9b18 */
void __cdecl swe_MapReadView(swe_mapnode_map *object);   /* 0x4f9b1f */
int __cdecl swe_RadioRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4f9bb0 */
void __cdecl swe_RadioUnregister(void);   /* 0x4f9bf1 */
int __cdecl swe_RadioStartup(void);   /* 0x4f9c17 */
void __cdecl swe_RadioShutdown(void);   /* 0x4f9c1e */
char * __cdecl swe_RadioDescribe(int what);   /* 0x4f9c23 */
int __cdecl swe_RadioAlloc(swe_radio **object);   /* 0x4f9c88 */
void __cdecl swe_RadioFree(swe_radio **handle);   /* 0x4f9d51 */
int __cdecl swe_RadioLoad(void *file, swe_radio *object);   /* 0x4f9e13 */
int __cdecl swe_RadioSave(void *file, swe_radio *object, int indent);   /* 0x4fa0dd */
void __cdecl swe_RadioBeginUpdateLinks(void);   /* 0x4fa27b */
void __cdecl swe_RadioEndUpdateLinks(void);   /* 0x4fa280 */
void __cdecl swe_RadioUpdateLinks(void *object);   /* 0x4fa285 */
void __cdecl swe_RadioUpdate(swe_radio *object, int flag);   /* 0x4fa28a */
void __cdecl swe_RadioAnimate(swe_radio *object, int progress, int force, int time);   /* 0x4fa5df */
void __cdecl swe_RadioDraw(swe_radio *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4fa683 */
void __cdecl swe_RadioEditText(swe_radio *object);   /* 0x4fa944 */
void __cdecl swe_RadioProperties(swe_radio *object);   /* 0x4fa9a8 */
int __cdecl swe_RadioPropertiesProc(bitmap *, bitmap_clip_rect *rect, int item);   /* 0x4fac9b */
void __cdecl swe_RadioImport(void *object);   /* 0x4fad1d */
void __cdecl swe_RadioExport(void *object);   /* 0x4fad22 */
int __cdecl swe_RadioDrag(void *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x4fad27 */
int __cdecl swe_RadioActivate(swe_radio *object, int x, int y, int buttons);   /* 0x4fad2e */
int __cdecl swe_RadioSetVal(swe_radio *object, int what, int value, int value2, int value3, int value4);   /* 0x4fade4 */
int __cdecl swe_RadioGetVal(swe_radio *object, int what, void *dst, void *dst2, void *dst3, void *dst4);   /* 0x4fae1b */
int __cdecl swe_ArrowRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4fae40 */
void __cdecl swe_ArrowUnregister(void);   /* 0x4fae81 */
int __cdecl swe_ArrowStartup(void);   /* 0x4faea7 */
void __cdecl swe_ArrowShutdown(void);   /* 0x4faeae */
char * __cdecl swe_ArrowDescribe(int what);   /* 0x4faeb3 */
int __cdecl swe_ArrowAlloc(void **object);   /* 0x4faf18 */
void __cdecl swe_ArrowFree(void **handle);   /* 0x4fafbf */
int __cdecl swe_ArrowLoad(void *file, void *object);   /* 0x4fb03a */
int __cdecl swe_ArrowSave(void *file, void *object, int indent);   /* 0x4fb0fd */
void __cdecl swe_ArrowBeginUpdateLinks(void);   /* 0x4fb1d4 */
void __cdecl swe_ArrowEndUpdateLinks(void);   /* 0x4fb1d9 */
void __cdecl swe_ArrowUpdateLinks(void *object);   /* 0x4fb1de */
void __cdecl swe_ArrowUpdate(void *object, int flag);   /* 0x4fb1e3 */
void __cdecl swe_ArrowAnimate(void *object, int progress, int force, int time);   /* 0x4fb1e8 */
void __cdecl swe_ArrowDraw(void *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4fb2b4 */
void __cdecl swe_ArrowModify(void *object);   /* 0x4fbcd6 */
void __cdecl swe_ArrowProperties(void *object);   /* 0x4fbcdb */
int __cdecl swe_ArrowPropertiesProc(bitmap *, bitmap_clip_rect *rect, int item);   /* 0x4fbe07 */
void __cdecl swe_ArrowAnimation(void *object);   /* 0x4fbe2e */
void __cdecl swe_ArrowImport(void *object);   /* 0x4fbfa2 */
void __cdecl swe_ArrowExport(void *object);   /* 0x4fbfa7 */
int __cdecl swe_ArrowDrag(void *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x4fbfac */
int __cdecl swe_ArrowActivate(void *object, int x, int y, int buttons);   /* 0x4fbfb3 */
int __cdecl swe_ArrowSetVal(void *object, int what, int p3, int p4, int p5, int p6);   /* 0x4fbfba */
int __cdecl swe_ArrowGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6);   /* 0x4fbfc1 */
int __cdecl swe_StringRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4fbfd0 */
void __cdecl swe_StringUnregister(void);   /* 0x4fc011 */
int __cdecl swe_StringStartup(void);   /* 0x4fc037 */
void __cdecl swe_StringShutdown(void);   /* 0x4fc03e */
char * __cdecl swe_StringDescribe(int what);   /* 0x4fc043 */
int __cdecl swe_StringAlloc(void **object);   /* 0x4fc0a8 */
void __cdecl swe_StringFree(void **handle);   /* 0x4fc116 */
int __cdecl swe_StringLoad(void *file, void *object);   /* 0x4fc1b2 */
int __cdecl swe_StringSave(void *file, void *object, int indent);   /* 0x4fc252 */
void __cdecl swe_StringBeginUpdateLinks(void);   /* 0x4fc313 */
void __cdecl swe_StringEndUpdateLinks(void);   /* 0x4fc318 */
void __cdecl swe_StringUpdateLinks(void *object);   /* 0x4fc31d */
void __cdecl swe_StringUpdate(void *object, int flag);   /* 0x4fc32b */
void __cdecl swe_StringAnimate(void *object, int progress, int force, int time);   /* 0x4fc367 */
void __cdecl swe_StringDraw(void *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4fc39d */
int __cdecl swe_StringWidgetProc(void *win, int event, int part, void *object, void *param_5, int param_6, int param_7, int param_8);   /* 0x4fc4a2 */
void __cdecl swe_StringModify(void *object);   /* 0x4fc4c5 */
void __cdecl swe_StringProperties(void *object);   /* 0x4fc4d8 */
void __cdecl swe_StringImport(void *object);   /* 0x4fc534 */
void __cdecl swe_StringExport(void *object);   /* 0x4fc539 */
int __cdecl swe_StringDrag(void *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x4fc53e */
int __cdecl swe_StringActivate(void *object, int x, int y, int buttons);   /* 0x4fc545 */
int __cdecl swe_StringSetVal(void *object, int what, int p3, int p4, int p5, int p6);   /* 0x4fc54c */
int __cdecl swe_StringGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6);   /* 0x4fc564 */
int __cdecl swe_TextRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4fc5e0 */
void __cdecl swe_TextUnregister(void);   /* 0x4fc621 */
int __cdecl swe_TextStartup(void);   /* 0x4fc647 */
void __cdecl swe_TextShutdown(void);   /* 0x4fc64e */
char * __cdecl swe_TextDescribe(int what);   /* 0x4fc653 */
int __cdecl swe_TextAlloc(swe_text **object);   /* 0x4fc6b8 */
void __cdecl swe_TextFree(swe_text **handle);   /* 0x4fc796 */
int __cdecl swe_TextLoad(void *file, swe_text *object);   /* 0x4fc91d */
int __cdecl swe_TextSave(void *file, swe_text *object, int indent);   /* 0x4fccc9 */
void __cdecl swe_TextBeginUpdateLinks(void);   /* 0x4fcef9 */
void __cdecl swe_TextEndUpdateLinks(void);   /* 0x4fcf03 */
void __cdecl swe_TextUpdateLinks(void *object);   /* 0x4fcf08 */
void __cdecl swe_TextUpdate(swe_text *object, int flag);   /* 0x4fcf16 */
void __cdecl swe_TextAnimate(swe_text *object, int progress, int force, int time);   /* 0x4fd52a */
void __cdecl swe_TextDraw(swe_text *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4fd870 */
int __cdecl swe_TextScrollProc(void *win, int event, int part, void *object, void *value, int param_6, int param_7, int param_8);   /* 0x4fdfed */
void __cdecl swe_TextEditText(swe_text *object);   /* 0x4fe063 */
void __cdecl swe_TextProperties(swe_text *object);   /* 0x4fe135 */
int __cdecl swe_TextPropertiesProc(bitmap *, bitmap_clip_rect *rect, int item);   /* 0x4fe5b6 */
void __cdecl swe_TextAppearance(swe_text *object);   /* 0x4fe67c */
void __cdecl swe_TextAnimation(swe_text *object);   /* 0x4feb63 */
void __cdecl swe_TextImport(void *object);   /* 0x4fec86 */
void __cdecl swe_TextExport(void *object);   /* 0x4fec8b */
int __cdecl swe_TextDrag(void *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x4fec90 */
int __cdecl swe_TextActivate(void *object, int x, int y, int buttons);   /* 0x4fec97 */
int __cdecl swe_TextSetVal(swe_text *object, int what, int p3, int p4, int p5, int p6);   /* 0x4fec9e */
int __cdecl swe_TextGetVal(swe_text *object, int what, void *p3, void *p4, void *p5, void *p6);   /* 0x4ff076 */
int __cdecl swe_GraphicRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x4ff1f0 */
void __cdecl swe_GraphicUnregister(void);   /* 0x4ff231 */
int __cdecl swe_GraphicStartup(void);   /* 0x4ff257 */
void __cdecl swe_GraphicShutdown(void);   /* 0x4ff347 */
char * __cdecl swe_GraphicDescribe(int what);   /* 0x4ff351 */
int __cdecl swe_GraphicAlloc(swe_graphic **object);   /* 0x4ff3b6 */
void __cdecl swe_GraphicFree(swe_graphic **handle);   /* 0x4ff465 */
int __cdecl swe_GraphicLoad(void *file, swe_graphic *object);   /* 0x4ff501 */
int __cdecl swe_GraphicSave(void *file, swe_graphic *object, int indent);   /* 0x4ff71b */
void __cdecl swe_GraphicBeginUpdateLinks(void);   /* 0x4ff901 */
void __cdecl swe_GraphicEndUpdateLinks(void);   /* 0x4ff906 */
void __cdecl swe_GraphicUpdateLinks(void *object);   /* 0x4ff90b */
void __cdecl swe_GraphicUpdate(swe_graphic *object, int flag);   /* 0x4ff910 */
void __cdecl swe_GraphicAnimate(swe_graphic *object, int progress, int force, int time);   /* 0x4ff94d */
void __cdecl swe_GraphicDraw(swe_graphic *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);   /* 0x4fffd7 */
void __cdecl swe_GraphicManipulate(swe_graphic *object);   /* 0x50037a */
void __cdecl swe_GraphicProperties(swe_graphic *object);   /* 0x5005f6 */
int __cdecl swe_GraphicPropertiesProc(bitmap *, bitmap_clip_rect *rect, int item);   /* 0x500b64 */
void __cdecl swe_GraphicAppearance(swe_graphic *object);   /* 0x500bfa */
void __cdecl swe_GraphicAnimation(swe_graphic *object);   /* 0x500f67 */
void __cdecl swe_GraphicImportBitmapImage(swe_graphic *object);   /* 0x501111 */
void __cdecl swe_GraphicExport(void *object);   /* 0x5011ab */
int __cdecl swe_GraphicDrag(swe_graphic *object, int handle, int *x, int *y, int width, int height, int begin);   /* 0x5011b9 */
int __cdecl swe_GraphicFindColor(uint *palette, int first, int count, int r, int g, int b);   /* 0x50163c */
void __cdecl swe_GraphicCacheFree(void);   /* 0x50168b */
int __cdecl swe_GraphicLoadImage(swe_graphic *object, char *dir, char *file, int resize);   /* 0x5017bc */
bitmap * __cdecl swe_GraphicCopyBitmap(bitmap *, int format, uint *palette);   /* 0x502202 */
swe_graphic_cache_entry * __cdecl swe_GraphicCacheFind(char *filename);   /* 0x50224f */
bitmap * __cdecl swe_GraphicCacheGetFrame(swe_graphic_cache_entry *entry, int frame, uint *palette);   /* 0x5022f1 */
void __cdecl swe_GraphicCachePutFrame(swe_graphic_cache_entry *entry, int frame, bitmap *, uint *palette);   /* 0x50232d */
swe_graphic_cache_entry * __cdecl swe_GraphicCacheAdd(char *filename, int width, int height, int format, int frames);   /* 0x50238c */
void __cdecl swe_GraphicCacheGetInfo(swe_graphic_cache_entry *entry, int *width, int *height, int *format, int *frames);   /* 0x5024dd */
int __cdecl swe_GraphicMirrorImage(bitmap **, int format);   /* 0x50252e */
int __cdecl swe_GraphicMirrorImageVertically(bitmap **, int format);   /* 0x5025be */
int __cdecl swe_GraphicRotateImage90(bitmap **, int format);   /* 0x50264e */
int __cdecl swe_GraphicActivate(void *object, int x, int y, int buttons);   /* 0x5026de */
int __cdecl swe_GraphicSetVal(swe_graphic *object, int what, int p3, int p4, int p5, int p6);   /* 0x5026e5 */
int __cdecl swe_GraphicGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6);   /* 0x502d50 */
int __cdecl swe_DirtyRectRegister(LecShare_ServiceTable *lecshare, char *);   /* 0x502ee0 */
void __cdecl swe_DirtyRectUnregister(void);   /* 0x502f21 */
int __cdecl swe_DirtyRectStartup(void);   /* 0x502f47 */
void __cdecl swe_DirtyRectShutdown(void);   /* 0x502f74 */
void __cdecl swe_DirtyRectClear(void);   /* 0x502f94 */
void __cdecl swe_DirtyRectAdd(int x, int y, int width, int height);   /* 0x50306e */
void __cdecl swe_DirtyRectMerge(bitmap_clip_rect *rect);   /* 0x50309c */
int __cdecl swe_DirtyRectCount(void);   /* 0x50327e */
bitmap_clip_rect * __cdecl swe_DirtyRectGet(int index);   /* 0x503288 */
char * __cdecl swe_DirtyRectDebugDescribe(int index);   /* 0x5032c0 */
void __cdecl swe_DirtyRectDebugSetFlags(uint flags);   /* 0x5032fc */
uint __cdecl swe_DirtyRectDebugGetFlags(void);   /* 0x503309 */
int __cdecl sou_Initialize(void);   /* 0x503320 */
void __cdecl sou_Terminate(void);   /* 0x503363 */
void __cdecl sou_SoundFreeAll(void);   /* 0x503394 */
int __cdecl FUN_005033c5(int sound);   /* 0x5033c5 */
int __cdecl sou_SoundLoad(int sound, int fxid);   /* 0x503407 */
void __cdecl sou_SoundFree(int sound);   /* 0x503456 */
int __cdecl sou_SoundStop(int handle);   /* 0x503469 */
int __cdecl sou_SoundStopAll(void);   /* 0x50347e */
int __cdecl sou_SoundSetHVol(int hvol);   /* 0x503485 */
int __cdecl sou_SoundGetHVol(void);   /* 0x50348c */
int __cdecl sou_SoundStart(int sound, int vol, int pan, int unused4);   /* 0x503493 */
int __cdecl sou_SoundSetVol(int sound, int vol);   /* 0x5034e9 */
int __cdecl sou_SoundGetVol(int sound);   /* 0x503518 */
int __cdecl sou_SoundPlay(int sound, int vol, int pan, int unused4, int unused5);   /* 0x503547 */
void __cdecl sou_SoundLoadAllSounds(void);   /* 0x5035d2 */
int __cdecl GetSavedGames(void *p1);   /* 0x503610 */
int __cdecl SetSavedGame(int p1, int p2, int p3);   /* 0x503625 */
int __cdecl GetHighScores(void *p1);   /* 0x503641 */
int __cdecl SetHighScore(int p1, int p2, int p3, int p4);   /* 0x503656 */
int __cdecl StartGame(int unused1);   /* 0x503677 */
int __cdecl PauseGame(int unused1);   /* 0x503688 */
int __cdecl GetGameData(int kind, int p2, int p3, int p4, void *dst);   /* 0x50369a */
int __cdecl SetGameData(int kind, int p2, int p3, int p4, int value);   /* 0x5036bf */
int __cdecl wor_InsertDisk(int disk, int retry);   /* 0x5036f0 */
int __cdecl wor_SetDiskMessage(char *message);   /* 0x50376f */
#ifndef RS3D_PLATFORM_H   /* the platform has a function of this name */
int __cdecl Sleep(clami_native_context *ctx);   /* 0x5037a0 */
#endif
int __cdecl Delay(clami_native_context *ctx, int delay);   /* 0x5037b1 */
int __cdecl GetTicks(void);   /* 0x50386a */
int __cdecl Priority(clami_native_context *ctx, int priority);   /* 0x503888 */
int __cdecl anm_AnimPlay(char *dir, char *file, int rate, int x, int y, int width, int height, int loops);   /* 0x50389a */
int __cdecl anm_AnimPlayProc(void *anim, bitmap *, uint *palette, uint blit_flags, uint palette_flags);   /* 0x5039a9 */
int __cdecl anm_AnimBlit(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, void *table);   /* 0x503a34 */
int __cdecl anm_AnimSetRate(int rate);   /* 0x503a5d */
int __cdecl ctl_KeyboardQuery(int key);   /* 0x503a64 */
void __cdecl reg_RegistrySetEntry(char *software, char *company, char *product, char *version);   /* 0x503a79 */
int __cdecl reg_RegistryWriteValue(char *name, int value);   /* 0x503a99 */
int __cdecl reg_RegistryReadValue(char *name);   /* 0x503ab2 */
int __cdecl reg_RegistryWriteData(char *name, void *data, int size);   /* 0x503ac7 */
int __cdecl reg_RegistryReadData(char *name, void *data, int size);   /* 0x503ae3 */
int __cdecl reg_RegistryWriteString(char *name, char *str);   /* 0x503aff */
int __cdecl gra_DrawRect(clami_native_context *ctx, int x, int y, int width, int height, uint color);   /* 0x503b18 */
int __cdecl gra_DrawRectAlpha(clami_native_context *ctx, int x, int y, int width, int height, uint color, int alpha);   /* 0x503b64 */
int __cdecl gra_DrawBox(clami_native_context *ctx, int x, int y, int width, int height, uint color);   /* 0x503c86 */
int __cdecl gra_DrawBoxAlpha(clami_native_context *ctx, int x, int y, int width, int height, uint color, int alpha);   /* 0x503cd2 */
int __cdecl gra_DrawLine(clami_native_context *ctx, int x0, int y0, int x1, int y1, uint color);   /* 0x503d22 */
int __cdecl gra_XYPrintTres(clami_native_context *ctx, int p2, int p3, int p4, int p5, int p6, int p7);   /* 0x503de5 */
int __cdecl gra_XYPrintf(clami_native_context *ctx, int x, int y, int default_color, int back_color, uint flags, char *format, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6);   /* 0x503ded */
char * __cdecl strstri(char *, char *str);   /* 0x503e74 */
int __cdecl dbs_Initialize(void);   /* 0x503f00 */
void __cdecl dbs_Terminate(void);   /* 0x503f46 */
void __cdecl dbs_CacheFlush(void);   /* 0x50404f */
dbs_database * __cdecl dbs_DatabaseOpen(char *dir, char *file);   /* 0x504158 */
void __cdecl dbs_DatabaseClose(dbs_database *db);   /* 0x504529 */
int __cdecl dbs_RecordTell(dbs_database *db);   /* 0x5046e9 */
int __cdecl dbs_RecordSeek(dbs_database *db, int offset, int whence);   /* 0x504700 */
int __cdecl dbs_RecordCount(dbs_database *db);   /* 0x504b3f */
int __cdecl dbs_RecordSize(dbs_database *db);   /* 0x504bcc */
int __cdecl dbs_RecordGet(dbs_database *db, char *buffer, int size);   /* 0x504c56 */
int __cdecl dbs_FieldCount(dbs_database *db);   /* 0x504ce6 */
int __cdecl dbs_FieldGet(dbs_database *db, char *buffer, int size, int field);   /* 0x504d91 */
int __cdecl dbs_FieldSize(dbs_database *db, int field);   /* 0x504eaf */
void __cdecl dbs_IndexCreate(char *dir, char *file);   /* 0x504fa7 */
void __cdecl str_CopyLine(char *dst, char *src);   /* 0x505220 */
char * __cdecl str_SkipTokens(char *, int count);   /* 0x505307 */
char * __cdecl str_ReadLong(char *, int *value);   /* 0x50538e */
char * __cdecl str_ReadHexLong(char *, uint *value);   /* 0x5053f4 */
char * __cdecl str_ReadToken(char *, char *token, int size);   /* 0x50545a */
char * __cdecl str_ReadLine(char *, char *line, int size);   /* 0x5054db */
char * __cdecl str_SkipLines(char *, int count);   /* 0x505553 */
void __cdecl prc_WriteRecord(void *file, dbs_database *db, int record, int num_fields);   /* 0x5055c0 */
int __cdecl strcmpi_text(char *s1, char *s2);   /* 0x505714 */
int __cdecl strcmpi(char *s1, char *s2);   /* 0x505849 */
void __cdecl prc_SortDatabase(char *dir, char *file, char *out_dir, char *out_file, int field);   /* 0x5059bb */
void __cdecl prc_FilterDatabase(char *dir, char *file, char *out_dir, char *out_file, int field, char *value, int mode);   /* 0x505c7e */
int __cdecl wor_Initialize(void);   /* 0x505fa0 */
void __cdecl wor_Terminate(void);   /* 0x506146 */
int __cdecl wor_GlobalInitScriptRun(char *dir, char *file);   /* 0x5061bd */
int __cdecl wor_SettingsLoad(char *dir, char *file);   /* 0x506282 */
int __cdecl wor_SettingsSave(void);   /* 0x5062ec */
int __cdecl wor_ObjectLoad(char *dir, char *file);   /* 0x506337 */
int __cdecl wor_SelectedObjectsSave(char *dir, char *file);   /* 0x5063ac */
int __cdecl wor_ViewClear(void);   /* 0x506421 */
int __cdecl wor_ViewLoad(void);   /* 0x5065bc */
int __cdecl wor_ViewAppend(char *dir, char *file);   /* 0x506607 */
int __cdecl wor_ViewLoadFile(char *src, char *file);   /* 0x506620 */
int __cdecl wor_ViewSave(void);   /* 0x5067ca */
void __cdecl wor_LoopScriptsRun(void);   /* 0x5068a1 */
void __cdecl wor_ScriptsDisable(int disable);   /* 0x506940 */
int __cdecl wor_ScriptsDisableProc(void *win, int event, int key, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x5069e6 */
void __cdecl wor_CodeEdit(int which);   /* 0x506a15 */
void __cdecl wor_TemplateSet(int overlay);   /* 0x506aeb */
int __cdecl wor_ViewRead(char *dir, char *file, int append, int quiet);   /* 0x506b4f */
int __cdecl wor_ViewWrite(char *dir, char *file);   /* 0x506f6b */
int __cdecl wor_CursorLoad(char *dir, char *file);   /* 0x5070cc */
void __cdecl wor_CursorFree(void);   /* 0x507136 */
int __cdecl wor_CursorSet(int frame);   /* 0x507178 */
int __cdecl wor_FontLoad(char *dir, char *file);   /* 0x5072bd */
int __cdecl wor_FontFree(int all);   /* 0x507372 */
void __cdecl wor_FontView(void);   /* 0x50749e */
int __cdecl wor_FontViewProc(void *win, int event, int key, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x5075ca */
int __cdecl wor_IndexLoad(void);   /* 0x5076d1 */
void __cdecl wor_IndexFree(void);   /* 0x50771c */
int __cdecl wor_IndexEdit(void);   /* 0x50774a */
int __cdecl wor_MessageProc(void *win, int event, int key, void *text, void *param_5, int param_6, int param_7, int param_8);   /* 0x50777c */
void * __cdecl wor_MessageOpen(char *format, ...);   /* 0x507878 */
int __cdecl wor_MessageClose(void *win);   /* 0x5079ee */
int __cdecl wor_SettingsRead(char *dir, char *file);   /* 0x507a46 */
int __cdecl wor_SettingsWrite(char *dir, char *file);   /* 0x507cb1 */
int __cdecl wor_ObjectRead(char *dir, char *file);   /* 0x507ec5 */
int __cdecl wor_SelectedObjectsWrite(char *dir, char *file);   /* 0x507f5f */
int __cdecl wor_CursorRead(char *dir, char *file);   /* 0x507fef */
int __cdecl wor_FontRead(char *dir, char *file);   /* 0x5080b6 */
int __cdecl wor_IndexRead(char *dir, char *file);   /* 0x50818e */
char * __cdecl wor_ViewGetFile(void);   /* 0x5081c5 */
int __cdecl swe_GuiInitialize(bitmap *, int with_menus);   /* 0x5081d0 */
void __cdecl swe_GuiTerminate(void);   /* 0x50841b */
void __cdecl swe_MenuBarShow(int show);   /* 0x50845f */
void __cdecl swe_CodeEdit(int *code_ref, int symtab, char *name, char *title);   /* 0x50849c */
int __cdecl swe_DatabaseChoose(char *dir, char *file, int *record, int *field);   /* 0x5085a3 */
char * __cdecl swe_DatabaseChooseRecordProc(int index);   /* 0x5086e5 */
char * __cdecl swe_DatabaseChooseFieldProc(int index);   /* 0x508752 */
int __cdecl swe_FileEdit(char *dir, char *file);   /* 0x5087ae */
void __cdecl swe_AlignLeft(void);   /* 0x508a00 */
void __cdecl swe_AlignTop(void);   /* 0x508a9a */
void __cdecl swe_AlignRight(void);   /* 0x508b34 */
void __cdecl swe_AlignBottom(void);   /* 0x508bd4 */
void __cdecl swe_SetLocation(void);   /* 0x508c74 */
int __cdecl animframe_register(LecShare_ServiceTable *lecshare, char *);   /* 0x508d40 */
int __cdecl animframe_config(int option, ...);   /* 0x508d96 */
void __cdecl animframe_unregister(void);   /* 0x508e10 */
int __cdecl animframe_startup(void);   /* 0x508e47 */
void __cdecl animframe_shutdown(void);   /* 0x50909c */
void __cdecl animframe_reset(void);   /* 0x5091cb */
int __cdecl animframe_setup(byte *chunks, int size);   /* 0x50920c */
int __cdecl animframe_parse_blocks(bitmap *, bitmap_clip_rect *clip, int x, int y, uint *palette, uint *blit_flags, uint *palette_flags, int play_flags, int decoder_arg1, int decoder_arg2, byte *block, int size);   /* 0x50931d */
void __cdecl animframe_preload(short *chunk, int size);   /* 0x509a27 */
void * __cdecl animframe_read_preload(int size);   /* 0x509ae2 */
void __cdecl animframe_display(bitmap *, bitmap_clip_rect *rect, int x, int y, uint *palette, uint blit_flags, uint palette_flags, uint flags);   /* 0x509b4d */
char * __cdecl animframe_debug_info(int index);   /* 0x509c06 */
void __cdecl animframe_debug_setflags(uint flags);   /* 0x509c42 */
uint __cdecl animframe_debug_getflags(void);   /* 0x509c4f */
int __cdecl animplay_register(LecShare_ServiceTable *lecshare, char *);   /* 0x509c60 */
int __cdecl animplay_config(void);   /* 0x509cca */
void __cdecl animplay_unregister(void);   /* 0x509cd2 */
int __cdecl animplay_startup(void);   /* 0x509d09 */
void __cdecl animplay_shutdown(void);   /* 0x509e6f */
int __cdecl animplay_play(char *filename, int rate, int flags, int x, int y, int width, int height, int decode_arg1, int decode_arg2, animplay_frame_proc frame_proc, int loops, int buffer_size, int max_frame_size);   /* 0x509f06 */
int __cdecl animplay_open(void **anim, char *filename, int rate, int buffer_size, int max_frame_size, int flags);   /* 0x50a112 */
int __cdecl animplay_get_frame_time(void *anim);   /* 0x50a363 */
int __cdecl animplay_next_frame(void *anim, bitmap *, bitmap_clip_rect *clip, int x, int y, uint *palette, uint *blit_flags, uint *flags, int decode_arg1, int decode_arg2);   /* 0x50a385 */
void __cdecl animplay_display(void *anim, bitmap *, bitmap_clip_rect *rect, int x, int y, uint *palette, uint blit_flags, uint palette_flags, uint flags);   /* 0x50a446 */
void __cdecl animplay_close(void **anim);   /* 0x50a477 */
void __cdecl animplay_set_rate(void *anim, int rate);   /* 0x50a51a */
void __cdecl animplay_reset_timer(void *anim);   /* 0x50a578 */
int __cdecl animplay_frame_due(void *anim);   /* 0x50a5a8 */
int __cdecl animplay_sync_frame(animplay_player *anim, bitmap *, bitmap_clip_rect *clip, int x, int y, uint *palette, uint *blit_flags, uint *flags, int decode_arg1, int decode_arg2);   /* 0x50a5dd */
void __cdecl animplay_sync_timer_proc(int timer, void *anim);   /* 0x50a9f5 */
void __cdecl animplay_frame_timer_proc(int timer, void *anim);   /* 0x50aa09 */
char * __cdecl animplay_debug_info(int index);   /* 0x50aab0 */
void __cdecl animplay_debug_setflags(uint flags);   /* 0x50aaec */
uint __cdecl animplay_debug_getflags(void);   /* 0x50aaf9 */
int __cdecl pageres_register(LecShare_ServiceTable *lecshare, char *);   /* 0x50ab10 */
void __cdecl pageres_unregister(void);   /* 0x50ab51 */
int __cdecl pageres_startup(void);   /* 0x50ab77 */
void __cdecl pageres_shutdown(void);   /* 0x50ac3f */
int __cdecl pageres_open(pageres_page **res, char *name);   /* 0x50ac88 */
int __cdecl pageres_open_pres(pageres_page **res, pageres_pres *pres);   /* 0x50af0f */
void __cdecl pageres_close(pageres_page **res);   /* 0x50b105 */
int __cdecl pageres_draw(void *res, bitmap *, bitmap_clip_rect *clip, int x, int y, uint color, int back_color, int index, uint flags, char *text_pos);   /* 0x50b15e */
int __cdecl pageres_get_count(pageres_page *res);   /* 0x50b333 */
int __cdecl FUN_0050b355(pageres_page *res);   /* 0x50b355 */
int __cdecl FUN_0050b374(pageres_page *res);   /* 0x50b374 */
int __cdecl pageres_get_width(pageres_page *res, int index);   /* 0x50b393 */
int __cdecl pageres_get_height(pageres_page *res, int index);   /* 0x50b3c3 */
int __cdecl pageres_find_cell(bitmap *, int index, bitmap_clip_rect *rect);   /* 0x50b3f3 */
uint __cdecl pageres_get_pixel(bitmap *, int x, int y);   /* 0x50b6a9 */
LecShare_ServiceTable * __cdecl LecShare_Initialize(LecShare_PrintfFnPtr printf_fn, LecShare_ModuleEntry *modules, char *default_config, char *override_config);   /* 0x50b720 */
int __cdecl LecShare_Terminate(void);   /* 0x50b79c */
int __cdecl LecShare_Startup(void);   /* 0x50b840 */
int __cdecl LecShare_Shutdown(void);   /* 0x50b93d */
HMODULE __cdecl LecShare_LoadLibrary(char *file_name, char *proc_name, char *);   /* 0x50ba0e */
void __cdecl LecShare_FreeLibrary(HMODULE module);   /* 0x50ba60 */
FARPROC __cdecl LecShare_GetProcAddress(HMODULE module, char *proc_name);   /* 0x50ba6f */
void __cdecl LecShare_LoadLibraries(LecShare_Library *list);   /* 0x50ba82 */
void __cdecl LecShare_FreeLibraries(LecShare_Library *list);   /* 0x50babd */
void __cdecl LecShare_InitRegistry(char *default_config, char *override_config);   /* 0x50baec */
int __cdecl LecShare_Register(char *name, void *iface);   /* 0x50bb16 */
int __cdecl LecShare_Unregister(char *name);   /* 0x50bbde */
void * __cdecl LecShare_Subscribe(char *name, char *);   /* 0x50bc78 */
int __cdecl LecShare_Unsubscribe(void *iface);   /* 0x50bdbd */
int __cdecl LecShare_BatchSubscribe(LecShare_Subscription *list, char *);   /* 0x50be26 */
int __cdecl LecShare_BatchUnsubscribe(LecShare_Subscription *list);   /* 0x50bf15 */
char * __cdecl LecShare_GetEntry(char *name, int index);   /* 0x50bfb8 */
int __cdecl LecShare_GetNumEntries(char *name);   /* 0x50c1b2 */
LecShare_Entry * __cdecl LecShare_FindEntry(char *name);   /* 0x50c256 */
char * __cdecl LecShare_GetConfigValue(char *name, char *);   /* 0x50c2af */
int __cdecl LecShare_GetKeyLength(char *name);   /* 0x50c5c2 */
int __cdecl LecShare_NullPrintf(char *format, ...);   /* 0x50c66c */
void __cdecl LecShare_StripSpaces(char *str);   /* 0x50c673 */
int __cdecl LecShare_StrCmpI(char *a, char *b);   /* 0x50c6d6 */
int __cdecl LecShare_StrNCmpI(char *a, char *b, int count);   /* 0x50c757 */
int __cdecl animplay_init_player(animplay_player *anim);   /* 0x50c7f0 */
void __cdecl animplay_exit_player(animplay_player *anim);   /* 0x50c864 */
int __cdecl animplay_read_frame(animplay_player *anim, bitmap *, bitmap_clip_rect *clip, int x, int y, uint *palette, uint *blit_flags, uint *flags, uint read_flags, int decoder_arg1, int decoder_arg2);   /* 0x50c869 */
void __cdecl animplay_read_block(animplay_player *anim, int size);   /* 0x50ce75 */
int __cdecl animplay_skip_frame(animplay_player *anim);   /* 0x50cf26 */
int __cdecl animplay_draw_frame(animplay_player *anim, bitmap *, bitmap_clip_rect *clip, int x, int y, uint *palette, uint *blit_flags, uint *flags, uint read_flags, int decoder_arg1, int decoder_arg2);   /* 0x50cf9d */
void __cdecl animplay_handle_header(animplay_player *anim, byte *header, uint *palette, uint *flags);   /* 0x50d03c */
int __cdecl animplay_is_load_pending(animplay_player *anim);   /* 0x50d0cc */
void __cdecl animplay_abort(animplay_player *anim);   /* 0x50d0d7 */
int __cdecl animplay_load(animplay_player *anim, char *filename, int flags, int frames, int to_frame, int preload);   /* 0x50d0ed */
void __cdecl animplay_set_range(animplay_player *anim, int frames, int to_frame);   /* 0x50d146 */
int __cdecl animplay_set_state(animplay_player *anim, int state);   /* 0x50d169 */
int __cdecl bitmap_register(LecShare_ServiceTable *lecshare, char *);   /* 0x50d1d0 */
void __cdecl bitmap_unregister(void);   /* 0x50d211 */
int __cdecl bitmap_startup(void);   /* 0x50d237 */
void __cdecl bitmap_shutdown(void);   /* 0x50d295 */
int __cdecl bitmap_alloc(bitmap **, int width, int height, int type);   /* 0x50d2c7 */
int __cdecl bitmap_create(bitmap **, int width, int height, int format, int pixel_size, int bits_per_pixel, bitmap_format_desc *format_desc);   /* 0x50d91d */
void __cdecl bitmap_free(bitmap **);   /* 0x50dae8 */
int __cdecl script_register(LecShare_ServiceTable *lecshare, char *);   /* 0x50db50 */
int __cdecl script_config(int option, ...);   /* 0x50dbce */
void __cdecl script_unregister(void);   /* 0x50dc94 */
int __cdecl script_startup(void);   /* 0x50dccb */
void __cdecl script_shutdown(void);   /* 0x50ddc0 */
int __cdecl code_init(int max_code, int max_threads, clami_native *natives, clami_constant *constants);   /* 0x50de1c */
void __cdecl code_exit(void);   /* 0x50df82 */
void __cdecl code_freeall(void);   /* 0x50dfef */
int __cdecl code_load(void *file, int symtab);   /* 0x50e0b5 */
void __cdecl code_save(void *file, int code, int indent);   /* 0x50e643 */
int __cdecl code_savestate(void *file);   /* 0x50e82e */
int __cdecl code_loadstate(void *file);   /* 0x50eed9 */
int __cdecl code_create(char *text, int symtab, char *name, int size, uint flags);   /* 0x50f421 */
int __cdecl code_allocstr(int size, int symtab, char *name);   /* 0x50f4a3 */
int __cdecl code_alloc(int size, int symtab, char *name, size_t len);   /* 0x50f4c9 */
int __cdecl code_include(int code);   /* 0x50f5d2 */
int __cdecl code_uninclude(int code);   /* 0x50fbaa */
void __cdecl code_free(int code);   /* 0x50fe7e */
void __cdecl code_stop(int code);   /* 0x50ff08 */
char * __cdecl code_getsource(int code);   /* 0x51002c */
char * __cdecl code_getline(int code, int line);   /* 0x5100ca */
int __cdecl code_countlines(int code);   /* 0x510206 */
int * __cdecl code_definesub(int symtab, int statics, int thread, char *name, size_t len, char *start, char *end);   /* 0x51027d */
int __cdecl code_call(int symtab, int parent, char *name, size_t len);   /* 0x510367 */
int __cdecl code_compile(int code, int start_state);   /* 0x510534 */
void __cdecl code_freevar(int *var);   /* 0x510839 */
void __cdecl code_run(int code, int owner);   /* 0x510881 */
void __cdecl code_stopowner(int owner);   /* 0x510913 */
int __cdecl thread_create(int code, int parent, int start, int end, int owner);   /* 0x510a49 */
void __cdecl thread_free(clami_thread *thread);   /* 0x510c44 */
void __cdecl code_runthreads(wor_script_env *user, int group);   /* 0x510c8e */
int __cdecl code_isrunning(int code);   /* 0x510f79 */
int __cdecl code_isownerrunning(int owner);   /* 0x510fdb */
int __cdecl code_getnativecount(void);   /* 0x511041 */
int __cdecl code_getconstantcount(void);   /* 0x51104b */
clami_native * __cdecl code_getnative(int index);   /* 0x511055 */
clami_constant * __cdecl code_getconstant(int index);   /* 0x511068 */
void __cdecl thread_reporterror(clami_thread *thread, char *pc);   /* 0x511079 */
int __cdecl code_getposition(int code, int *column, int *line, char *pos);   /* 0x5113ce */
void __cdecl script_debug_dump(void);   /* 0x511486 */
char * __cdecl script_debug_info(int index);   /* 0x511679 */
void __cdecl script_debug_setflags(uint flags);   /* 0x5116b5 */
uint __cdecl script_debug_getflags(void);   /* 0x5116c2 */
void __cdecl code_trimcpy(char *dst, char *src);   /* 0x5116cc */
char * __cdecl code_skipwords(char *s, int count);   /* 0x511798 */
int __cdecl symtable_register(LecShare_ServiceTable *lecshare, char *);   /* 0x511800 */
int __cdecl symtable_config(int option, ...);   /* 0x51184b */
void __cdecl symtable_unregister(void);   /* 0x5118a8 */
int __cdecl symtable_startup(void);   /* 0x5118ce */
void __cdecl symtable_shutdown(void);   /* 0x511974 */
int __cdecl symtable_init(int max);   /* 0x5119be */
void __cdecl symtable_exit(void);   /* 0x511a56 */
void __cdecl symtable_reset(void);   /* 0x511ab8 */
int __cdecl symtable_savestate(void *file);   /* 0x511ad0 */
int __cdecl symtable_loadstate(void *file);   /* 0x512120 */
int __cdecl symtable_create(int parent);   /* 0x512494 */
void __cdecl symtable_free(int symtab);   /* 0x51253f */
void * __cdecl variable_allocstr(int symtab, char *name, int type, int count);   /* 0x5125c1 */
void * __cdecl variable_alloc(int symtab, char *name, int type, int count, int len);   /* 0x5125eb */
void __cdecl variable_free(void *var);   /* 0x5128c2 */
void * __cdecl variable_findstr(int symtab, char *name, int *type, int *count);   /* 0x512923 */
void * __cdecl variable_find(int symtab, char *name, int *type, int *count, int len);   /* 0x51294d */
void * __cdecl variable_fetch(int symtab, char *name, int *type, int *count, int len, int search_parents);   /* 0x512970 */
int __cdecl variable_getval(void *var, int index);   /* 0x512a8a */
int __cdecl variable_setval(void *var, int index, int value);   /* 0x512bbf */
int __cdecl variable_rename(int symtab, char *name, void *var);   /* 0x512cf2 */
int __cdecl variable_resize(int symtab, int count, void **var);   /* 0x512d93 */
void __cdecl symtable_dump(char *title, int symtab);   /* 0x512e58 */
int __cdecl sleep(clami_native_context *ctx);   /* 0x512f00 */
int __cdecl code_initinterp(clami_native *natives, int num_natives, clami_constant *constants, int num_constants, clami_symtable_services *symtab);   /* 0x512f20 */
void __cdecl code_exitinterp(void);   /* 0x512f52 */
int __cdecl code_docompile(clami_context *ctx, int mode, char *out, int *out_len, int out_max);   /* 0x512f57 */
int __cdecl code_interpret(clami_context *ctx, int single_step);   /* 0x512fd0 */
int __cdecl code_startstatement(clami_context *ctx, int keyword);   /* 0x51380b */
int __cdecl code_continuestatement(clami_context *ctx, int token, char *start, int len);   /* 0x513f69 */
int __cdecl code_startdeclaration(clami_context *ctx, int keyword);   /* 0x51507e */
int __cdecl code_continuedeclaration(clami_context *ctx, int token, char *start, int len);   /* 0x5153c3 */
int __cdecl code_bindparams(clami_context *ctx, int token, char *start, int len);   /* 0x51663c */
int __cdecl code_evaluate(clami_context *ctx);   /* 0x516b91 */
int __cdecl code_internstring(clami_context *ctx, char *text, int len, char **result);   /* 0x518207 */
int __cdecl code_callfunction(clami_context *ctx, int func, int len, int *result);   /* 0x518651 */
int __cdecl code_getoperand(clami_context *ctx, char *name, int len, int index, int subscript, int *value);   /* 0x518bcb */
int __cdecl code_reduce(clami_context *ctx, int op);   /* 0x518e5d */
int __cdecl code_applyoperator(clami_context *ctx, int left, int right, int op_index, int *result);   /* 0x51927d */
int __cdecl code_reporterror(int err);   /* 0x519aea */
int __cdecl code_emitjump(clami_context *ctx);   /* 0x519dc8 */
int __cdecl code_patchjump(clami_context *ctx);   /* 0x519ef7 */
int __cdecl code_getbody(clami_context *ctx, int *start, int *len);   /* 0x51a05b */
int __cdecl code_skipspace(clami_context *ctx);   /* 0x51a229 */
int __cdecl code_getkeyword(clami_context *ctx, int peek);   /* 0x51a398 */
int __cdecl code_followjump(clami_context *ctx, int peek);   /* 0x51a7b2 */
int __cdecl code_getsymbol(clami_context *ctx, int *start, int *len);   /* 0x51a841 */
int __cdecl code_getarrayinit(clami_context *ctx);   /* 0x51abfe */
int __cdecl code_getprimary(clami_context *ctx, int *token, int *len);   /* 0x51adf5 */
int __cdecl code_getoperator(clami_context *ctx, int unary);   /* 0x51bc84 */
int __cdecl code_getterminator(clami_context *ctx, int level);   /* 0x51c12c */
int __cdecl palette_find_color_wrapper(uint *palette, int first, int count, int r, int g, int b);   /* 0x51c400 */
int __cdecl palette_find_color(hal_rgba *palette, int first, int count, int r, int g, int b);   /* 0x51c425 */
void __cdecl bitmap_count_colors(bitmap *, bitmap_clip_rect *rect, int *counts, int weight, int clear);   /* 0x51c4e0 */
void __cdecl bitmap_quantize_colors(byte *palette, int *counts, int num_colors, int num_boxes, char *out_palette, int *out_counts);   /* 0x51c61d */
int __cdecl bitmap_build_color_boxes(bitmap_color_box_entry *out, uint *palette, int first, int count);   /* 0x51c842 */
int __cdecl bitmap_find_color_box(bitmap_color_box_entry *boxes, int count, byte r, byte g, byte b);   /* 0x51ca71 */
void __cdecl bitmap_calc_color_box(bitmap_color_box *, byte *palette, int count, int *counts);   /* 0x51cb26 */
void __cdecl bitmap_split_color_box(bitmap_color_box *boxes, int num_boxes, byte *palette, int num_colors, int *counts);   /* 0x51cd7e */
void __cdecl palette_find_extremes(byte *palette, int first, int count, int *darkest, int *brightest);   /* 0x51cee0 */
void __cdecl palette_calc_contrast(byte *palette, int count, int *contrast, int *brightness);   /* 0x51cfb1 */
void __cdecl palette_apply_contrast(byte *dst, int count, int contrast, int brightness, byte *src);   /* 0x51d12d */
int __cdecl stdfile_register(LecShare_ServiceTable *lecshare, char *);   /* 0x51d2a0 */
void __cdecl stdfile_unregister(void);   /* 0x51d2e1 */
int __cdecl stdfile_startup(void);   /* 0x51d307 */
void __cdecl stdfile_shutdown(void);   /* 0x51d349 */
void * __cdecl stdfile_open(char *name, char *mode);   /* 0x51d360 */
void __cdecl stdfile_close(void *file);   /* 0x51d378 */
int __cdecl stdfile_read(void *file, void *buf, int count);   /* 0x51d38d */
int __cdecl stdfile_write(void *file, void *buf, int count);   /* 0x51d3a9 */
int __cdecl stdfile_tell(void *file);   /* 0x51d3c5 */
void __cdecl stdfile_seek(void *file, int offset, int whence);   /* 0x51d3da */
void __cdecl stdfile_flush(void *file);   /* 0x51d3f6 */
int __cdecl stdfile_length(void *file);   /* 0x51d40b */
char * __cdecl stdfile_gets(void *file, char *buf, int size);   /* 0x51d467 */
int __cdecl stdfile_eof(void *file);   /* 0x51d4e2 */
void __cdecl stdfile_printf(void *file, char *format, ...);   /* 0x51d50c */
int __cdecl stdfile_getc(void *file);   /* 0x51d56d */
int __cdecl stdfile_putc(void *file, int c);   /* 0x51d5ad */
int __cdecl streamer_register(LecShare_ServiceTable *lecshare, char *);   /* 0x51d5f0 */
void __cdecl streamer_unregister(void);   /* 0x51d631 */
int __cdecl streamer_startup(void);   /* 0x51d657 */
void __cdecl streamer_shutdown(void);   /* 0x51d6d4 */
int __cdecl streamer_create(void **streamer, uint buffer_size, int max_frame_size);   /* 0x51d6fd */
void __cdecl streamer_destroy(void **streamer);   /* 0x51d815 */
void __cdecl streamer_close(void *streamer);   /* 0x51d8af */
void __cdecl streamer_fill(void *streamer, int max_bytes);   /* 0x51d92b */
int __cdecl streamer_open(void *streamer, char *name, int offset);   /* 0x51db06 */
int __cdecl streamer_open_file(void *streamer);   /* 0x51db85 */
int __cdecl streamer_is_ready(void *streamer);   /* 0x51dd1a */
int __cdecl streamer_get_frame(void *streamer, int frame_size);   /* 0x51dd4f */
int __cdecl streamer_rewind(void *streamer);   /* 0x51deff */
int __cdecl streamer_has_bytes(void *streamer, int size);   /* 0x51df47 */
int __cdecl streamer_get_fill(void *streamer);   /* 0x51df9f */
int __cdecl zfilio_register(LecShare_ServiceTable *lecshare, char *);   /* 0x51e020 */
int __cdecl zfilio_config(int option, ...);   /* 0x51e061 */
void __cdecl zfilio_unregister(void);   /* 0x51e0f6 */
int __cdecl zfilio_startup(void);   /* 0x51e11c */
void __cdecl zfilio_shutdown(void);   /* 0x51e1b5 */
void * __cdecl zfilio_open(char *path, char *mode);   /* 0x51e1fa */
void __cdecl zfilio_close(void *file);   /* 0x51e3f9 */
int __cdecl zfilio_read(void *file, void *buf, int count);   /* 0x51e460 */
int __cdecl zfilio_write(void *file, void *buf, int count);   /* 0x51e515 */
int __cdecl zfilio_tell(void *file);   /* 0x51e596 */
void __cdecl zfilio_seek(void *file, int offset, int whence);   /* 0x51e5e1 */
void __cdecl zfilio_flush(void *file);   /* 0x51e665 */
int __cdecl bundle_prompt_disk(int disk, int retry);   /* 0x51e6b0 */
int __cdecl bundle_register(LecShare_ServiceTable *lecshare, char *);   /* 0x51e6d8 */
int __cdecl bundle_config(int option, ...);   /* 0x51e765 */
void __cdecl bundle_unregister(void);   /* 0x51e8b4 */
int __cdecl bundle_startup(void);   /* 0x51e8eb */
void __cdecl bundle_shutdown(void);   /* 0x51ebd3 */
int __cdecl bundle_find_full_bundle(void);   /* 0x51ec8a */
void * __cdecl bundle_open(char *name, char *mode);   /* 0x51ed88 */
uint __cdecl bundle_hash_name(char *name, bundle_dir_header *dir);   /* 0x51f621 */
void __cdecl bundle_close(void *file);   /* 0x51f6d7 */
int __cdecl bundle_read(void *file, void *buf, int count);   /* 0x51f725 */
int __cdecl bundle_write(void *file, void *buf, int count);   /* 0x51f86c */
int __cdecl bundle_tell(void *file);   /* 0x51f89f */
void __cdecl bundle_seek(void *file, int offset, int whence);   /* 0x51f8cf */
void __cdecl bundle_flush(void *file);   /* 0x51f989 */
char * __cdecl bundle_debug_info(int index);   /* 0x51f9b1 */
void __cdecl bundle_debug_setflags(uint flags);   /* 0x51f9ed */
uint __cdecl bundle_debug_getflags(void);   /* 0x51f9fa */
int __cdecl bundle_open_bundle(bundle_node *bundle);   /* 0x51fa04 */
int __cdecl cache_register(LecShare_ServiceTable *lecshare, char *);   /* 0x51fbe0 */
int __cdecl cache_config(int option, ...);   /* 0x51fc36 */
void __cdecl cache_unregister(void);   /* 0x51fcb0 */
int __cdecl cache_startup(void);   /* 0x51fce7 */
void __cdecl cache_shutdown(void);   /* 0x51fda4 */
void * __cdecl cache_open(char *name, char *mode);   /* 0x51fe07 */
void __cdecl cache_close(void *file);   /* 0x5202f1 */
int __cdecl cache_read(void *file, void *buf, int count);   /* 0x52043f */
int __cdecl cache_write(void *file, void *buf, int count);   /* 0x520678 */
int __cdecl cache_tell(void *file);   /* 0x5206ad */
void __cdecl cache_seek(cache_handle *file, int offset, int whence);   /* 0x5206eb */
void __cdecl cache_flush(cache_handle *file);   /* 0x52079c */
void __cdecl cache_free_handle(cache_handle *handle);   /* 0x5207be */
void __cdecl cache_free_entry(cache_entry *entry);   /* 0x5207f6 */
char * __cdecl cache_debug_info(int index);   /* 0x52089a */
void __cdecl cache_debug_setflags(uint flags);   /* 0x5208d6 */
uint __cdecl cache_debug_getflags(void);   /* 0x5208e3 */
void __cdecl cache_dump(void);   /* 0x5208ed */
int __cdecl stdio_register(LecShare_ServiceTable *lecshare, char *);   /* 0x520a20 */
void __cdecl stdio_unregister(void);   /* 0x520a61 */
int __cdecl stdio_startup(void);   /* 0x520a87 */
void __cdecl stdio_shutdown(void);   /* 0x520a8e */
FILE * __cdecl stdio_open(char *name, char *mode);   /* 0x520a93 */
void __cdecl stdio_close(FILE *file);   /* 0x520abf */
int __cdecl stdio_read(FILE *file, void *buf, int count);   /* 0x520ad0 */
int __cdecl stdio_write(FILE *file, void *buf, int count);   /* 0x520aeb */
int __cdecl stdio_tell(FILE *file);   /* 0x520b06 */
void __cdecl stdio_seek(FILE *file, int offset, int whence);   /* 0x520b17 */
void __cdecl stdio_flush(FILE *file);   /* 0x520b30 */
int __cdecl directory_register(LecShare_ServiceTable *lecshare, char *);   /* 0x520b50 */
void __cdecl directory_unregister(void);   /* 0x520b91 */
int __cdecl directory_startup(void);   /* 0x520bb7 */
void __cdecl directory_shutdown(void);   /* 0x520bf9 */
void __cdecl directory_set_drive(int drive, int *result);   /* 0x520c10 */
void __cdecl directory_get_drive(int *drive);   /* 0x520c2a */
int __cdecl directory_exists(char *name);   /* 0x520c39 */
void __cdecl directory_rename(char *old_name, char *new_name);   /* 0x520c61 */
void __cdecl directory_remove(char *name);   /* 0x520c76 */
int __cdecl directory_list(char *dir, char *names, int max_names, char *pattern, uint flags);   /* 0x520c87 */
int __cdecl directory_get_cwd(char *buf, int maxlen);   /* 0x520df7 */
int __cdecl directory_get_parent(char *dest, char *path);   /* 0x520e7d */
int __cdecl directory_resolve(char *dest, char *base, char *path, int maxlen);   /* 0x520f09 */
int __cdecl directory_get_drives(char *drives, int max_drives, int unused3);   /* 0x5210a1 */
int __cdecl directory_open_file(char *name, int unused2, HANDLE *file);   /* 0x521148 */
BOOL __cdecl directory_close_file(HANDLE file);   /* 0x52117f */
BOOL __cdecl directory_get_file_time(HANDLE file, LPWORD dos_date, LPWORD dos_time);   /* 0x52118e */
int __cdecl blocky16_register(LecShare_ServiceTable *lecshare, char *);   /* 0x52c5a0 */
int __cdecl blocky16_config(int tag, ...);   /* 0x52c5e1 */
void __cdecl blocky16_unregister(void);   /* 0x52c68e */
int __cdecl blocky16_startup(void);   /* 0x52c6b4 */
void __cdecl blocky16_shutdown(void);   /* 0x52c731 */
char * __cdecl blocky16_info(int what);   /* 0x52c75f */
uint __cdecl blocky16_get_id(void);   /* 0x52c79b */
int __cdecl blocky16_get_flags(void);   /* 0x52c7a5 */
void __cdecl blocky16_reset(void);   /* 0x52c7ac */
int __cdecl blocky16_setup(void *chunk, int size);   /* 0x52c7b6 */
int __cdecl blocky16_alloc_buffers(int width, int height, int type);   /* 0x52c839 */
void __cdecl blocky16_free_buffers(void);   /* 0x52c9e3 */
int __cdecl blocky16_decode(bitmap *dst, bitmap_clip_rect *clip, int x, int y, void *palette, void *frame, int size, int flags, int unused9, int unused10);   /* 0x52ca81 */
int __cdecl FUN_0052caaa(void);   /* 0x52caaa */
int __cdecl blocky16_get_info(blocky16_frame_header *header, int what, int *p3, int *p4, int *width, int *height);   /* 0x52cab2 */
void __cdecl blocky16_build_offsets(int width);   /* 0x52cb19 */
void __cdecl blocky16_build_glyphs(int size);   /* 0x52cd87 */
int __cdecl blocky16_decode_frame(bitmap *dst, bitmap_clip_rect *clip, int x, int y, void *palette, void *frame, int flags);   /* 0x52d756 */
void __cdecl blocky16_build_color_table(bitmap *dst);   /* 0x52de50 */
void __cdecl blocky16_decode_codec1(ushort *dst, ushort *src, int width, int height);   /* 0x52df63 */
ushort __cdecl blocky16_average_pixels(ushort pixel_a, ushort pixel_b);   /* 0x52e0d2 */
void __cdecl blocky16_decode_codec7(ushort *dst, byte *src, int width, int height, ushort *table);   /* 0x52e146 */
void __cdecl blocky16_expand_half_8bit(void *dst, byte *src, int stride, int height, byte *average);   /* 0x52e2d0 */
void __cdecl blocky16_decode_codec2(void *dst, byte *stream, int ref1_delta, int ref2_delta, int width, short *motion_table, short *fill_colors, int height, int unused9, blocky16_glyph4 *glyphs4, blocky16_glyph8 *glyphs8, ushort *color_table);   /* 0x52e351 */
byte * __cdecl blocky16_decode_block8(byte *stream, void *dst, int stride);   /* 0x52e40e; custom storage [['ESI'], ['EDI'], ['EBP']], purge 0: no convention compiles to it */
byte * __cdecl blocky16_decode_block4(byte *stream, void *dst, int stride);   /* 0x52e7a3; custom storage [['ESI'], ['EDI'], ['EBP']], purge 0: no convention compiles to it */
byte * __cdecl blocky16_decode_block2(byte *stream, void *dst, int stride);   /* 0x52e967; custom storage [['ESI'], ['EDI'], ['EBP']], purge 0: no convention compiles to it */
void __cdecl bitmap_blit(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette);   /* 0x52ea80 */
void __cdecl bitmap_blit_table(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, void *table);   /* 0x52eaa7 */
void __cdecl bitmap_clear(bitmap *, uint color);   /* 0x52ede0 */
void __cdecl bitmap_blit_alpha(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, ushort alpha);   /* 0x52ee70 */
void __cdecl bitmap_blit_alpha_any(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src, void *palette, int width, int height, uint alpha, int depth);   /* 0x52f151 */
void __cdecl bitmap_blit_alpha_8_to_any(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src, void *palette, int width, int height, uint alpha, int depth);   /* 0x52f432 */
void __cdecl bitmap_blit_alpha_8_to_8(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src, void *palette, int width, int height, uint alpha);   /* 0x52f463 */
int __cdecl bitmap_build_palette_table(bitmap *src, bitmap *dst, void *table, void *palette);   /* 0x52f520 */
int __cdecl bitmap_convert_pixels(void *src, bitmap *src_bitmap, int count, void *palette, void *dst, bitmap *dst_bitmap, void *table);   /* 0x52f592 */
int __cdecl bitmap_unpack_pixels(void *src, bitmap *, int count, void *palette, void *rgba);   /* 0x52f874 */
int __cdecl bitmap_pack_pixels(void *dst, bitmap *, int count, void *palette, void *rgba);   /* 0x53000e */
void __cdecl memory_copy_rect(void *dst, void *src, int dst_x, int dst_y, int src_x, int src_y, int width, int height, int dst_pitch, int src_pitch);   /* 0x5307c0 */
void __cdecl bitmap_fill_rect(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, uint color);   /* 0x530830 */
void __cdecl bitmap_draw_line(bitmap *, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, uint color);   /* 0x5309e0 */
void __cdecl bitmap_fill_row(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, uint color);   /* 0x531bee */
void __cdecl bitmap_fill_column(bitmap *, bitmap_clip_rect *clip, int x, int y, int height, uint color);   /* 0x531d2c */
void __cdecl bitmap_draw_rect(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, uint color);   /* 0x531f90 */
void __cdecl bitmap_fill_rect_alpha(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, uint color, int alpha);   /* 0x532030 */
void __cdecl bitmap_fill_ellipse(bitmap *, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, uint color);   /* 0x5323b0 */
void __cdecl bitmap_scale_8(bitmap *dst, bitmap *src, int dst_x, int dst_y, int dst_width, int dst_height, int src_x, int src_y, int src_width, int src_height, uint *palette, int first, int count);   /* 0x532640 */
void __cdecl bitmap_scale_8_row(int *red, int *green, int *blue, int *weight, int *alpha, byte *src_row, uint *palette, int from, int to, int row_weight, byte unused);   /* 0x5328ec */
void __cdecl bitmap_stretch_blit(bitmap *dst, bitmap_clip_rect *clip, int x, int y, int width, int height, bitmap *src, int src_x, int src_y, int src_width, int src_height);   /* 0x532ae0 */
void __cdecl bitmap_blit_rotate_90(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette);   /* 0x532b90 */
void __cdecl bitmap_blit_flip_x(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette);   /* 0x532eff */
void __cdecl bitmap_blit_flip_y(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette);   /* 0x533267 */
void __cdecl bitmap_blit_color(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, ushort alpha, uint color);   /* 0x533420 */
void __cdecl bitmap_blit_color_any(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src, void *palette, int width, int height, uint alpha, uint color, int depth);   /* 0x53370d */
void __cdecl bitmap_blit_color_8_to_any(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src, void *palette, int width, int height, uint alpha, uint color, int depth);   /* 0x533a05 */
void __cdecl bitmap_blit_color_8_to_8(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src, void *palette, int width, int height, uint alpha, uint color);   /* 0x533a3a */
void __cdecl bitmap_fill_pixels(void *dst, bitmap *, int count, byte *pixel);   /* 0x533ae0 */
void __cdecl bitmap_map_pixels8(void *dst, byte *src, int count, int size, void *table);   /* 0x533ca4 */
void __cdecl bitmap_map_pixels16(void *dst, ushort *src, int count, int size, void *table);   /* 0x533d46 */
void __cdecl bitmap_pack_555(void *dst, void *rgba, int count);   /* 0x533dfc */
void __cdecl bitmap_unpack_555(void *rgba, void *src, int count);   /* 0x533e76 */
void __cdecl bitmap_pack_565(void *dst, void *rgba, int count);   /* 0x533efa */
void __cdecl bitmap_unpack_565(void *rgba, void *src, int count);   /* 0x533f74 */
void __cdecl bitmap_pack_bgr565(void *dst, void *rgba, int count);   /* 0x533ff8 */
void __cdecl bitmap_unpack_bgr565(void *rgba, void *src, int count);   /* 0x534065 */
void __cdecl bitmap_draw_line_pixels(bitmap *, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, int src_width, byte *src_row);   /* 0x5340d0 */
int __cdecl img_writetga_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x536070 */
void __cdecl img_writetga_Unregister(void);   /* 0x5360b1 */
int __cdecl img_writetga_Startup(void);   /* 0x5360d7 */
void __cdecl img_writetga_Shutdown(void);   /* 0x53618f */
char * __cdecl img_writetga_Info(int what);   /* 0x5361cb */
int __cdecl img_writetga_CheckExtension(char *filename);   /* 0x53628b */
int __cdecl img_writetga_Open(void **handle, char *filename);   /* 0x5362cd */
void __cdecl img_writetga_Close(void **handle);   /* 0x5363c4 */
int __cdecl FUN_0053642a(void *handle, int unused2, int unused3, int unused4);   /* 0x53642a */
int __cdecl img_writetga_PutFrame(void *handle, bitmap *, uint *palette);   /* 0x53643a */
int __cdecl img_writetga_Save(bitmap *, uint *palette, char *filename);   /* 0x5367c4 */
int __cdecl FUN_00536812(void *handle, int unused2, int unused3, int unused4, int unused5, int unused6);   /* 0x536812 */
int __cdecl FUN_0053681a(void *handle, int unused2, int unused3, int unused4, int unused5, int unused6);   /* 0x53681a */
int __cdecl img_writeauto_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x536830 */
void __cdecl img_writeauto_Unregister(void);   /* 0x536871 */
int __cdecl img_writeauto_Startup(void);   /* 0x536897 */
void __cdecl img_writeauto_Shutdown(void);   /* 0x536914 */
char * __cdecl img_writeauto_Info(int what);   /* 0x53693d */
int __cdecl img_writeauto_Recognize(char *filename);   /* 0x536a8e */
int __cdecl img_writeauto_Open(void **handle, char *filename);   /* 0x536a95 */
void __cdecl img_writeauto_Close(void **handle);   /* 0x536c18 */
int __cdecl FUN_00536c79(void *handle, int param_2, int param_3, int param_4);   /* 0x536c79 */
int __cdecl img_writeauto_PutFrame(void *handle, bitmap *, uint *palette);   /* 0x536ca5 */
int __cdecl img_writeauto_Save(bitmap *, uint *palette, char *filename);   /* 0x536ccd */
int __cdecl FUN_00536d1b(void *handle, int param_2, int param_3, int param_4, int param_5, int param_6);   /* 0x536d1b */
int __cdecl FUN_00536d4f(void *handle, int param_2, int param_3, int param_4, int param_5, int param_6);   /* 0x536d4f */
int __cdecl img_readjpeg_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x536d90 */
void __cdecl img_readjpeg_Unregister(void);   /* 0x536dd1 */
int __cdecl img_readjpeg_Startup(void);   /* 0x536df7 */
void __cdecl img_readjpeg_Shutdown(void);   /* 0x536eaf */
char * __cdecl img_readjpeg_Info(int what);   /* 0x536eeb */
int __cdecl img_readjpeg_Recognize(char *filename, int pass);   /* 0x536fab */
int __cdecl img_readjpeg_Open(void **handle, char *filename);   /* 0x536fed */
void __cdecl img_readjpeg_Close(void **handle);   /* 0x53713f */
int __cdecl img_readjpeg_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames);   /* 0x5371ab */
int __cdecl img_readjpeg_GetFrame(void *handle, bitmap *, uint *palette);   /* 0x53721c */
int __cdecl img_readjpeg_Load(bitmap *, uint *palette, char *filename);   /* 0x537455 */
int __cdecl img_readtga_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x5374b0 */
void __cdecl img_readtga_Unregister(void);   /* 0x5374f1 */
int __cdecl img_readtga_Startup(void);   /* 0x537517 */
void __cdecl img_readtga_Shutdown(void);   /* 0x5375cf */
char * __cdecl img_readtga_Info(int what);   /* 0x53760b */
int __cdecl img_readtga_Recognize(char *filename, int pass);   /* 0x5376cb */
int __cdecl img_readtga_Open(void **handle, char *filename);   /* 0x53770d */
void __cdecl img_readtga_Close(void **handle);   /* 0x537855 */
int __cdecl img_readtga_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames);   /* 0x5378bb */
int __cdecl img_readtga_GetFrame(void *handle, bitmap *, uint *palette);   /* 0x537992 */
int __cdecl img_readtga_ReadRLE(void *file, void *dst, int bpp, int count);   /* 0x537faf */
int __cdecl img_readtga_Load(bitmap *, uint *palette, char *filename);   /* 0x538195 */
int __cdecl img_readbm_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x5381f0 */
void __cdecl img_readbm_Unregister(void);   /* 0x538231 */
int __cdecl img_readbm_Startup(void);   /* 0x538257 */
void __cdecl img_readbm_Shutdown(void);   /* 0x53830f */
char * __cdecl img_readbm_Info(int what);   /* 0x53834b */
int __cdecl img_readbm_Recognize(char *filename, int pass);   /* 0x53840b */
int __cdecl img_readbm_Open(void **handle, char *filename);   /* 0x5384df */
void __cdecl img_readbm_Close(void **handle);   /* 0x538724 */
int __cdecl img_readbm_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames);   /* 0x538790 */
int __cdecl img_readbm_GetFrame(void *handle, bitmap *, uint *palette);   /* 0x538902 */
int __cdecl img_readbm_ReadRLE(void *file, void *dst, int bpp, int count);   /* 0x538ee3 */
int __cdecl img_readbm_Load(bitmap *, uint *palette, char *filename);   /* 0x539294 */
int __cdecl img_readgif_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x5392f0 */
void __cdecl img_readgif_Unregister(void);   /* 0x539331 */
int __cdecl img_readgif_Startup(void);   /* 0x539357 */
void __cdecl img_readgif_Shutdown(void);   /* 0x5393d4 */
char * __cdecl img_readgif_Info(int what);   /* 0x5393fd */
int __cdecl img_readgif_Recognize(char *filename, int pass);   /* 0x5394bd */
int __cdecl img_readgif_Open(void **handle, char *filename);   /* 0x539582 */
void __cdecl img_readgif_Close(void **handle);   /* 0x539709 */
int __cdecl img_readgif_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames);   /* 0x53976f */
int __cdecl img_readgif_GetFrame(void *handle, bitmap *, uint *palette);   /* 0x5397de */
int __cdecl img_readgif_Load(bitmap *, uint *palette, char *filename);   /* 0x539d30 */
int __cdecl img_readpcx_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x539d80 */
void __cdecl img_readpcx_Unregister(void);   /* 0x539dc1 */
int __cdecl img_readpcx_Startup(void);   /* 0x539de7 */
void __cdecl img_readpcx_Shutdown(void);   /* 0x539e64 */
char * __cdecl img_readpcx_Info(int what);   /* 0x539e8d */
int __cdecl img_readpcx_Recognize(char *filename, int pass);   /* 0x539f4d */
int __cdecl img_readpcx_Open(void **handle, char *filename);   /* 0x539ffb */
void __cdecl img_readpcx_Close(void **handle);   /* 0x53a156 */
int __cdecl img_readpcx_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames);   /* 0x53a1c2 */
int __cdecl img_readpcx_GetFrame(void *handle, bitmap *, uint *palette);   /* 0x53a23b */
int __cdecl img_readpcx_Load(bitmap *, uint *palette, char *filename);   /* 0x53a51c */
int __cdecl fle_flic_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x53a570 */
void __cdecl fle_flic_Unregister(void);   /* 0x53a5b1 */
int __cdecl fle_flic_Startup(void);   /* 0x53a5d7 */
void __cdecl fle_flic_Shutdown(void);   /* 0x53a654 */
char * __cdecl fle_flic_Info(int what);   /* 0x53a67d */
int __cdecl fle_flic_Recognize(char *filename, int pass);   /* 0x53a749 */
int __cdecl fle_flic_Open(void **handle, char *filename);   /* 0x53a82f */
void __cdecl fle_flic_Close(void **handle);   /* 0x53aadf */
int __cdecl fle_flic_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames);   /* 0x53ab3a */
int __cdecl fle_flic_read_frame(void *handle, bitmap *, uint *palette);   /* 0x53abaa */
void __cdecl fle_flic_read_color256(fle_flic_handle *handle, uint *palette);   /* 0x53ae77 */
void __cdecl fle_flic_read_color64(fle_flic_handle *handle, uint *palette);   /* 0x53afa4 */
void __cdecl fle_flic_read_ss2(fle_flic_handle *handle, bitmap *);   /* 0x53b0ea */
void __cdecl fle_flic_read_linedelta(fle_flic_handle *handle, bitmap *);   /* 0x53b4b4 */
void __cdecl fle_flic_read_black(fle_flic_handle *handle, bitmap *);   /* 0x53b75c */
void __cdecl fle_flic_read_byterun(fle_flic_handle *handle, bitmap *);   /* 0x53b794 */
void __cdecl fle_flic_read_copy(fle_flic_handle *handle, bitmap *);   /* 0x53b9c6 */
int __cdecl fle_flic_Load(bitmap *, uint *palette, char *filename);   /* 0x53baaf */
int __cdecl img_readilbm_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x53bb00 */
void __cdecl img_readilbm_Unregister(void);   /* 0x53bb41 */
int __cdecl img_readilbm_Startup(void);   /* 0x53bb67 */
void __cdecl img_readilbm_Shutdown(void);   /* 0x53bbe4 */
char * __cdecl img_readilbm_Info(int what);   /* 0x53bc0d */
int __cdecl img_readilbm_Recognize(char *filename, int pass);   /* 0x53bccd */
int __cdecl img_readilbm_Open(void **handle, char *filename);   /* 0x53bd92 */
void __cdecl img_readilbm_Close(void **handle);   /* 0x53c02e */
int __cdecl img_readilbm_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames);   /* 0x53c086 */
int __cdecl img_readilbm_GetFrame(void *handle, bitmap *, uint *palette);   /* 0x53c0ed */
int __cdecl img_readilbm_Load(bitmap *, uint *palette, char *filename);   /* 0x53c32a */
void __cdecl img_readilbm_ReadChunkHeader(void *file, img_readilbm_chunk *chunk);   /* 0x53c378 */
void __cdecl img_readilbm_ReadBody(void *file, img_readilbm_bmhd *header, byte *dst, int pitch, int rows);   /* 0x53c42a */
void __cdecl img_readilbm_UnpackByteRun(void *file, int max_bytes, byte *dst);   /* 0x53c57d */
void __cdecl img_readilbm_ReadPlanarBody(void *file, img_readilbm_bmhd *bmhd, byte *dst, int pitch, int rows);   /* 0x53c64f */
void __cdecl img_readilbm_UnpackPlanes(byte *planes, byte *dst, int num_planes, int width);   /* 0x53c769 */
void __cdecl img_readilbm_ReadCmap(void *file, img_readilbm_chunk *chunk, uint *palette, int max_bytes);   /* 0x53c832 */
void __cdecl img_readilbm_ReadBmhd(void *file, img_readilbm_bmhd *bmhd);   /* 0x53c8b7 */
int __cdecl img_readauto_Register(LecShare_ServiceTable *lecshare, char *);   /* 0x53c9a0 */
void __cdecl img_readauto_Unregister(void);   /* 0x53c9e1 */
int __cdecl img_readauto_Startup(void);   /* 0x53ca07 */
void __cdecl img_readauto_Shutdown(void);   /* 0x53ca84 */
char * __cdecl img_readauto_Info(int what);   /* 0x53caad */
int __cdecl img_readauto_Recognize(char *filename, int pass);   /* 0x53cbfe */
int __cdecl img_readauto_Load(bitmap *, uint *palette, char *filename);   /* 0x53cc05 */
int __cdecl img_readauto_Open(void **handle, char *filename);   /* 0x53cc53 */
void __cdecl img_readauto_Close(void **handle);   /* 0x53ce03 */
int __cdecl img_readauto_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames);   /* 0x53ce64 */
int __cdecl img_readauto_GetFrame(void *handle, bitmap *, uint *palette);   /* 0x53ce98 */
int __cdecl img_readauto_CountFrames(file_services *file, char *name);   /* 0x53cec0 */
int __cdecl img_readauto_NextName(char *dst, char *src, int index);   /* 0x53cf6f */
short __cdecl gif_compress_start(file_services *services, void *file, int code_size);   /* 0x53e470 */
void __cdecl gif_output_code(short code, void *file);   /* 0x53e577 */
short __cdecl gif_compress_pixel(void *file, int pixel);   /* 0x53e7ba */
void __cdecl gif_clear_codes(void *file);   /* 0x53e9c2 */
int __cdecl gif_decompress_start(file_services *services, int code_size);   /* 0x53ea08 */
int __cdecl gif_decompress_pixel(void *file);   /* 0x53eaff */
short __cdecl gif_read_code(void *file);   /* 0x53ecd3 */
short __cdecl gif_read_block_byte(void *file);   /* 0x53eeff */
short __cdecl gif_compress_end(void *file);   /* 0x53ef97 */
void __cdecl gif_write_block(short count, void *file);   /* 0x53eff9 */
int __cdecl memory_register(LecShare_ServiceTable *lecshare, char *);   /* 0x5501c0 */
void __cdecl memory_unregister(void);   /* 0x55022d */
void * __cdecl memory_debug_alloc(uint bytes, char *file, int line);   /* 0x55032d */
int __cdecl memory_debug_log_alloc(void *chunk, uint bytes, char *file, int line, char *what);   /* 0x55038e */
void __cdecl memory_debug_free(void *ptr, char *file, int line);   /* 0x550477 */
int __cdecl memory_debug_check_free(void *chunk, uint bytes, char *file, int line, char *action);   /* 0x5504d3 */
void * __cdecl memory_debug_realloc(void *ptr, uint bytes, char *file, int line);   /* 0x5505f7 */
void __cdecl memory_copy(void *dst, void *src, int size);   /* 0x5506d0 */
void __cdecl rect_union(bitmap_clip_rect *dst, bitmap_clip_rect *a, bitmap_clip_rect *b);   /* 0x5506f0 */
int __cdecl rect_intersect(bitmap_clip_rect *dst, bitmap_clip_rect *a, bitmap_clip_rect *b);   /* 0x5507e3 */
int __cdecl rect_contains_point(bitmap_clip_rect *rect, int x, int y);   /* 0x5508fb */
void __cdecl native_printf(char *format, ...);   /* 0x550950 */
char * __cdecl native_printf_next(int clear_all);   /* 0x5509c2 */
int __cdecl Random(int range);   /* 0x550a30 */
void __cdecl list_init(list_header *list);   /* 0x550a90 */
void __cdecl list_insert(void *node, void *ref, int after);   /* 0x550abd */
void __cdecl list_remove(void *node);   /* 0x550b29 */
void __cdecl memory_fill(void *dst, byte value, int size);   /* 0x550b60 */
void __cdecl rle_decode(byte *dst, byte *src, int size);   /* 0x550b80 */
void __cdecl rle_decode_begin(byte *src);   /* 0x550bbb */
void __cdecl rle_decode_end(void);   /* 0x550bd2 */
byte __cdecl rle_get_byte(void);   /* 0x550bd7 */
void __cdecl memory_copy_bytes(void *dst, void *src, int size);   /* 0x550cb0 */
void __cdecl memory_fill_bytes(void *dst, byte value, int size);   /* 0x550ce0 */
int __cdecl polyglot_register(LecShare_ServiceTable *lecshare, char *);   /* 0x550d40 */
void __cdecl polyglot_unregister(void);   /* 0x550d81 */
int __cdecl polyglot_startup(void);   /* 0x550da7 */
void __cdecl polyglot_shutdown(void);   /* 0x550e24 */
int __cdecl polyglot_open(polyglot_context **ctx, char *filename);   /* 0x550e4d */
char * __cdecl polyglot_find_char(char *str, int c);   /* 0x5510ee */
int __cdecl polyglot_compare_keys(void *a, void *b);   /* 0x551124 */
void __cdecl polyglot_close(polyglot_context **ctx);   /* 0x55113d */
char * __cdecl polyglot_translate(polyglot_context *ctx, char *text);   /* 0x5511fd */
int __cdecl polyglot_set(polyglot_context *ctx, int what, int value);   /* 0x551354 */
int __cdecl resource_register(LecShare_ServiceTable *lecshare, char *);   /* 0x5513a0 */
void __cdecl resource_unregister(void);   /* 0x5513e1 */
int __cdecl resource_startup(void);   /* 0x551407 */
void __cdecl resource_shutdown(void);   /* 0x551484 */
int __cdecl resource_load(void **data, int *size, char *name);   /* 0x5514ad */
void __cdecl resource_free(void **data);   /* 0x551598 */
int __cdecl imagebank_register(LecShare_ServiceTable *lecshare, char *);   /* 0x5515d0 */
void __cdecl imagebank_unregister(void);   /* 0x551611 */
int __cdecl imagebank_startup(void);   /* 0x551637 */
void __cdecl imagebank_shutdown(void);   /* 0x5516b4 */
int __cdecl imagebank_create(void **bank, int width, int height, int count, int cache_count, int format, uint flags);   /* 0x5516dd */
void __cdecl imagebank_free(void **bank);   /* 0x55187c */
int __cdecl imagebank_insert(void **bank, int index, int count, int width, int height);   /* 0x551992 */
int __cdecl imagebank_remove(void **bank, int index, int count);   /* 0x551b84 */
int __cdecl imagebank_get_width(void *bank, int index);   /* 0x551dd8 */
int __cdecl imagebank_get_height(void *bank, int index);   /* 0x551df5 */
int __cdecl imagebank_get_count(void *bank);   /* 0x551e13 */
bitmap * __cdecl imagebank_get_bitmap(void *bank, int index, uint flags);   /* 0x551e27 */
int __cdecl imagebank_store_bitmap(bitmap **slot, imagebank_entry *entry, uint flags);   /* 0x552204 */
void __cdecl imagebank_load_bitmap(bitmap **slot, imagebank_entry *entry);   /* 0x552380 */
int __cdecl registry_register(LecShare_ServiceTable *lecshare, char *);   /* 0x552420 */
int __cdecl registry_config(int option, ...);   /* 0x552461 */
void __cdecl registry_unregister(void);   /* 0x55254f */
int __cdecl registry_startup(void);   /* 0x552575 */
void __cdecl registry_shutdown(void);   /* 0x55257c */
void __cdecl registry_set_entry(char *software, char *company, char *product, char *version);   /* 0x552581 */
int __cdecl registry_write_data(char *name, void *data, int size);   /* 0x5525ca */
int __cdecl registry_read_data(char *name, void *data, int size);   /* 0x552720 */
int __cdecl registry_write_string(char *name, char *str);   /* 0x55284e */
int __cdecl registry_write_value(char *name, int value);   /* 0x552873 */
int __cdecl registry_read_value(char *name);   /* 0x552895 */
int __cdecl timer_register(LecShare_ServiceTable *lecshare, char *);   /* 0x5528d0 */
int __cdecl timer_config(int option, ...);   /* 0x55291b */
void __cdecl timer_unregister(void);   /* 0x552978 */
int __cdecl timer_startup(void);   /* 0x55299e */
void __cdecl timer_shutdown(void);   /* 0x5529f8 */
int __cdecl timer_open(int step, int unused);   /* 0x552a14 */
DWORD __stdcall timer_thread_proc(LPVOID lpThreadParameter);   /* 0x552abb */
void __cdecl timer_close(void);   /* 0x552b7b */
void __cdecl timer_suspend(void);   /* 0x552bbe */
void __cdecl timer_resume(void);   /* 0x552be7 */
int __cdecl timer_add(insane_timer_callback callback, int period, uint flags, void *user);   /* 0x552c18 */
void __cdecl timer_remove(int timer);   /* 0x552cd7 */
void __cdecl timer_set_period(int timer, int period);   /* 0x552cf8 */
void __cdecl timer_wait(int time);   /* 0x552d28 */
int __cdecl timer_get_time(void);   /* 0x552d58 */
int __cdecl timer_get_time_step(void);   /* 0x552d62 */
void __cdecl timer_adjust(int elapsed);   /* 0x552d6c */
void __cdecl timer_tick(void);   /* 0x552def */
void __cdecl timer_run_deferred(void);   /* 0x553101 */
void __cdecl timer_call_deferred(void);   /* 0x5531b1 */
int __cdecl text_register(LecShare_ServiceTable *lecshare, char *);   /* 0x5532f0 */
int __cdecl text_config(int option, ...);   /* 0x55334c */
void __cdecl text_unregister(void);   /* 0x5533c6 */
int __cdecl text_startup(void);   /* 0x5533ec */
void __cdecl text_shutdown(void);   /* 0x5534cb */
int __cdecl text_open(text_font **font, int count, char *name, ...);   /* 0x55351d */
void __cdecl text_close(text_font **font);   /* 0x553618 */
int __cdecl text_open_font(text_font **font, char *font_name, int index);   /* 0x553682 */
void __cdecl text_close_font(text_font **font);   /* 0x553803 */
int __cdecl text_get_width(text_font *font, char *str);   /* 0x55385e */
int __cdecl text_get_width_n(text_font *font, char *str, int len);   /* 0x553878 */
int __cdecl text_get_height(text_font *font, char *str);   /* 0x553eea */
int __cdecl text_get_height_n(text_font *font, char *str, int len);   /* 0x553f04 */
int __cdecl text_draw(void *font, bitmap *, bitmap_clip_rect *clip, int x, int y, int default_color, int back_color, uint flags, bitmap_clip_rect *bounds, char *str);   /* 0x554350 */
void __cdecl text_draw_char(void *font, bitmap *, bitmap_clip_rect *clip, int x, int y, int default_color, int back_color, uint flags, char c);   /* 0x554ffd */
int __cdecl text_printf(void *font, bitmap *, bitmap_clip_rect *clip, int x, int y, int default_color, int back_color, uint flags, bitmap_clip_rect *bounds, char *format, ...);   /* 0x5551ca */
int __cdecl text_draw_line(text_font *font, bitmap *, bitmap_clip_rect *clip, int x, int y, uint flags, int default_color, int back_color, int *fore_color, char *str, int len);   /* 0x555230 */
void __cdecl text_draw_builtin_line(bitmap *, bitmap_clip_rect *clip, int x, int y, int *fore_color, int back_color, char *str, int len);   /* 0x55587d */
byte __cdecl text_draw_builtin_char(byte *data, int x, int y, int fore_color, int back_color, int row_width, char c);   /* 0x555c00 */
int __cdecl text_load_dbcs_glyphs(char *font_name, int encoding, void **glyphs, int *width, int *height, resource_services *resource);   /* 0x555d50 */
void __cdecl text_free_dbcs_glyphs(void **glyphs);   /* 0x555e23 */
void __cdecl text_draw_dbcs_glyph(void *glyphs, int encoding, bitmap *, bitmap_clip_rect *clip, int x, int y, int *fore_color, int back_color, uint flags, char lead, char trail_byte);   /* 0x555e40 */
int __cdecl text_is_dbcs_lead(char c, int encoding);   /* 0x556335 */
int __cdecl text_get_dbcs_glyph_offset(int encoding, char lead, char trail_byte);   /* 0x5563f5 */
uint __cdecl text_convert_sjis_to_jis(uint code);   /* 0x556531 */
uint __cdecl text_get_jis_glyph_index(uint code);   /* 0x5565dc */
int __cdecl gui_register(LecShare_ServiceTable *lecshare, char *);   /* 0x556710 */
void __cdecl gui_unregister(void);   /* 0x556777 */
int __cdecl gui_startup(void);   /* 0x5567ae */
void __cdecl gui_shutdown(void);   /* 0x5569c6 */
int __cdecl gui_open(void *font, int width, int height, int unused);   /* 0x556a62 */
void __cdecl gui_close(void);   /* 0x556b39 */
void __cdecl gui_set_font(void *font);   /* 0x556bae */
void * __cdecl gui_get_font(void);   /* 0x556bf7 */
void __cdecl FUN_00556c01(void);   /* 0x556c01 */
int __cdecl FUN_00556c06(void);   /* 0x556c06 */
void __cdecl gui_poll(void);   /* 0x556c0d */
int __cdecl gui_process_input(int x, int y, uint buttons, int key);   /* 0x556c52 */
int __cdecl gui_dispatch_input(int x, int y, uint buttons, int key);   /* 0x556c6f */
int __cdecl gui_dispatch_mouse(winobj *win, int x, int y, uint buttons, int prev_x, int prev_y, uint prev_buttons);   /* 0x556d4f */
int __cdecl gui_dispatch_key(winobj *win, int key);   /* 0x556f5d */
void * __cdecl gui_bar_open(void *style, char *title, char *button, int key);   /* 0x557020 */
int __cdecl gui_bar_update(void *bar, int value, int total, char *format, ...);   /* 0x557263 */
void __cdecl gui_bar_close(void *bar);   /* 0x5575d6 */
int __cdecl gui_form(void *style, gui_form_desc *form);   /* 0x557610 */
int __cdecl gui_form_menu_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x55807a */
int __cdecl gui_form_button_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x5580de */
int __cdecl gui_form_string_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x558137 */
int __cdecl gui_form_choice_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x5581c5 */
int __cdecl gui_form_scroll_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x558229 */
int __cdecl gui_form_set_number(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x5583c2 */
uint __cdecl gui_get_list(void *style, char *title, int count, int row_lines, int *selection, dialog_services_get_list_text text_proc);   /* 0x5585a0 */
int __cdecl gui_get_list_scroll_proc(void *win, int msg, int code, void *user, void *value, int param_6, int param_7, int param_8);   /* 0x558bfc */
int __cdecl gui_get_list_rows_proc(void *win, int msg, int code, void *user, void *param_5, int y, int param_7, int param_8);   /* 0x558c88 */
uint __cdecl gui_get_edit(void *style, char *title, int max_lines, char **text, char *initial);   /* 0x558f20 */
int __cdecl gui_get_string(void *style, char *title, int max_len, char *out, char *text);   /* 0x559350 */
int __cdecl gui_request_string(void *style, char *title, int max_len, char *out, char *text, uint flags);   /* 0x559373 */
int __cdecl gui_request_string_proc(void *win, int msg, int code, void *user, void *key, int param_6, int param_7, int param_8);   /* 0x55984e */
int __cdecl gui_get_alnum(void *style, char *title, int max_len, char *out, char *text);   /* 0x55986d */
int __cdecl gui_get_number(void *style, char *title, int max_len, char *out, char *text);   /* 0x559893 */
int __cdecl gui_request(void *style, char *title, char *button1, char *button2, char *button3, int key1, int key2, int key3, char *format, ...);   /* 0x5598c0 */
int __cdecl gui_get_choice(void *style, char *title, int count, char **labels, int *values);   /* 0x559eb0 */
int __cdecl gui_get_choice_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x55a1d3 */
uint __cdecl gui_get_values(void *style, char *title, int count, ...);   /* 0x55a1f0 */
void __cdecl gui_get_values_apply_text(gui_get_values_row *row);   /* 0x55abc2 */
int __cdecl gui_get_values_scroll_proc(void *win, int msg, int code, void *user, void *value, int param_6, int param_7, int param_8);   /* 0x55ad0b */
int __cdecl gui_get_values_choice_proc(void *win, int msg, int code, void *user, void *value, int param_6, int param_7, int param_8);   /* 0x55ad8c */
int __cdecl gui_get_values_string_proc(void *win, int msg, int code, void *user, void *key, int param_6, int param_7, int param_8);   /* 0x55ae7e */
uint __cdecl gui_get_file(void *style, char *title, char *dir_out, char *name_out, gui_file_filter *filter, char *dir, char *name);   /* 0x55af00 */
int __cdecl gui_get_file_list_proc(void *win, int msg, int code, void *user, void *key, int param_6, int param_7, int param_8);   /* 0x55b4ee */
int __cdecl gui_get_file_menu_proc(void *win, int msg, int code, void *user, void *item, int param_6, int param_7, int param_8);   /* 0x55b5e3 */
int __cdecl gui_get_file_name_proc(void *win, int msg, int code, void *user, void *key, int param_6, int param_7, int param_8);   /* 0x55b996 */
int __cdecl gui_create_file_list(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, gui_file_filter *filter);   /* 0x55ba90 */
int __cdecl gui_file_list_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x55c2c4 */
void __cdecl gui_file_list_draw(winobj *win, gui_file_list *list, bitmap_clip_rect *clip, uint state);   /* 0x55c7b0 */
int __cdecl gui_file_list_key(void *win, gui_file_list *list, int key);   /* 0x55cdeb */
void __cdecl gui_file_list_click(winobj *win, gui_file_list *list, int x, int y, int select, int prev_buttons);   /* 0x55d108 */
void __cdecl gui_file_list_select(void *win, gui_file_list *list);   /* 0x55d2a3 */
void __cdecl gui_file_list_update_scroll(void *win, gui_file_list *list);   /* 0x55d483 */
int __cdecl gui_file_list_scroll_proc(void *bar, int msg, int code, void *win, void *param_5, int param_6, int param_7, int param_8);   /* 0x55d679 */
int __cdecl gui_file_list_drives_proc(void *win, int msg, int code, void *list_win, void *param_5, int param_6, int param_7, int param_8);   /* 0x55d6d2 */
int __cdecl gui_file_list_goto_proc(void *win, int msg, int code, void *list_win, void *param_5, int param_6, int param_7, int param_8);   /* 0x55d7e0 */
int __cdecl gui_file_list_filter_proc(void *win, int msg, int code, void *list_win, void *item, int param_6, int param_7, int param_8);   /* 0x55d8a4 */
void __cdecl gui_file_list_read_drives(void *win, gui_file_list *list);   /* 0x55d911 */
int __cdecl gui_file_list_read_dir(void *win, gui_file_list *list);   /* 0x55d936 */
int __cdecl gui_create_scroll(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, int value, int max, int page, int total, int step);   /* 0x55da60 */
int __cdecl gui_scroll_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x55dc3a */
void __cdecl gui_scroll_draw(winobj *win, gui_scroll *scroll, bitmap_clip_rect *clip, uint state);   /* 0x55ddd0 */
void __cdecl gui_scroll_click(winobj *win, gui_scroll *scroll, int x, int y, uint buttons, int prev_buttons);   /* 0x55e41f */
int __cdecl gui_create_edit(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *text, int max_lines);   /* 0x55eb00 */
int __cdecl gui_edit_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x55f150 */
void __cdecl gui_edit_draw(winobj *win, gui_edit *edit, bitmap_clip_rect *clip, uint state);   /* 0x55f56f */
void __cdecl gui_edit_click(winobj *win, gui_edit *edit, int x, int y, int select, int drag);   /* 0x55fc5f */
void __cdecl gui_edit_key(void *win, gui_edit *edit, int key);   /* 0x55fdca */
void __cdecl gui_edit_paste(gui_edit *edit);   /* 0x560aa0 */
void __cdecl gui_edit_set_cursor(gui_edit *edit, int col, int line);   /* 0x560b45 */
void __cdecl gui_edit_clip(gui_edit *edit, int copy, int remove, int whole_line);   /* 0x560c36 */
void __cdecl gui_edit_pad_line(gui_edit *edit, int col, int line);   /* 0x561085 */
int __cdecl gui_edit_insert_lines(gui_edit *edit, int line, int count);   /* 0x5610e5 */
int __cdecl gui_edit_line_length(char *line);   /* 0x5611b7 */
char * __cdecl gui_edit_char_at(char *lines, int col, int line);   /* 0x5611c8 */
void __cdecl gui_edit_update_scroll(void *win, gui_edit *edit);   /* 0x5611e1 */
int __cdecl gui_edit_scroll_proc(void *bar, int msg, int code, void *win, void *param_5, int param_6, int param_7, int param_8);   /* 0x5612dd */
int __cdecl gui_edit_menu_proc(void *menu, int msg, int code, void *win, void *param_5, int param_6, int param_7, int param_8);   /* 0x56139e */
int __cdecl gui_create_string(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *text, int max_len);   /* 0x5614d0 */
int __cdecl gui_string_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x5616b6 */
void __cdecl gui_string_draw(winobj *win, gui_string *, bitmap_clip_rect *clip, uint state);   /* 0x561912 */
int __cdecl gui_string_key(winobj *win, gui_string *, int key);   /* 0x561c0d */
void __cdecl gui_string_click(winobj *win, gui_string *, int x, int y, int from_mouse, int param_6);   /* 0x56206a */
int __cdecl gui_create_menu(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *title, int key, char **items, int count, int *keys);   /* 0x562160 */
int __cdecl gui_menu_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x562486 */
int __cdecl gui_menu_button_proc(void *win, int msg, int code, void *menu_win, void *value, int param_6, int param_7, int param_8);   /* 0x562740 */
int __cdecl gui_menu_popup(void *win, gui_menu *menu, bitmap_clip_rect *rect, int first_item, int depth, int by_mouse, int close_mode);   /* 0x5629d6 */
int __cdecl gui_create_palette(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, byte *style, int first, int count, int max_selected, byte *selected);   /* 0x563130 */
int __cdecl gui_palette_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x563388 */
void __cdecl gui_palette_draw(winobj *win, gui_palette_grid *palette, bitmap_clip_rect *clip, uint state);   /* 0x563591 */
void __cdecl gui_palette_click(winobj *win, gui_palette_grid *palette, int x, int y, uint buttons, int prev_buttons);   /* 0x563952 */
int __cdecl gui_create_choice(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *label, int key, char **choices, int count, int *keys, int value);   /* 0x563c10 */
int __cdecl gui_choice_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x563f3b */
void __cdecl gui_choice_draw(winobj *win, gui_choice *choice, bitmap_clip_rect *clip, uint state);   /* 0x56416d */
void __cdecl gui_choice_click(winobj *win, gui_choice *choice, int x, int y, int buttons, int unused);   /* 0x5644be */
int __cdecl gui_create_box(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, int hilite, int face, int);   /* 0x5645c0 */
int __cdecl gui_box_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x564739 */
int __cdecl gui_create_label(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *label, int color, int back_color, uint align);   /* 0x5648d0 */
int __cdecl gui_label_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x564a99 */
int __cdecl gui_create_button(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *label, int key);   /* 0x564ca0 */
int __cdecl gui_button_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x564e23 */
void __cdecl gui_check_draw(winobj *win, gui_button *button, bitmap_clip_rect *clip, uint state);   /* 0x565105 */
void __cdecl gui_button_draw(winobj *win, gui_button *button, bitmap_clip_rect *clip, uint state);   /* 0x565345 */
void __cdecl gui_button_press(void *win, gui_button *button, int x, int y, int from_mouse, int unused);   /* 0x565729 */
void __cdecl gui_check_toggle(void *win, gui_button *button, int x, int y, int from_mouse, int unused);   /* 0x5657d8 */
void __cdecl gui_button_set_label(winobj *win, gui_button *button, char *label, int key);   /* 0x565849 */
int __cdecl gui_create_custom(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags);   /* 0x565ad0 */
int __cdecl gui_custom_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x565c1d */
int __cdecl gui_create_window(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, bitmap *, char *title);   /* 0x565c70 */
int __cdecl gui_window_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x565f4f */
int __cdecl gui_window_close_proc(void *, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x566112 */
void __cdecl gui_window_draw(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, uint state, gui_window *window);   /* 0x5662c3 */
void __cdecl gui_window_drag(winobj *win, gui_window *window, int x, int y);   /* 0x566665 */
void __cdecl gui_window_resize(winobj *win, gui_window *window, int x, int y);   /* 0x566721 */
int __cdecl winobj_alloc(void **win, winobj *parent, int x, int y, int width, int height, winobj_proc callback, void *user, int flags, bitmap *, int extra_bytes);   /* 0x566880 */
void __cdecl winobj_free(void **win);   /* 0x566abd */
void __cdecl winobj_purge(void);   /* 0x566b25 */
int __cdecl winobj_purge_one(void *win);   /* 0x566b5a */
void __cdecl winobj_destroy(void **win);   /* 0x566bd1 */
void __cdecl winobj_resolve_rect(int *x, int *y, int *width, int *height, winobj *win, uint flags);   /* 0x566cf2 */
void __cdecl winobj_set_margins(void *win, int top, int bottom, int left, int right);   /* 0x566e9b */
void __cdecl winobj_draw(void *win, bitmap_clip_rect *rect, int flags);   /* 0x566ee7 */
void __cdecl winobj_draw_tree(winobj *win, bitmap_clip_rect *rect, int flags);   /* 0x566f70 */
void __cdecl winobj_refresh(void *win, bitmap_clip_rect *rect, int flags);   /* 0x567119 */
void __cdecl winobj_refresh_tree(void *win, void *top, bitmap_clip_rect *rects, uint *count, int flags);   /* 0x5671ee */
void * __cdecl winobj_get_active(void);   /* 0x5675f3 */
int __cdecl winobj_activate(void *win);   /* 0x5675fd */
void __cdecl winobj_move(void *win, int x, int y, uint flags);   /* 0x567827 */
void __cdecl winobj_resize(void *win, int width, int height, int unused);   /* 0x5678fb */
void __cdecl winobj_layout(winobj *win, int resize);   /* 0x56797f */
void __cdecl winobj_layout_children(winobj *win, int resize);   /* 0x567be3 */
int __cdecl gui_fit_label_height(int size, char *label);   /* 0x567f40 */
int __cdecl gui_fit_label_width(int size, char *label);   /* 0x567f78 */
int __cdecl gui_flag_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x567fec */
int __cdecl gui_close_flag_proc(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);   /* 0x568002 */
float __stdcall hal_Asin(float x);   /* 0x568020 */
float __stdcall hal_Acos(float x);   /* 0x568110 */
float __stdcall hal_Atan2(float y, float x);   /* 0x568130 */
void __fastcall hal_mtx_SetPerspective(float *out, float fov, float aspect, float near_clip, float far_clip);   /* 0x568270; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc'], ['stack:0x10']]: __fastcall here */
void __fastcall hal_mtx_Multiply(hal_matrix *a, hal_matrix *b, hal_matrix *out);   /* 0x5682e0 */
void __fastcall hal_mtx_Multiply4x4(float *a, hal_matrix *m, float *out);   /* 0x568390 */
void __fastcall hal_mtx_Invert(hal_matrix *out, hal_matrix *m);   /* 0x568400 */
void __fastcall hal_mtx_SetIdentity(hal_matrix *m);   /* 0x568550 */
void __fastcall hal_mtx_Translate(hal_matrix *this, float x, float y, float z);   /* 0x568580; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc']]: __fastcall here */
void __fastcall hal_mtx_SetTranslate(hal_matrix *this, float x, float y, float z);   /* 0x5685b0; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc']]: __fastcall here */
void __fastcall hal_mtx_Scale(hal_matrix *this, float x, float y, float z);   /* 0x5685f0; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc']]: __fastcall here */
void __fastcall hal_mtx_SetScale(hal_matrix *this, float x, float y, float z);   /* 0x568670; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc']]: __fastcall here */
void __fastcall hal_mtx_RotateX(hal_matrix *this, float angle);   /* 0x5686b0; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
void __fastcall hal_mtx_SetRotateX(hal_matrix *this, float angle);   /* 0x568740; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
void __fastcall hal_mtx_RotateY(hal_matrix *this, float angle);   /* 0x568790; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
void __fastcall hal_mtx_SetRotateY(hal_matrix *this, float angle);   /* 0x568820; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
void __fastcall hal_mtx_RotateZ(hal_matrix *this, float angle);   /* 0x568870; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
void __fastcall hal_mtx_SetRotateZ(hal_matrix *this, float angle);   /* 0x568900; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
void __fastcall hal_mtx_TransformPoint(hal_matrix *m, hal_vec3 *v, hal_vec3 *out);   /* 0x568950 */
void __fastcall hal_mtx_TransformVector(hal_matrix *m, hal_vec3 *v, hal_vec3 *out);   /* 0x5689d0 */
float __fastcall hal_vec_Length(hal_vec3 *v);   /* 0x568a50 */
float __fastcall hal_vec_Normalize(hal_vec3 *v);   /* 0x568a80 */
float __fastcall hal_vec_NormalizeCopy(hal_vec3 *out, hal_vec3 *v);   /* 0x568ac0 */
float __fastcall hal_vec_Dot(hal_vec3 *a, hal_vec3 *b);   /* 0x568b00 */
void __fastcall hal_vec_Cross(hal_vec3 *out, hal_vec3 *a, hal_vec3 *b);   /* 0x568b20 */
float __fastcall hal_vec_CrossZ(hal_vec3 *a, hal_vec3 *b);   /* 0x568ba0; custom storage [['ECX'], ['EDX']]: __fastcall here */
void __fastcall hal_quat_SetCardinalAxisAngle(hal_quat *q, byte axis, float angle);   /* 0x568bb0 */
void __fastcall hal_quat_SetAxisAngleNormalized(hal_quat *q, hal_vec3 *axis, float angle);   /* 0x568c50 */
void __fastcall hal_quat_SetAxisAngle(hal_quat *q, hal_vec3 *axis, float angle);   /* 0x568ce0 */
void __fastcall hal_quat_Multiply(hal_quat *a, hal_quat *b, hal_quat *out);   /* 0x568d10 */
void __fastcall hal_quat_RotateVector(hal_quat *q, hal_vec3 *v, hal_vec3 *out);   /* 0x568d90 */
void __fastcall hal_mtx_SetRotateQuat(hal_quat *q, hal_matrix *out);   /* 0x568e40 */
void __fastcall hal_quat_Slerp(hal_quat *from, hal_quat *to, float t, hal_quat *out);   /* 0x568f60 */
void __fastcall hal_mtx_RotateQuat(hal_matrix *m, hal_quat *q);   /* 0x5690d0 */
bool __fastcall hal_IsSphereVisible(hal_view *view, hal_matrix *m, hal_vec3 *center, float radius, float *depth);   /* 0x569100 */
void __fastcall hal_GetSplinePoint(hal_spline *spline, hal_vec3 *point, float t);   /* 0x5694b0 */
void __fastcall hal_EvalSplineSegment(hal_spline *spline, int seg, float frac, hal_vec3 *point);   /* 0x569510 */
void __fastcall hal_mtx_Transform4(float *out, float *m, float *v);   /* 0x569610 */
void __cdecl hal_InitTextures(void);   /* 0x5696a0 */
void __cdecl hal_ExitTextures(void);   /* 0x5696c0 */
void __fastcall hal_DeleteTexture(ushort tex_id);   /* 0x5696e0 */
ushort __fastcall hal_CreateTexture(ushort tex_id, hal_tex_info *tex, hal_rgb *palette, ushort width, ushort height, ushort format, uchar num_mipmaps, uchar alpha_shift, hal_rgba *colorkey, char *name);   /* 0x569700 */
void __fastcall hal_GetTextureSize(ushort tex_id, ushort *width, ushort *height);   /* 0x569780 */
bool __fastcall hal_IsTextureFormat(ushort tex_id, ushort format);   /* 0x5697b0 */
bool __fastcall hal_DeleteMaterial(ushort id);   /* 0x5697e0 */
bool __cdecl hal_DeleteAllMaterials(void);   /* 0x569850 */
bool __fastcall hal_GetMaterialTexSize(ushort mat, ushort *width, ushort *height);   /* 0x569880 */
ushort __fastcall hal_CreateMaterial(hal_material_desc *desc, hal_tex_info *tex, bool set_defaults);   /* 0x5698b0 */
ushort __fastcall hal_mat_Store(uint index, hal_material_desc *newmat, hal_tex_info *texinfo, bool set_defaults, bool reuse_texture);   /* 0x569900 */
ushort __fastcall hal_ReplaceMaterial(ushort id, hal_material_desc *desc, hal_tex_info *tex, bool set_defaults);   /* 0x569a20 */
ushort __fastcall hal_FindMaterial(char *name);   /* 0x569b00 */
bool __fastcall hal_CyclePalette(ushort pal_id, uchar first, ushort count, char step);   /* 0x569b50 */
bool __fastcall hal_GetTexAnimInfo(ushort material, hal_texanim_info *info);   /* 0x569b90 */
bool __fastcall hal_ConvertTexAnimFrame(hal_texanim_info *info, void **frame, void **pixels, void *palette);   /* 0x569be0 */
bool __fastcall hal_SetTexAnimFrame(hal_texanim_info *info, void *frame);   /* 0x569d80 */
ushort __fastcall hal_GetTexturePalette(ushort mat);   /* 0x569de0 */
void __fastcall hal_GetTexForm(ushort material, hal_texform *form);   /* 0x569e30 */
hal_dl_chunk * __cdecl hal_dl_NewChunk(void);   /* 0x569e70 */
void __fastcall hal_dl_FreeChunks(hal_dl_chunk *chunk);   /* 0x569ee0 */
hal_dl_chunk * __fastcall hal_dl_GetChunk(uchar *data);   /* 0x569f00 */
void __cdecl hal_StartRenderTimer(void);   /* 0x569f10 */
void __cdecl hal_StopRenderTimer(void);   /* 0x569f20 */
void __cdecl hal_StartBuildTimer(void);   /* 0x569f60 */
void __cdecl hal_StopBuildTimer(void);   /* 0x569f70 */
void __cdecl hal_StartElapsedTimer(void);   /* 0x569fb0 */
void __cdecl hal_StopElapsedTimer(void);   /* 0x569fc0 */
void __cdecl hal_StartFrameTimer(void);   /* 0x56a000 */
void __cdecl hal_StopFrameTimer(void);   /* 0x56a010 */
void __cdecl hal_InitTimers(void);   /* 0x56a080 */
bool __fastcall hal_GetFrameStats(hal_frame_stats *stats);   /* 0x56a0f0 */
void __cdecl hal_ResetLists(void);   /* 0x56a1c0 */
bool __cdecl hal_BeginFrame(void);   /* 0x56a210 */
void __cdecl hal_dl_UseFrameList(void);   /* 0x56a2c0 */
void __cdecl hal_InitSort(void);   /* 0x56a2f0 */
uchar * __fastcall hal_dl_SetRenderState(uchar *dl, uint flags, hal_view *view);   /* 0x56a330 */
uint __fastcall hal_dl_AddFace(uchar **dl, uint *face, hal_mesh *mesh, uint prev_flags, hal_view *view);   /* 0x56a430 */
bool __fastcall hal_IsTextureKeyed(ushort tex_id);   /* 0x56b460 */
bool __cdecl hal_CanAlphaTest(void);   /* 0x56b490 */
bool __fastcall hal_Cache(hal_mesh *mesh, hal_matrix *m, hal_view *view);   /* 0x56b4b0 */
bool __fastcall hal_dl_CompileFaces(hal_matrix *world, hal_matrix *inverse, hal_mesh *mesh, hal_view *view, bool add_to_lists);   /* 0x56b560 */
hal_sortnode * __cdecl hal_BeginSort(void);   /* 0x56be90 */
uchar * __fastcall hal_dl_SetSolidMaterial(uchar *dl, ushort material, uint mesh_flags, uint mode);   /* 0x56bef0 */
uchar * __fastcall hal_dl_SetTransMaterial(uchar *dl, ushort material, uint mesh_flags, uint mode);   /* 0x56bf40 */
void __fastcall hal_dl_UseMeshList(hal_mesh *mesh);   /* 0x56bfa0 */
void __fastcall hal_StampMesh(hal_mesh *mesh);   /* 0x56bfe0 */
void __fastcall hal_SetFixedDepth(hal_view *view, float depth);   /* 0x56bff0; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
bool __fastcall hal_DrawMesh(hal_matrix *world, hal_matrix *inverse, hal_mesh *mesh, hal_view *view);   /* 0x56c020 */
bool __fastcall hal_CompileMesh(hal_matrix *world, hal_matrix *inverse, hal_mesh *mesh, hal_view *view);   /* 0x56c280 */
bool __fastcall hal_dl_CompileBillboards(hal_matrix *world, hal_mesh *mesh, hal_view *view);   /* 0x56c2f0 */
uchar * __fastcall hal_dl_AddBillboard(uchar *dl, sfx_sprite *sprite, hal_matrix *world);   /* 0x56c7e0 */
bool __fastcall hal_dl_CompileHeightmap(hal_matrix *world, hal_mesh *mesh, hal_view *view);   /* 0x56ce40 */
bool __fastcall hal_DrawNodes(hal_node *node, hal_matrix *parent, hal_matrix *parent_inverse, hal_view *view);   /* 0x56d020 */
bool __fastcall hal_DrawView(hal_view *view);   /* 0x56d110 */
void __fastcall hal_DrawLayers(layer *layers, hal_view *view, bool front);   /* 0x56d4b0 */
void __fastcall hal_DrawLayer(layer *l, hal_view *view);   /* 0x56d580 */
uchar * __fastcall hal_dl_AddClears(uchar *dl, bool color, bool depth);   /* 0x56dda0 */
bool __fastcall hal_SetClearRects(hal_rect_list *rects);   /* 0x56df70 */
uchar * __fastcall hal_dl_AddBorderClears(uchar *dl);   /* 0x56df80 */
bool __fastcall hal_SetBorders(uchar unused, ushort left, ushort top, ushort right, ushort bottom, uchar r, uchar g, uchar b);   /* 0x56e2c0 */
bool __cdecl hal_DisableBorders(void);   /* 0x56e320 */
bool __cdecl hal_FlushLists(void);   /* 0x56e330 */
void __cdecl hal_dl_AppendViews(void);   /* 0x56e340 */
uchar * __fastcall hal_dl_AddMeshLights(uchar *dl, hal_mesh *mesh);   /* 0x56e720 */
bool __cdecl hal_EndFrame(void);   /* 0x56e780 */
void __cdecl hal_WaitIdle(void);   /* 0x56e7c0 */
bool __cdecl hal_RenderFrame(void);   /* 0x56e7e0 */
void __cdecl hal_FreeUncached(void);   /* 0x56e900 */
void __cdecl hal_WaitRenderSemaphore(void);   /* 0x56e930 */
void __cdecl hal_ReleaseRenderSemaphore(void);   /* 0x56e940 */
bool __fastcall hal_InitMesh(hal_mesh *mesh);   /* 0x56e960 */
bool __fastcall hal_Uncache(hal_mesh *mesh);   /* 0x56e970 */
bool __fastcall hal_SetDitherMode(uchar mode);   /* 0x56e9c0 */
bool __fastcall hal_SetFog(uchar r, uchar g, uchar b, float start, float density);   /* 0x56e9e0 */
bool __fastcall hal_SetFogColor(uchar r, uchar g, uchar b);   /* 0x56ea30 */
bool __fastcall hal_EnableFog(bool on);   /* 0x56ea60 */
bool __fastcall hal_SetClearColor(uchar r, uchar g, uchar b);   /* 0x56ea70 */
bool __fastcall hal_EnableClear(bool on);   /* 0x56ea90 */
bool __fastcall hal_EnableDepthClear(bool on);   /* 0x56eaa0 */
bool __fastcall hal_EnableColorClear(bool on);   /* 0x56eab0 */
bool __cdecl hal_CheckRestored(void);   /* 0x56eac0 */
bool __stdcall hal_SetGamma(float gamma);   /* 0x56ead0 */
bool __fastcall hal_Init(ushort width, ushort height, ushort depth, ushort border_top, ushort border_bottom, uint unused6, uchar unused7, uchar driver, uint flags, uint device);   /* 0x56eb10 */
void __cdecl hal_CreateRenderSemaphore(void);   /* 0x56ebd0 */
bool __fastcall hal_InitLogicLevel(ushort width, ushort height, ushort depth, ushort border_top, ushort border_bottom, uchar driver);   /* 0x56ec00 */
void __cdecl hal_InitFog(void);   /* 0x56edb0 */
bool __fastcall hal_SetResolution(ushort width, ushort height, ushort depth, ushort border_top, ushort border_bottom, uint unused6, uchar unused7, uchar driver, uint flags);   /* 0x56edd0 */
bool __cdecl hal_Exit(void);   /* 0x56ee50 */
void __cdecl hal_DeleteRenderSemaphore(void);   /* 0x56eec0 */
void __cdecl hal_FreeListsAndMaterials(void);   /* 0x56eed0 */
_Noreturn void __cdecl hal_Quit(void);   /* 0x56eef0 */
void __cdecl hal_DeactivateDisplay(void);   /* 0x56ef00 */
void __cdecl hal_ActivateDisplay(void);   /* 0x56ef20 */
void __cdecl hal_CreateLockSemaphore(void);   /* 0x56ef50 */
void __cdecl hal_DeleteLockSemaphore(void);   /* 0x56ef70 */
bool __fastcall hal_LockFrameBuffer(byte mode, hal_lock_info *info);   /* 0x56ef80 */
void __cdecl hal_WaitLockSemaphore(void);   /* 0x56efc0 */
bool __fastcall hal_UnlockFrameBuffer(byte *base);   /* 0x56efd0 */
void __cdecl hal_ReleaseLockSemaphore(void);   /* 0x56f020 */
uint __cdecl hal_GetCardType(void);   /* 0x56f040 */
bool __fastcall hal_GrabScreen(uchar **pixels, ushort *width, ushort *height, uchar *bpp);   /* 0x56f060 */
uchar * __fastcall hal_AppendDebugText(uchar *dl);   /* 0x56f2d0 */
void __fastcall hal_QueueDebugChar(short x, short y, char ch);   /* 0x56f570 */
void __fastcall hal_PrintDebugText(char *text);   /* 0x56f5c0 */
void __fastcall hal_LoadDebugFont(int thread_id);   /* 0x56f650 */
bool __cdecl hal_tmu_Init(void);   /* 0x56f780 */
void __cdecl hal_tmu_Exit(void);   /* 0x56f800 */
bool __fastcall hal_tmu_Free(hal_glide_tmublock *block, bool merge);   /* 0x56f860 */
bool __fastcall hal_tmu_AllocTexture(hal_glide_texture *tex);   /* 0x56f930 */
bool __fastcall hal_tmu_AllocOn(hal_glide_texture *tex, uchar tmu, uchar size_index, hal_glide_tmublock *block, uint *sizes);   /* 0x56fad0 */
bool __fastcall hal_tmu_Take(hal_glide_tmublock *block, hal_glide_tmublock **slot, uint size, uchar tmu, hal_glide_texture *owner, hal_glide_tmublock **free_list, hal_glide_tmublock **used_list);   /* 0x56fc70 */
bool __fastcall hal_tmu_UseTexture(hal_glide_texture *tex);   /* 0x56fd90 */
void __fastcall hal_glide_DownloadTexture(hal_glide_texture *tex);   /* 0x56ffe0 */
void __cdecl hal_tmu_BeginFrame(void);   /* 0x570090 */
void __fastcall hal_glide_SetupTexInfo(hal_glide_texture *tex, GrTexInfo *info, GrTexInfo *info2);   /* 0x5700a0 */
void __fastcall hal_glide_ConvertTexture(void *dest, ushort tex_id, void **data, void *palette, uchar alpha_shift, hal_rgba *colorkey);   /* 0x570210 */
FxU32 * __fastcall hal_glide_GetPaletteData(ushort pal_id);   /* 0x5705e0 */
void __fastcall hal_glide_DeletePalette(ushort pal_id);   /* 0x5705f0 */
bool __fastcall hal_glide_ConvertPalette(uchar *pal, ushort format, uchar *src, byte first, int count, byte has_alpha, hal_rgba *colorkey);   /* 0x570620 */
ushort __fastcall hal_glide_CreatePalette(ushort pal_id, void *colors, ushort format, hal_rgba *colorkey);   /* 0x570740 */
bool __fastcall hal_glide_CyclePalette(ushort pal_id, uchar first, ushort count, char step);   /* 0x570800 */
ushort __fastcall hal_glide_GetTexturePalette(ushort tex_id);   /* 0x5708d0 */
void __fastcall hal_glide_DeleteTexture(ushort tex_id);   /* 0x5708f0 */
ushort __fastcall hal_glide_CreateTexture(ushort tex_id, hal_tex_info *tex, hal_rgb *palette, ushort width, ushort height, ushort format, uchar num_mipmaps, uchar alpha_shift, hal_rgba *colorkey, char *name);   /* 0x570960 */
void __fastcall hal_glide_GetTextureSize(ushort tex_id, ushort *width, ushort *height);   /* 0x570c80 */
bool __fastcall hal_glide_IsTextureFormat(ushort tex_id, ushort format);   /* 0x570cc0 */
void __fastcall hal_glide_GetTexAnimInfo(ushort tex_id, hal_texanim_info *info);   /* 0x570ce0 */
void __fastcall hal_glide_SetTexAnimFrame(hal_texanim_info *info, void *frame);   /* 0x570d60 */
bool __fastcall hal_glide_IsTextureResident(hal_glide_texture *tex);   /* 0x570e60 */
void __fastcall hal_glide_GetTexForm(ushort tex_id, hal_texform *form);   /* 0x570e80 */
ushort __fastcall hal_glide_GetTextureFormat(ushort tex_id);   /* 0x570fb0 */
void __cdecl hal_glide_ResetTextures(void);   /* 0x570fd0 */
void __fastcall hal_tmu_FreeList(hal_glide_tmublock *block);   /* 0x571070 */
void __cdecl hal_glide_InitTextures(void);   /* 0x571090 */
void __cdecl hal_glide_ExitTextures(void);   /* 0x5711e0 */
bool __fastcall hal_d3d_ConvertTexture(void *dest, ushort tex_id, void **data, hal_rgb *palette, uchar alpha_shift, hal_rgba *colorkey);   /* 0x571210 */
hal_rgb * __fastcall hal_d3d_GetPaletteData(ushort pal_id);   /* 0x571f50 */
void __fastcall hal_d3d_DeletePalette(ushort pal_id);   /* 0x571f70 */
void __fastcall hal_d3d_UploadPalette(ushort pal_id, ushort count);   /* 0x571fb0 */
bool __fastcall hal_d3d_ConvertPalette(hal_rgb *dst, hal_rgb *src, uchar first, ushort count, uchar alpha, hal_rgba *colorkey);   /* 0x572020 */
ushort __fastcall hal_d3d_CreatePalette(ushort pal_id, hal_rgb *colors, ushort count);   /* 0x572080 */
ushort __fastcall hal_d3d_CreateSoftPalette(ushort pal_id, hal_rgb *colors, ushort count);   /* 0x5721e0 */
bool __fastcall hal_d3d_CyclePalette(ushort pal_id, uchar first, ushort count, char step);   /* 0x5722e0 */
ushort __fastcall hal_d3d_GetTexturePalette(ushort tex_id);   /* 0x572440 */
void __fastcall hal_d3d_DeleteTexture(ushort tex_id);   /* 0x572460 */
ushort __fastcall hal_d3d_CreateTexture(ushort tex_id, hal_tex_info *tex, hal_rgb *palette, ushort width, ushort height, ushort format, uchar num_mipmaps, uchar alpha_shift, hal_rgba *colorkey, char *name);   /* 0x5724b0 */
DDPIXELFORMAT * __fastcall hal_d3d_ChooseTextureFormat(ushort *iw, ushort *ih, DDPIXELFORMAT *pf, float *u_scale, float *v_scale, float *u_bias, float *v_bias, uint *data_size, hal_d3d_texture *tex);   /* 0x5727e0 */
LPDIRECTDRAWPALETTE __fastcall hal_d3d_GetDDPalette(ushort pal_id);   /* 0x572e20 */
void __fastcall hal_d3d_GetTextureSize(ushort tex_id, ushort *width, ushort *height);   /* 0x572e40 */
bool __fastcall hal_d3d_IsTextureFormat(ushort tex_id, ushort format);   /* 0x572e80 */
void __fastcall hal_d3d_GetTexAnimInfo(ushort tex_id, hal_texanim_info *info);   /* 0x572ea0 */
void __fastcall hal_d3d_SetTexAnimFrame(hal_texanim_info *info, void *frame);   /* 0x572f10 */
void __fastcall hal_d3d_GetMaskShift(uchar *shift, uchar *bits, uint mask);   /* 0x573010 */
void __fastcall hal_d3d_GetTexForm(ushort tex_id, hal_texform *form);   /* 0x573070 */
ushort __fastcall hal_d3d_GetTextureFormat(ushort tex_id);   /* 0x573160 */
bool __cdecl hal_d3d_CanAlphaTest(void);   /* 0x573180 */
void __cdecl hal_d3d_InitTextures(void);   /* 0x573190 */
void __cdecl hal_d3d_InitTexCoordMode(void);   /* 0x5739f0 */
HRESULT __stdcall hal_d3d_EnumTextureFormatsCallback(LPDDPIXELFORMAT ddpf, LPVOID context);   /* 0x573a40 */
void __fastcall hal_d3d_MatchTextureFormat(int *mini, int *min_error, int *min_max_error, int index, uchar r_bits, uchar g_bits, uchar b_bits, uchar a_bits);   /* 0x573bf0 */
void __cdecl hal_d3d_ExitTextures(void);   /* 0x573ce0 */
void __cdecl hal_ReadTimeStamp(ulonglong *stamp);   /* 0x573d10 */
uint __cdecl hal_ElapsedCycles(ulonglong *stamp);   /* 0x573d22 */
bool __cdecl FUN_00573d40(void);   /* 0x573d40 */
void __cdecl hal_glide_SwapBuffers(void);   /* 0x573d50 */
float __stdcall hal_glide_GetClipDepth(float z);   /* 0x573d70 */
bool __fastcall hal_glide_RenderDisplayList(uchar *dl);   /* 0x573d90 */
bool __fastcall hal_glide_ExecuteDisplayList(uchar *dl);   /* 0x573da0 */
void __cdecl hal_glide_TransformVertices(void *positions, int count, byte is_float);   /* 0x574850 */
void __cdecl hal_glide_ProjectVertex(GrVertex *vert, hal_xvertex *xvert);   /* 0x574a70 */
void __fastcall hal_glide_DrawFlatTexRect(GrColor_t *color, float x0, float y0, float x1, float y1, float s0, float t0, float s1, float t1);   /* 0x574bd0; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc'], ['stack:0x10'], ['stack:0x14'], ['stack:0x18'], ['stack:0x1c'], ['stack:0x20']]: __fastcall here */
void __fastcall hal_glide_DrawTriangle(uchar *cmd);   /* 0x574eb0 */
void __fastcall hal_glide_DrawIndexedTriangle(ushort v0, ushort v1, ushort v2, byte textured, byte colored);   /* 0x574f30 */
void __fastcall hal_glide_DrawClippedPolygon(byte textured, byte colored);   /* 0x575110 */
void __fastcall hal_glide_SetVertexColors(GrVertex **verts, uchar *vertex_colors, uint flags, ushort *positions, ushort *normals);   /* 0x5755b0 */
void __fastcall hal_glide_DrawTexTriangle(uchar *cmd);   /* 0x5758f0 */
void __fastcall hal_glide_DrawFlatTexTriangle(uchar *cmd);   /* 0x5759c0 */
void __fastcall hal_glide_SetConstantColor(uchar *vertex_colors, uint flags, ushort *positions, ushort *normals);   /* 0x575a40 */
void __fastcall hal_glide_DrawQuad(uchar *cmd);   /* 0x575ac0 */
void __fastcall hal_glide_DrawIndexedQuad(ushort v0, ushort v1, ushort v2, ushort v3, byte textured, byte colored);   /* 0x575b60 */
void __fastcall hal_glide_DrawFlatQuad(uchar *cmd);   /* 0x575de0 */
void __fastcall hal_glide_DrawTexQuad(uchar *cmd);   /* 0x575e20 */
void __fastcall hal_glide_DrawFlatTexQuad(uchar *cmd);   /* 0x575f00 */
void __fastcall hal_glide_DrawHeightMap(hal_hmtile *tile, byte textured);   /* 0x575f90 */
void __fastcall hal_glide_AddSortedTriangle(uint v0, uint v1, uint v2, byte nocull);   /* 0x5763f0 */
void __fastcall hal_glide_SetFogColor(uchar r, uchar g, uchar b);   /* 0x576630 */
void __stdcall hal_glide_SetFogRange(float start, float density);   /* 0x576660 */
void __cdecl hal_glide_UpdateFogDepth(void);   /* 0x576680 */
void __cdecl hal_glide_BeginFrame(void);   /* 0x5766c0 */
void __cdecl hal_glide_WaitIdle(void);   /* 0x5766d0 */
bool __fastcall hal_glide_SetResolution(short width, short height, ushort depth, short border_top, short border_bottom, byte flags);   /* 0x576710 */
bool __cdecl hal_glide_FindDll(void);   /* 0x576850 */
void __fastcall hal_glide_EnumDevices(boot_device_list *devices);   /* 0x576880 */
int __cdecl hal_glide_LoadDll(void);   /* 0x576bd0 */
bool __fastcall hal_InitGlide(ushort width, ushort height, ushort depth, ushort border_top, ushort border_bottom, uint flags, uchar board);   /* 0x5777a0 */
void __cdecl hal_ExitGlide(void);   /* 0x577950 */
bool __stdcall hal_glide_SetGamma(float gamma);   /* 0x5779b0 */
void __cdecl hal_glide_DeactivateDisplay(void);   /* 0x5779e0 */
void __cdecl hal_glide_ActivateDisplay(void);   /* 0x5779f0 */
bool __fastcall hal_glide_LockFrameBuffer(byte mode, hal_lock_info *info);   /* 0x577a00 */
bool __cdecl hal_glide_UnlockFrameBuffer(void);   /* 0x577ac0 */
void __fastcall hal_d3d_LogError(char *action, HRESULT error);   /* 0x577af0 */
HRESULT __fastcall hal_d3d_SetProjection(IDirect3DDevice3 *device, float near_z, float far_z);   /* 0x5789b0; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8']]: __fastcall here */
void __cdecl hal_d3d_FlipBuffers(void);   /* 0x578c10 */
bool __fastcall hal_d3d_RenderDisplayList(uchar *dl);   /* 0x578c50 */
bool __fastcall hal_d3d_ExecuteDisplayList(uchar *dl);   /* 0x578c60 */
void __cdecl hal_d3d_TransformVertices(void *positions, uint count, byte is_float);   /* 0x5796b0 */
void __cdecl hal_d3d_ProjectVertex(D3DTLVERTEX *vert, hal_xvertex *xvert);   /* 0x5798d0 */
void __fastcall hal_d3d_DrawFlatTexRect(uchar *color, float x1, float y1, float x2, float y2, float u0, float v0, float u1, float v1);   /* 0x579a30; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc'], ['stack:0x10'], ['stack:0x14'], ['stack:0x18'], ['stack:0x1c'], ['stack:0x20']]: __fastcall here */
void __fastcall hal_d3d_DrawTriangle(uchar *cmd);   /* 0x579d10 */
void __fastcall hal_d3d_DrawIndexedTriangle(ushort v0, ushort v1, ushort v2, byte textured, byte colored);   /* 0x579d80 */
void __fastcall hal_d3d_DrawClippedPolygon(byte textured, byte colored);   /* 0x579f40 */
void __fastcall hal_d3d_SetVertexColors(D3DTLVERTEX **verts, uchar *vertex_colors, uint flags, ushort *positions, ushort *normals);   /* 0x57a4a0 */
void __fastcall hal_d3d_DrawTexTriangle(uchar *cmd);   /* 0x57a730 */
void __fastcall hal_d3d_DrawFlatTexTriangle(uchar *cmd);   /* 0x57a7e0 */
void __fastcall hal_d3d_SetConstantColor(uchar *vertex_colors, uint flags, ushort *positions, ushort *normals);   /* 0x57a850 */
void __fastcall hal_d3d_DrawQuad(uchar *cmd);   /* 0x57a920 */
void __fastcall hal_d3d_DrawIndexedQuad(ushort v0, ushort v1, ushort v2, ushort v3, byte textured, byte colored);   /* 0x57a9b0 */
void __fastcall hal_d3d_DrawFlatQuad(uchar *cmd);   /* 0x57ac10 */
void __fastcall hal_d3d_DrawTexQuad(uchar *cmd);   /* 0x57ac50 */
void __fastcall hal_d3d_DrawFlatTexQuad(uchar *cmd);   /* 0x57ad10 */
void __fastcall hal_d3d_DrawHeightMap(hal_hmtile *tile, byte textured);   /* 0x57ad80 */
void __fastcall hal_d3d_AddSortedTriangle(uint v0, uint v1, uint v2, byte nocull);   /* 0x57b1e0 */
void __fastcall hal_d3d_SetViewport(uchar *cmd);   /* 0x57b420 */
void __fastcall hal_d3d_ClearRect(ushort x1, ushort y1, ushort x2, ushort y2);   /* 0x57b550 */
void __fastcall hal_d3d_ClearBuffers(uchar *cmd);   /* 0x57b640 */
void __fastcall hal_d3d_SetDepthMode(byte z_test, byte z_write);   /* 0x57b6d0 */
void __cdecl hal_d3d_DisableBlend(void);   /* 0x57b720 */
void __cdecl hal_d3d_EnableBlend(void);   /* 0x57b730 */
void __fastcall hal_d3d_SetFogColor(uchar r, uchar g, uchar b);   /* 0x57b770 */
void __stdcall hal_d3d_SetFogRange(float start, float density);   /* 0x57b7b0 */
void __cdecl hal_d3d_ApplyFog(void);   /* 0x57b7d0 */
float __stdcall hal_d3d_GetDepthFraction(float z);   /* 0x57b860 */
uint __cdecl hal_d3d_GetCardType(void);   /* 0x57b880 */
HRESULT __fastcall hal_d3d_EnumDevices(boot_device_list *devices);   /* 0x57b8c0 */
WINBOOL __stdcall hal_d3d_EnumDevicesCallback(GUID *guid, LPSTR driver_desc, LPSTR driver_name, LPVOID context, HMONITOR monitor);   /* 0x57b8e0 */
HRESULT __stdcall hal_d3d_EnumDisplayModesCallback(LPDDSURFACEDESC2 desc, LPVOID context);   /* 0x57bb50 */
void __cdecl hal_d3d_AllowLargeScreens(void);   /* not in the original */
bool __fastcall hal_d3d_SetResolution(short width, short height, ushort depth, short border_top, short border_bottom, uint flags);   /* 0x57bbf0 */
HRESULT __stdcall hal_d3d_EnumZBufferFormatsCallback(LPDDPIXELFORMAT ddpf, LPVOID context);   /* 0x57c120 */
void __cdecl hal_d3d_ReleaseObjects(void);   /* 0x57c170 */
bool __cdecl hal_d3d_RestoreScreen(void);   /* not in the original */
bool __fastcall hal_InitD3D(ushort width, ushort height, ushort depth, ushort border_top, ushort border_bottom, uint flags, uint device);   /* 0x57c1a0 */
void __cdecl hal_ExitD3D(void);   /* 0x57c240 */
void __cdecl hal_d3d_RestoreDisplayMode(void);   /* 0x57c270 */
void __cdecl hal_d3d_SetDisplayMode(void);   /* 0x57c2a0 */
bool __stdcall hal_d3d_SetGamma(float gamma);   /* 0x57c2e0 */
bool __fastcall hal_d3d_LockFrameBuffer(byte mode, hal_lock_info *info);   /* 0x57c3b0 */
bool __cdecl hal_d3d_UnlockFrameBuffer(void);   /* 0x57c4b0 */
uchar * __fastcall hal_dl_SetTexture(uchar *dl, ushort material, uint mode);   /* 0x57c4e0 */
uchar * __fastcall hal_dl_SetSolidMode(uchar *dl, uint mesh_flags, ushort material, uint mode);   /* 0x57c590 */
uchar * __fastcall hal_dl_SetTransMode(uchar *dl, uint mesh_flags, ushort material, uint mode);   /* 0x57c650 */
bool __fastcall hal_AddHook(hal_hook hook);   /* 0x57c700 */
void __fastcall hal_RemoveHook(hal_hook hook);   /* 0x57c730 */
void __cdecl hal_ClearHooks(void);   /* 0x57c760 */
void __cdecl hal_InitHook(void);   /* 0x57c780 */
void __stdcall hal_HookTimerProc(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2);   /* 0x57c810 */
void __cdecl hal_ExitHook(void);   /* 0x57c890 */
void __fastcall hal_SetInvertAlpha(byte invert);   /* 0x57c8d0 */
uchar * __fastcall hal_ExpandAlphaMap(uchar *src, ushort width, ushort height, uint shift, uint flags);   /* 0x57c8e0 */
void * __fastcall hal_Expand4BitTo8Bit(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgba *colorkey, uint flags);   /* 0x57cae0 */
void * __fastcall hal_Expand4BitToValueAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, uint flags, hal_alpha_src *alpha_src);   /* 0x57ce90 */
void * __fastcall hal_Expand4BitToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags, hal_alpha_src *alpha_src);   /* 0x57cf50 */
void * __fastcall hal_Expand4BitToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags, hal_alpha_src *alpha_src);   /* 0x57d150 */
void * __fastcall hal_Expand4BitTo4Bit(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgba *colorkey, uint flags);   /* 0x57d390 */
void * __fastcall hal_Convert8BitTo4Bit(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgba *colorkey, uint flags);   /* 0x57d5c0 */
void * __fastcall hal_ExpandIndex4To8Bit(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgb *palette, hal_rgba *colorkey);   /* 0x57d780 */
void * __fastcall hal_ExpandIndex4ToIndex4(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgb *palette, byte swap_nibbles);   /* 0x57d8f0 */
void * __fastcall hal_ExpandIndex4ToIndexAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgba *palette, uint flags);   /* 0x57d9c0 */
void * __fastcall hal_ConvertIndex8ToIndexAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgba *palette, uint flags);   /* 0x57db50 */
void * __fastcall hal_ConvertIndex8To8Bit(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgb *palette, hal_rgba *colorkey);   /* 0x57dc70 */
void * __fastcall hal_Convert4BitAlphaToValueAlpha4(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, uint flags);   /* 0x57dea0 */
void * __fastcall hal_Convert8BitAlphaToValueAlpha4(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, uint flags);   /* 0x57e0b0 */
void * __fastcall hal_Convert4BitAlphaToValueAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, uint flags);   /* 0x57e140 */
void * __fastcall hal_Convert8BitTo8Bit(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, hal_rgba *colorkey, uint flags);   /* 0x57e200 */
void * __fastcall hal_Convert8BitToValueAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, uint flags, hal_alpha_src *alpha_src);   /* 0x57e3a0 */
void * __fastcall hal_Convert8BitToValueAlpha4(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, uint flags, hal_alpha_src *alpha_src);   /* 0x57e430 */
void * __fastcall hal_Convert8BitToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags, hal_alpha_src *alpha_src);   /* 0x57e4d0 */
void * __fastcall hal_Convert8BitToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags, hal_alpha_src *alpha_src);   /* 0x57e6f0 */
void * __fastcall hal_Convert8BitAlphaToValueAlpha(void *dest, ushort dest_width, ushort dest_height, ushort *src, ushort src_width, ushort src_height, uint flags);   /* 0x57e920 */
void * __fastcall hal_Convert1555ToPacked16(void *dest, ushort dest_width, ushort dest_height, ushort *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey, uint flags, hal_alpha_src *alpha_src);   /* 0x57e9e0 */
void * __fastcall hal_Convert1555ToPacked32(void *dest, ushort dest_width, ushort dest_height, ushort *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey, uint flags, hal_alpha_src *alpha_src);   /* 0x57eca0 */
void * __fastcall hal_Convert24BitToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey);   /* 0x57efa0 */
void * __fastcall hal_Convert24BitToResidual323(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height);   /* 0x57f1b0 */
void * __fastcall hal_Convert24BitToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey);   /* 0x57f260 */
void * __fastcall hal_Convert32BitToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags);   /* 0x57f430 */
void * __fastcall hal_Convert32BitToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags);   /* 0x57f5a0 */
void * __fastcall hal_Expand4BitToPacked16Key(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey, uint flags);   /* 0x57f740 */
void * __fastcall hal_Convert8BitToPacked16Key(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey, uint flags);   /* 0x57f960 */
void * __fastcall hal_Expand4BitToPacked32Key(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey, uint flags);   /* 0x57fb70 */
void * __fastcall hal_Convert8BitToPacked32Key(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey, uint flags);   /* 0x57fdb0 */
void * __fastcall hal_Convert4BitAlphaToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey);   /* 0x57ffd0 */
void * __fastcall hal_Convert8BitAlphaToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey);   /* 0x580220 */
void * __fastcall hal_Convert4BitAlphaToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey);   /* 0x580430 */
void * __fastcall hal_Convert8BitAlphaToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey);   /* 0x580680 */
void * __fastcall hal_ExpandIndex4ToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, void *palette, hal_rgba *colorkey, byte palette_alpha);   /* 0x5808a0 */
void * __fastcall hal_ExpandIndex4ToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, void *palette, hal_rgba *colorkey, byte palette_alpha);   /* 0x580b20 */
void * __fastcall hal_ConvertIndex8ToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, void *palette, hal_rgba *colorkey, byte palette_alpha);   /* 0x580de0 */
void * __fastcall hal_ConvertIndex8ToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift, byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, void *palette, hal_rgba *colorkey, byte palette_alpha);   /* 0x581030 */
bool __fastcall hal_InitDirectDraw(uchar driver, bool unused, uchar driver_index);   /* 0x5812c0 */
WINBOOL __stdcall hal_d3d_EnumDriverGuidCallback(GUID *guid, LPSTR driver_desc, LPSTR driver_name, LPVOID context, HMONITOR monitor);   /* 0x5813d0 */
void __cdecl hal_ExitDirectDraw(void);   /* 0x5814e0 */
void __fastcall hal_LightVertices(float *colors, ushort *positions, uchar *vertex_colors, ushort *normals, uint flags);   /* 0x581510 */
void __fastcall hal_SetLightArrays(void *positions, uint vtx_num, byte pos_float, void *normals, uint norm_num, byte norm_float);   /* 0x581e50 */
void __fastcall hal_SetLightMatrix(hal_matrix *matrix);   /* 0x581e90 */
void __fastcall hal_SetLightParams(hal_material_desc *params);   /* 0x581ec0 */
void __cdecl hal_ResetLights(void);   /* 0x581ed0 */
void __cdecl hal_FreeLocalLights(void);   /* 0x581f10 */
void __fastcall hal_AddLight(hal_light *light, byte view_light);   /* 0x581f60 */
void __cdecl hal_TransformLights(void);   /* 0x581fb0 */
void __fastcall hal_TransformLight(hal_light *light, hal_matrix *m);   /* 0x581ff0 */
void __fastcall hal_hm_BuildGrid(sbyte *heights, hal_rgba *colors, byte *shifts, float *fracs, byte color_shift, ushort size);   /* 0x582110 */
uint __cdecl hal_hm_BuildPoints(short step, float x, float y, float z);   /* 0x5837d0 */
bool __cdecl hal_hm_Init(void);   /* 0x583880 */
void __cdecl hal_hm_Exit(void);   /* 0x5838f0 */
bool __cdecl hal_anim_Init(void);   /* 0x583920 */
int __fastcall hal_anim_NewSlot(hal_matrix **nodes, hal_animset *animset, uint num_nodes);   /* 0x583960 */
int __fastcall hal_anim_Attach(hal_node *root, hal_animset *animset);   /* 0x583a70 */
void __fastcall hal_anim_CollectNodes(hal_node *node);   /* 0x583ac0 */
void __fastcall hal_anim_RelocateSet(hal_animset *set);   /* 0x583b00 */
void __fastcall hal_anim_Free(int slot);   /* 0x583c00 */
uint __fastcall hal_anim_Start(uint slot, uint anim);   /* 0x583c80 */
bool __fastcall hal_anim_IsValidSlot(uint slot);   /* 0x583cc0 */
void __fastcall hal_anim_Stop(uint handle);   /* 0x583ce0 */
void __fastcall hal_anim_UpdateKeys(uint slot, uint anim, float phase);   /* 0x583d10 */
void __fastcall hal_anim_SetTime(uint slot, float time);   /* 0x583e90; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
void __fastcall hal_anim_SetDuration(uint slot, float duration);   /* 0x583f20; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
void __fastcall hal_anim_UpdateMatrices(uint slot);   /* 0x583f70 */
void __fastcall gsys_memcpy(void *dst, void *src, uint size);   /* 0x584550 */
byte __cdecl gsys_GetTVType(void);   /* 0x584570 */
bool __fastcall gsys_GetCPUInfo(gsys_cpuinfo *info);   /* 0x584580 */
bool __stdcall gsys_SetupMemoryManager(uint pool_size);   /* 0x5845b0 */
bool __cdecl gsys_ExitMemoryManager(void);   /* 0x5845f0 */
void __cdecl _gsys_FreeMemList(gsys_mem_table **list);   /* 0x584640 */
bool __cdecl gsys_FreeTemporaryMemory(void);   /* 0x5846c0 */
void * __stdcall gsys_malloc(uint size, ushort flags);   /* 0x5846f0 */
void * __cdecl _gsys_AllocMem(gsys_mem_table **list, uint size, ushort flags, void *caller);   /* 0x584790 */
gsys_mem_table * __cdecl _gsys_NewMemTable(void);   /* 0x584910 */
void __stdcall gsys_free(void *ptr);   /* 0x584960 */
void __cdecl _gsys_ReleaseMem(gsys_mem_header *block);   /* 0x5849e0 */
uint __cdecl gsys_GetFreeMemory(void);   /* 0x584b00 */
bool __cdecl gsys_IsMemoryManagerSetup(void);   /* 0x584b10 */
int __cdecl _gsys_AllocFFSlot(void);   /* 0x584b20 */
void __fastcall _gsys_FreeFFSlot(int handle);   /* 0x584b70 */
bool __fastcall gsys_CreateSineEffect(LPDIRECTINPUTDEVICE2A device, LPDIRECTINPUTEFFECT *effect);   /* 0x584ba0 */
int __fastcall gsys_StartFFEffect(uchar joystick, craft_ff_effect *params);   /* 0x584c50 */
bool __fastcall gsys_StopFFEffect(int handle);   /* 0x584d50 */
bool __fastcall gsys_IsFFEffectActive(int handle);   /* 0x584df0 */
void __cdecl gsys_StopAllFFEffects(void);   /* 0x584e20 */
void __cdecl _gsys_InitFFTable(void);   /* 0x584eb0 */
void __cdecl gsys_UpdateFFEffects(void);   /* 0x584ed0 */
BOOL __stdcall gsys_EnumFFEffectsCallback(LPCDIEFFECTINFOA pdei, LPVOID pvRef);   /* 0x584f30 */
void __fastcall gsys_InitJoystickFF(LPDIRECTINPUTDEVICE2A device, gsys_joyff *ff);   /* 0x585230 */
void __fastcall gsys_ExitJoystickFF(LPDIRECTINPUTDEVICE2A device, gsys_joyff *ff);   /* 0x5852a0 */
void __cdecl gsys_InitForceFeedback(void);   /* 0x5852c0 */
void __cdecl gsys_ExitForceFeedback(void);   /* 0x5852f0 */
BOOL __stdcall gsys_EnumJoysticksCallback(LPCDIDEVICEINSTANCEA lpddi, LPVOID pvRef);   /* 0x585320 */
void __cdecl gsys_InitJoysticks(void);   /* 0x585700 */
void __cdecl gsys_ExitJoysticks(void);   /* 0x585730 */
bool __cdecl gsys_ReadJoysticks(void);   /* 0x585770 */
bool __fastcall gsys_AcquireJoystick(int index);   /* 0x585970 */
void __fastcall gsys_GetJoystickInfo(gsys_joyinfo *info);   /* 0x585990 */
void __cdecl gsys_InitMouse(void);   /* 0x585ac0 */
void __cdecl gsys_ExitMouse(void);   /* 0x585b70 */
bool __cdecl gsys_ReadMouse(void);   /* 0x585b80 */
bool __cdecl gsys_AcquireMouse(void);   /* 0x585c40 */
void __fastcall gsys_GetMouseInfo(gsys_mouseinfo *info);   /* 0x585c60 */
void __cdecl gsys_InitKeyboard(void);   /* 0x585cf0 */
void __cdecl gsys_ExitKeyboard(void);   /* 0x585da0 */
bool __cdecl gsys_ReadKeyboard(void);   /* 0x585db0 */
bool __cdecl gsys_AcquireKeyboard(void);   /* 0x585ef0 */
void __fastcall gsys_QueueKeyEvent(WPARAM vkey, ushort scancode, bool down);   /* 0x585f10 */
void __fastcall gsys_GetKeyboardInfo(gsys_keyinfo *info);   /* 0x585f80 */
bool __cdecl gsys_InitInputManager(void);   /* 0x586050 */
void __cdecl gsys_ExitInputManager(void);   /* 0x5860c0 */
bool __fastcall gsys_SetInputBuffer(uchar device, void *buffer);   /* 0x5860f0 */
bool __cdecl gsys_ReadInput(void);   /* 0x586180 */
bool __fastcall gsys_GetInputInfo(gsys_inputinfo *info);   /* 0x5861b0 */
bool __fastcall gsys_DisableForceFeedback(bool disable);   /* 0x5861e0 */
void __cdecl _gsys_StopAllFFEffects(void);   /* 0x586200 */
bool __stdcall gsys_SetupResourceManager(uint cache_size, uint unused);   /* 0x586230 */
DWORD __stdcall gsys_DataThread(LPVOID param);   /* 0x586320 */
bool __cdecl _gsys_LoadResource(int *handle);   /* 0x5864c0 */
bool __cdecl _gsys_UnloadResource(void);   /* 0x5866d0 */
bool __cdecl _gsys_GetData(bool *error);   /* 0x586750 */
bool __cdecl EvalMsg(gsys_resmsg *msg);   /* 0x5868e0 */
int __cdecl _gsys_AllocJob(void);   /* 0x5869b0 */
bool __stdcall gsys_SetupPCResourceManager(uint cache_size, uint unused, char *dir_name, char *data_name);   /* 0x586a00 */
bool __cdecl gsys_ExitResourceManager(void);   /* 0x586b50 */
int __stdcall gsys_RegisterResource(char *name);   /* 0x586b90 */
bool __stdcall gsys_UnregisterResource(int file);   /* 0x586d40 */
int __stdcall gsys_LoadResource(int thread_id, gsys_reply *reply, int file, char *name, ushort flags);   /* 0x586e60 */
int __cdecl _gsys_AllocJobMsg(void);   /* 0x586fa0 */
gsys_resdirent * __cdecl _gsys_FindResource(int *file, char *name, bool quiet);   /* 0x586ff0 */
gsys_resdirent * __cdecl __gsys_FindResource(int file, char *name, bool quiet);   /* 0x587060 */
bool __stdcall gsys_UnloadResource(int thread_id, int handle);   /* 0x5872d0 */
int __stdcall gsys_ProbeResource(int file, char *name);   /* 0x587390 */
uint __stdcall gsys_GetResourceLength(int file, char *name);   /* 0x5873f0 */
uint __stdcall gsys_GetResourceDataLength(int file, char *name);   /* 0x587480 */
bool __stdcall gsys_GetData(int thread_id, gsys_reply *reply, int handle, uint offset, uint length, void *buf);   /* 0x587500 */
void __fastcall boot_FatalError(char *message);   /* 0x587640 */
void __cdecl FUN_00587660(void);   /* 0x587660 */
LRESULT __stdcall boot_MainWindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);   /* 0x587670 */
bool __fastcall boot_CreateMainWindow(char *title);   /* 0x587880 */
void __cdecl boot_HandleScaling(void);   /* not in the original */
void __cdecl boot_ShowMainWindow(void);   /* 0x587950 */
void __fastcall log_OpenFile(char *path);   /* 0x587970 */
void __fastcall log_WriteFile(char *text);   /* 0x5879d0 */
void __fastcall log_Print(char *text);   /* 0x587a10 */
void __cdecl log_printf(char *format, ...);   /* 0x587a50 */
void __cdecl boot_InitFpu(void);   /* 0x587a90 */
void __stdcall boot_CpuClockTimerProc(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2);   /* 0x587ac0 */
int __cdecl boot_MeasureCpuClock(void);   /* 0x587b10 */
bool __cdecl boot_GetSystemInfo(void);   /* 0x587c20 */
void __cdecl boot_EnumDisplayDevices(void);   /* 0x587d60 */
DWORD __stdcall boot_HALThreadProc(LPVOID param);   /* 0x587d80 */
void __cdecl boot_StartHAL(void);   /* 0x587db0 */
void __stdcall boot_HALTimerProc(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2);   /* 0x587ec0 */
void __cdecl boot_StopHAL(void);   /* 0x587f40 */
bool __cdecl boot_IsHALQuitRequested(void);   /* 0x587ff0 */
_Noreturn void __cdecl boot_EndHALThread(void);   /* 0x588010 */
_Noreturn void __cdecl boot_Quit(void);   /* 0x588040 */
bool __fastcall boot_ResetHALAndSound(boot_display_config *display, boot_hal_config *hal, boot_sound_config *sound);   /* 0x588070 */
char * __cdecl boot_GetAppName(void);   /* 0x588170 */
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);   /* 0x588200 */
bool __cdecl boot_UseDirectDraw(void);   /* 0x588710 */
bool __cdecl gsys_SetupThreadManager(void);   /* 0x588760 */
bool __cdecl gsys_ExitThreadManager(void);   /* 0x5887a0 */
int __stdcall gsys_CreateThread(ushort queue_size, uint stack_size, uchar priority, LPTHREAD_START_ROUTINE proc);   /* 0x5887d0 */
int __cdecl gsys_ConvertThreadPriority(uchar priority);   /* 0x5889a0 */
bool __stdcall gsys_StartThread(int thread_id);   /* 0x5889e0 */
bool __stdcall gsys_DeleteThread(int thread_id);   /* 0x588a70 */
bool __stdcall gsys_YieldThread(int thread_id);   /* 0x588b80 */
bool __stdcall gsys_SendMsg(int from_id, int to_id, gsys_msg *msg, uint flags);   /* 0x588b90 */
int __cdecl _gsys_PutMsg(gsys_msgqueue *queue, gsys_msg *msg, uint flags, bool at_head);   /* 0x588ce0 */
gsys_msg * __stdcall gsys_GetMsg(int thread_id);   /* 0x588d30 */
gsys_msg * __stdcall gsys_WaitMsg(int thread_id);   /* 0x588df0 */
bool __stdcall gsys_PutbackMsg(int thread_id, gsys_msg *msg);   /* 0x588e50 */
int __stdcall gsys_GetMsgResult(gsys_reply *reply);   /* 0x588f40 */
bool __cdecl gsys_IsThreadManagerSetup(void);   /* 0x588f50 */
int __cdecl gsys_ErrorPrintf(char *format, ...);   /* 0x588f60 */
void __stdcall gsys_EnableErrorLog(int enable);   /* 0x588fb0 */
bool __cdecl gsys_SetupCache(void *mem, uint size);   /* 0x588fc0 */
void __cdecl _gsys_SetupCache(gsys_cache_block *first, uint size);   /* 0x588ff0 */
void * __cdecl gsys_AllocCacheBlock(uint size, void **owner);   /* 0x589070 */
void * __cdecl _gsys_AllocCacheBlock(uint size, void **owner);   /* 0x589090 */
void __cdecl gsys_FreeCacheBlock(void *ptr);   /* 0x589110 */
void __cdecl _gsys_FreeCacheBlock(void *ptr);   /* 0x589130 */
bool __stdcall gsys_SetupFileSystem(char *base_dir);   /* 0x5891a0 */
bool __cdecl gsys_ExitFileSystem(void);   /* 0x589220 */
gsys_file * __stdcall gsys_fopen(char *name, char *mode);   /* 0x589280 */
gsys_file * __cdecl _gsys_FindFile(char *name);   /* 0x5895b0 */
gsys_file * __cdecl _gsys_AllocFile(char *name);   /* 0x589610 */
void __cdecl _gsys_ClearFile(gsys_file *file);   /* 0x589670 */
bool __stdcall gsys_fclose(gsys_file *file);   /* 0x589680 */
bool __stdcall gsys_fseek(gsys_file *file, long offset, int origin);   /* 0x589740 */
uint __stdcall gsys_fread(void *buf, uint size, uint count, gsys_file *file);   /* 0x589840 */
uint __stdcall gsys_filelength(gsys_file *file);   /* 0x589980 */
bool __cdecl gsys_IsFileSystemSetup(void);   /* 0x589a30 */
void __fastcall shell_InitWindow(HDC hdc);   /* 0x589a40 */
ushort __fastcall shell_GetVisibleColumns(ushort id);   /* 0x589ad0 */
ushort __fastcall shell_GetVisibleRows(ushort id);   /* 0x589b30 */
void __fastcall shell_Redraw(ushort id);   /* 0x589b90 */
void __fastcall shell_DrawText(HDC hdc, ushort id);   /* 0x589bc0 */
void __fastcall shell_NewLine(ushort id);   /* 0x589c60 */
void __fastcall shell_PutText(ushort id, char *text);   /* 0x589d50 */
bool __fastcall shell_ScrollToCursor(ushort id);   /* 0x589dd0 */
void __fastcall shell_Print(ushort id, char *text);   /* 0x589e50 */
LRESULT __stdcall shell_WindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);   /* 0x589e90 */
ushort __fastcall shell_CreateWindow(char *title, short x, short y, short width, short height, ushort columns, ushort rows, bool autoscroll);   /* 0x58a3e0 */
bool __cdecl shell_RegisterClass(void);   /* 0x58a540 */
void __cdecl shell_DestroyWindows(void);   /* 0x58a5f0 */
bool __fastcall sndUpdateEmitter(SND_EMITTER *em, float *pos, float *dir, uchar maxvol);   /* 0x58a620 */
bool __fastcall sndCheckEmitter(SND_EMITTER *em);   /* 0x58a6b8 */
uint __fastcall sndAddEmitter(SND_EMITTER *em, float *pos, float *dir, float max_dis, float, uint flags, ushort fxid, uchar maxvol, uchar minvol);   /* 0x58a6e3 */
uint __fastcall AddEmitter(SND_EMITTER *em, float *pos, float *dir, float max_dis, float, uint flags, ushort fxid, uint groupid, uchar maxvol, uchar minvol);   /* 0x58a73b */
void __fastcall CalcEmitter(SND_EMITTER *em, float *vol, float *doppler, float *xPan, float *yPan, float *zPan);   /* 0x58a8f8 */
void __fastcall SetFXParameters(SND_EMITTER *em, float vol, float xPan, float yPan, float zPan, float doppler);   /* 0x58ac42; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc'], ['stack:0x10'], ['stack:0x14']]: __fastcall here */
byte __fastcall clip127(byte v);   /* 0x58ad18 */
ushort __fastcall clip3FFF(uint v);   /* 0x58ad37 */
uint __fastcall sndAddEmitterEx(SND_EMITTER *em, float *pos, float *dir, float max_dis, float, uint flags, ushort fxid, ushort groupid, uchar maxvol, uchar minvol);   /* 0x58ad55 */
bool __fastcall sndRemoveEmitter(SND_EMITTER *em);   /* 0x58ada8 */
void __fastcall EmitterShutdown(SND_EMITTER *em);   /* 0x58add6 */
uint __fastcall sndEmitterVoiceID(SND_EMITTER *em);   /* 0x58ae40 */
void __cdecl s3dKillAllEmitter(void);   /* 0x58ae85 */
bool __fastcall sndUpdateListener(SND_LISTENER *li, float *pos, float *dir, float *heading, float *up, uchar vol);   /* 0x58aeb7 */
void __fastcall MakeListenerMatrix(SND_LISTENER *li);   /* 0x58af82 */
bool __fastcall sndAddListener(SND_LISTENER *li, float *pos, float *dir, float *heading, float *up, float front_sur, float back_sur, float soundspeed, uint flags, uchar vol);   /* 0x58b021 */
bool __fastcall sndRemoveListener(SND_LISTENER *li);   /* 0x58b143 */
void __cdecl s3dHandle(void);   /* 0x58b1a1 */
void __cdecl ClearStartList(void);   /* 0x58b466 */
void __fastcall AddRunningEmitter(SND_EMITTER *em, float vol);   /* 0x58b480; custom storage [['ECX'], ['stack:0x4']]: __fastcall here */
bool __fastcall AddStartingEmitter(SND_EMITTER *em, float vol, float xPan, float yPan, float zPan, float pitch);   /* 0x58b5d7; custom storage [['ECX'], ['stack:0x4'], ['stack:0x8'], ['stack:0xc'], ['stack:0x10'], ['stack:0x14']]: __fastcall here */
void __cdecl StartContinousEmitters(void);   /* 0x58b7b6 */
void __cdecl s3dInit(void);   /* 0x58b971 */
void __cdecl s3dExit(void);   /* 0x58b98a */
void * __fastcall salMalloc(uint size);   /* 0x58b990 */
void __fastcall salFree(void *ptr);   /* 0x58b9a7 */
ushort __cdecl sndRand(void);   /* 0x58b9be */
short __fastcall sndSin(ushort angle);   /* 0x58b9db */
void __fastcall synthSetBpm(uint bpm, byte set);   /* 0x58ba8f */
uint __fastcall synthGetTicksPerSecond(SYNTH_VOICE *svoice);   /* 0x58bad4 */
void __fastcall inpSetMidiCtrl(byte ctrl, byte channel, byte set, byte value);   /* 0x58bb0f */
void __fastcall inpSetMidiLastNote(byte midi, byte midiSet, byte key);   /* 0x58bb97 */
byte __fastcall inpGetMidiLastNote(byte midi, byte midiSet);   /* 0x58bbeb */
void __fastcall inpSetMidiPortState(byte midi, byte midiSet, byte state);   /* 0x58bc36 */
byte __fastcall inpGetMidiPortState(byte midi, byte midiSet);   /* 0x58bc8a */
void __fastcall inpResetMidiCtrl(byte midi, byte midiSet);   /* 0x58bcd5 */
ushort __fastcall inpGetMidiCtrl(byte ctrl, byte channel, byte set);   /* 0x58be30 */
void __fastcall inpInit(SYNTH_VOICE *svoice);   /* 0x58c191 */
ushort __fastcall inpGetVolume(SYNTH_VOICE *svoice);   /* 0x58c316 */
ushort __fastcall GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *inp);   /* 0x58c332 */
ushort __fastcall inpGetPanning(SYNTH_VOICE *svoice);   /* 0x58c625 */
ushort __fastcall inpGetSurPanning(SYNTH_VOICE *svoice);   /* 0x58c641 */
ushort __fastcall inpGetPitchBend(SYNTH_VOICE *svoice);   /* 0x58c65d */
ushort __fastcall inpGetDoppler(SYNTH_VOICE *svoice);   /* 0x58c679 */
ushort __fastcall inpGetModulation(SYNTH_VOICE *svoice);   /* 0x58c695 */
ushort __fastcall inpGetPedal(SYNTH_VOICE *svoice);   /* 0x58c6b1 */
ushort __fastcall inpGetPortamento(SYNTH_VOICE *svoice);   /* 0x58c6cd */
ushort __fastcall inpGetReverb(SYNTH_VOICE *svoice);   /* 0x58c6e9 */
bool __fastcall dataInsertKeymap(ushort cid, KEYMAP *keymapdata);   /* 0x58c705 */
bool __fastcall dataRemoveKeymap(ushort sid);   /* 0x58c83a */
bool __fastcall dataInsertLayer(ushort cid, LAYER *layerdata, ushort size);   /* 0x58c8f2 */
bool __fastcall dataRemoveLayer(ushort sid);   /* 0x58ca38 */
bool __fastcall dataInsertCurve(ushort cid, void *curvedata);   /* 0x58caf0 */
bool __fastcall dataRemoveCurve(ushort sid);   /* 0x58cc25 */
bool __fastcall dataInsertSample(ushort sid, SAMPLE_HEADER *sdir, void *smp_data);   /* 0x58ccdd */
bool __fastcall dataRemoveSample(ushort sid);   /* 0x58ce33 */
bool __fastcall dataInsertFX(ushort fid, ushort sfxid, byte pan, byte vol, byte prio, byte maxVoices, byte attr);   /* 0x58cef5 */
bool __fastcall dataRemoveFX(ushort fid);   /* 0x58d092 */
bool __fastcall dataInsertMacro(ushort mid, MSTEP *macroaddr);   /* 0x58d154 */
bool __fastcall dataRemoveMacro(ushort mid);   /* 0x58d33f */
void * __fastcall sndBSearch(void *key, void *base, int num, int len, datacmp cmp);   /* 0x58d49d */
int __cdecl maccmp(void *p1, void *p2);   /* 0x58d521 */
MSTEP * __fastcall dataGetMacro(ushort mid);   /* 0x58d53c */
int __cdecl smpcmp(void *p1, void *p2);   /* 0x58d5d2 */
int __fastcall dataGetSample(ushort sid, SAMPLE_INFO *newsmp);   /* 0x58d5ed */
int __cdecl curvecmp(void *p1, void *p2);   /* 0x58d6af */
void * __fastcall dataGetCurve(ushort cid);   /* 0x58d6ca */
KEYMAP * __fastcall dataGetKeymap(ushort cid);   /* 0x58d717 */
int __cdecl layercmp(void *p1, void *p2);   /* 0x58d764 */
LAYER * __fastcall dataGetLayer(ushort cid, ushort *n);   /* 0x58d77f */
int __cdecl fxcmp(void *p1, void *p2);   /* 0x58d7e0 */
FX_TAB * __fastcall dataGetFX(ushort fid);   /* 0x58d7f9 */
void __fastcall vidRemoveVoiceReferences(SYNTH_VOICE *svoice);   /* 0x58d82c */
uint __fastcall vidMakeNew(SYNTH_VOICE *svoice);   /* 0x58d978 */
uint __cdecl get_newvid(void);   /* 0x58da64 */
uint __fastcall vidGetInternalId(uint vid);   /* 0x58da8c */
VID_LIST * __fastcall get_vidlist(uint vid);   /* 0x58dabb */
uint __fastcall voiceAllocate(byte priority, byte maxVoices, ushort allocId, byte fxFlag);   /* 0x58db01 */
uint __fastcall voiceBlock(byte prio);   /* 0x58df10 */
void __fastcall voiceUnblock(uint voice);   /* 0x58dfae */
uint __fastcall apply_portamento(SYNTH_VOICE *svoice);   /* 0x58dfe8 */
ushort __fastcall synthGetVolume(uint vid);   /* 0x58e098 */
uint __fastcall check_portamento(byte key, byte midi, byte midiSet);   /* 0x58e100 */
uint __fastcall do_voice_portamento(byte key, byte midi, byte midiSet);   /* 0x58e15e */
uint __fastcall macStart(uint id, ushort allocId, byte key, byte vol, byte pan, byte midi, byte midiSet, ushort step, ushort trackid, byte makeVid, byte vGroup);   /* 0x58e3c4 */
uint __fastcall StartLayer(uint id, ushort allocId, byte baseKey, byte vol, byte pan, byte midi, byte midiSet, ushort step, ushort trackid, byte vGroup);   /* 0x58e6f4 */
uint __fastcall StartKeymap(uint id, byte baseKey, byte vol, byte pan, byte midi, byte midiSet, ushort step, ushort trackid, byte vGroup, short prioOffset);   /* 0x58ea44 */
uint __fastcall synthFXStart(ushort fid, byte vol, byte pan);   /* 0x58ed9e */
uint __fastcall sndFXStart(ushort fid, byte vol, byte pan);   /* 0x58ee59 */
uint __fastcall sndFXCheck(uint vid);   /* 0x58ee9c; custom storage [['ECX']]: __fastcall here */
void __fastcall sndFXAssignVolGroup2FXId(ushort fid, byte vGroup);   /* 0x58eebc */
int __fastcall sndFXPedal(uint vid, byte pedal);   /* 0x58ef1f */
int __fastcall synthFXPanning(uint vid, byte pan);   /* 0x58f005 */
int __fastcall sndFXPanning(uint vid, byte pan);   /* 0x58f0cc */
int __fastcall synthFXSurroundPanning(uint vid, byte span);   /* 0x58f109 */
int __fastcall sndFXSurroundPanning(uint vid, byte span);   /* 0x58f1d0 */
int __fastcall synthFXDoppler(uint vid, ushort doppler);   /* 0x58f20d */
int __fastcall sndFXDoppler(uint vid, ushort doppler);   /* 0x58f338 */
int __fastcall synthFXPitchBend(uint vid, ushort pb);   /* 0x58f375 */
int __fastcall sndFXPitchBend(uint vid, ushort pb);   /* 0x58f4a0 */
int __fastcall sndFXModulation(uint vid, byte modu);   /* 0x58f4dd */
int __fastcall synthFXVolume(uint vid, byte vol);   /* 0x58f5ff */
int __fastcall sndFXVolume(uint vid, byte vol);   /* 0x58f6c6 */
int __fastcall sndFXReverb(uint vid, byte reverb);   /* 0x58f703 */
int __fastcall synthSendKeyOff(uint vid);   /* 0x58f7e9 */
int __fastcall sndFXKeyOff(uint vid);   /* 0x58f878 */
void __fastcall sndConvertMs(uint *time);   /* 0x58f8af; custom storage [['ECX']]: __fastcall here */
void __fastcall sndConvertTicks(uint *out, SYNTH_VOICE *svoice);   /* 0x58f8c7 */
bool __fastcall mcmdWait(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58f8fc */
bool __fastcall mcmdWaitMs(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fa54 */
bool __fastcall mcmdEndOfMacro(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fa76 */
bool __fastcall mcmdStop(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58faaa */
bool __fastcall mcmdIfKey(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fafb */
bool __fastcall mcmdIfVelocity(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fb5a */
bool __fastcall mcmdIfModulation(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fbb9 */
bool __fastcall mcmdIfRandom(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fc3c */
bool __fastcall mcmdGoto(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fcb2 */
bool __fastcall mcmdTrapEvent(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fd1b */
bool __fastcall mcmdUntrapEvent(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fd61 */
bool __fastcall mcmdLoop(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fd87 */
bool __fastcall mcmdPlayMacro(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58fe88 */
bool __fastcall mcmdSendKeyOff(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x58ffa7 */
int __fastcall SendSingleKeyOff(uint vid);   /* 0x590033; custom storage [['ECX']]: __fastcall here */
bool __fastcall mcmdAddAgeCounter(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590099 */
bool __fastcall mcmdSetAgeCounter(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5900fc */
bool __fastcall mcmdSetAgeCounterSpeed(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590125 */
bool __fastcall mcmdAddPriority(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590166 */
bool __fastcall mcmdSetPriority(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5901c5 */
bool __fastcall mcmdSendFlag(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5901e5 */
bool __fastcall mcmdSetPitchWheelRange(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590212 */
bool __fastcall DoKeyWait(SYNTH_VOICE *svoice, MSTEP *cstep, int oldPitch);   /* 0x590240 */
int __fastcall CalcKeyBend(SYNTH_VOICE *svoice);   /* 0x590275; custom storage [['ECX']]: __fastcall here */
bool __fastcall mcmdSetKey(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590316 */
bool __fastcall mcmdAddKey(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x59039a */
bool __fastcall mcmdLastKey(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x59045b */
bool __fastcall mcmdStartSample(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5904ed */
void __fastcall SetPortamentoPitch(SYNTH_VOICE *svoice, uint rate);   /* 0x59064f */
bool __fastcall mcmdStopSample(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590686 */
bool __fastcall mcmdKeyOff(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5906ab */
bool __fastcall mcmdVibrato(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5906cc */
bool __fastcall mcmdSetupLFO(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5907d7 */
bool __fastcall mcmdSetPitch(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590857 */
bool __fastcall mcmdSetADSR(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x59089d */
bool __fastcall mcmdPitchSweep(SYNTH_VOICE *svoice, MSTEP *cstep, int num);   /* 0x590913 */
bool __fastcall mcmdSetPanning(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5909a4 */
bool __fastcall mcmdSetPianoPanning(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590a57 */
uint __fastcall TranslateVolume(uint volume, ushort curve);   /* 0x590aec */
bool __fastcall mcmdScaleVolume(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590b7c */
bool __fastcall mcmdEnvelope(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590c49 */
uint __fastcall sndConvert2Ms(uint time);   /* 0x590d6d */
bool __fastcall mcmdRandomKey(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590d7e */
bool __fastcall mcmdSetPitchbendAfterKeyOff(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590f25 */
bool __fastcall mcmdScaleReverb(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x590f49 */
void __fastcall SelectSource(CTRL_DEST *dest, MSTEP *cstep);   /* 0x590f6d */
bool __fastcall mcmdVolumeSelect(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x59105f */
bool __fastcall mcmdPanningSelect(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5910c2 */
bool __fastcall mcmdPitchWheelSelect(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x591125 */
bool __fastcall mcmdModWheelSelect(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x591188 */
bool __fastcall mcmdPedalSelect(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5911eb */
bool __fastcall mcmdPortamentoSelect(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x59124e */
bool __fastcall mcmdReverbSelect(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x5912b1 */
void __fastcall synthInitPortamento(SYNTH_VOICE *svoice);   /* 0x591314 */
bool __fastcall mcmdPortamento(SYNTH_VOICE *svoice, MSTEP *cstep);   /* 0x59139c */
void __cdecl synthHandle(void);   /* 0x591484 */
void __cdecl HandleVoices(void);   /* 0x5914b1 */
void __fastcall macHandleActive(SYNTH_VOICE *svoice);   /* 0x59257c; custom storage [['ECX']]: __fastcall here */
void __cdecl sndSilence(void);   /* 0x592e45 */
void __fastcall voiceKill(SYNTH_VOICE *svoice);   /* 0x592e70 */
int __fastcall voiceKillSound(uint voiceid);   /* 0x592eb5 */
void __fastcall synthKillAllVoices(byte musiconly);   /* 0x592f51 */
byte __fastcall sndReadFlag(byte num);   /* 0x593044 */
void __fastcall sndWriteFlag(byte num, byte value);   /* 0x593060 */
void __fastcall sndMono(byte mono);   /* 0x593084 */
void __fastcall synthVolume(uchar volume, ushort time, uchar vGroup, uchar seqMode, uint seqId);   /* 0x593097 */
void __fastcall sndVolume(uchar volume, ushort time, uchar volgroup);   /* 0x5933da */
void __fastcall sndMasterVolume(uchar volume, ushort time, byte music, byte sfx);   /* 0x593414 */
bool __fastcall synthIsFadeOutActive(uchar vGroup);   /* 0x593477 */
void __fastcall synthPauseVolume(uchar volume, ushort time, uchar vGroup);   /* 0x5934c9 */
void __fastcall sndPauseVolume(uchar volume, ushort time, uchar vGroup);   /* 0x593722 */
void __fastcall synthSetMusicVolumeType(uchar vGroup, byte type);   /* 0x593758 */
bool __cdecl sndIsIdle(void);   /* 0x593788 */
void __fastcall synthInit(uint mixFrq);   /* 0x593801 */
void __cdecl vidInit(void);   /* 0x593a7d */
void __cdecl dataInit(void);   /* 0x593b03 */
SND_PLAYBACKINFO * __cdecl sndGetPlayBackInfo(void);   /* 0x593b74 */
void __fastcall sndActivateReverb(SND_REVERB *rev);   /* 0x593b8d */
void __cdecl sndDeactivateReverb(void);   /* 0x593bab */
int __fastcall DoInit(uint mixFrq);   /* 0x593bca */
int __fastcall sndInit(uint playfrq, byte voices, byte music, byte sfx, byte studios, ushort maxdelay, uint flags, HWND hwnd);   /* 0x593c34 */
int __fastcall sndReInit(uint playfrq, byte voices, byte music, byte sfx, ushort maxdelay, uint flags);   /* 0x593cc1 */
void __cdecl sndQuit(void);   /* 0x593d46 */
void __cdecl sndShutdown(void);   /* 0x593d7b */
bool __cdecl sndIsInstalled(void);   /* 0x593db0 */
void __fastcall sndSetPaused(byte paused);   /* 0x593dba */
uint __fastcall seqStartPlay(SEQ_PAGE *norm, SEQ_PAGE *drum, MIDISETUP *midiSetup, SEQ_ARR *song, SND_PLAYPARA *para);   /* 0x593de0 */
uint __fastcall GetPublicId(uint privId);   /* 0x59441f */
void __fastcall DoPrgChange(SEQ_INSTANCE *seq, byte prg, byte midi);   /* 0x5944bc */
void __fastcall BuildTransTab(byte *tab, SEQ_PAGE *page);   /* 0x5945ec */
ushort __fastcall sndSeqGetLoopCnt(uint seqId);   /* 0x594668 */
uint __fastcall seqGetPrivateId(uint seqId);   /* 0x5946b1 */
bool __fastcall sndSeqGetValid(uint seqId);   /* 0x59471a */
void __fastcall seqPause(uint seqId);   /* 0x594746 */
void __fastcall ResetNotes(SEQ_INSTANCE *si);   /* 0x59482b */
void __fastcall KillNotes(SEQ_INSTANCE *si);   /* 0x5948fa */
void __fastcall sndSeqPause(uint seqId);   /* 0x594959 */
void __fastcall seqStop(uint seqId);   /* 0x594981 */
void __fastcall sndSeqStop(uint seqId);   /* 0x594a6a */
void __cdecl seqKillAllInstances(void);   /* 0x594a92 */
bool __fastcall sndSeqLoop(uint seqId, bool on);   /* 0x594ac8 */
void __fastcall seqSpeed(uint seqId, ushort speed);   /* 0x594b24 */
void __fastcall sndSeqSpeed(uint seqId, ushort speed);   /* 0x594ba8 */
void __fastcall seqContinue(uint seqId);   /* 0x594bd8 */
void __fastcall sndSeqContinue(uint seqId);   /* 0x594c3e */
void __fastcall seqMute(uint seqId, uint mask1, uint mask2);   /* 0x594c66 */
void __fastcall sndSeqMute(uint seqId, uint mask1, uint mask2);   /* 0x594d10 */
void __fastcall seqVolume(byte volume, ushort time, uint seqId, byte mode);   /* 0x594d46 */
void __fastcall sndSeqVolume(byte volume, ushort time, uint seqId, byte mode);   /* 0x594ee1 */
byte __fastcall sndSeqGetVolGroup(uint seqId);   /* 0x594f1b */
void __fastcall sndSeqAssignVolGroup2Track(uint seqId, byte track, byte vGroup);   /* 0x594f55 */
void __fastcall seqCrossFade(SND_CROSSFADE *ci, uint *new_seqId, byte irq_call);   /* 0x594fa9 */
void __fastcall sndSeqCrossFade(SND_CROSSFADE *ci, uint *new_seqId);   /* 0x59538d */
bool __fastcall sndSeqCrossFadeDone(uint *new_seqId);   /* 0x5953bf */
void __cdecl seqHandle(void);   /* 0x5953e5 */
void __cdecl HandleKeyOffNotes(void);   /* 0x5954ec */
void __fastcall seqFreeKeyOffNote(SEQ_NOTE *n);   /* 0x595534 */
bool __cdecl HandleEvent(void);   /* 0x5955af */
SEQ_NOTE * __cdecl AllocateNote(void);   /* 0x59598d */
void __fastcall FreeNote(SEQ_NOTE *n);   /* 0x595a07 */
void __fastcall DoAftertouchChange(byte value, byte midi);   /* 0x595a82 */
void __cdecl AdvanceTrackTimes(void);   /* 0x595aa7 */
bool __cdecl HandleNotes(void);   /* 0x595b50 */
void __fastcall MoveNoteToKeyOff(SEQ_NOTE *n);   /* 0x595c1c */
void __cdecl HandlePitchStream(void);   /* 0x595ca9 */
void __cdecl HandleModStream(void);   /* 0x595fcc */
bool __cdecl HandleTrackEvents(void);   /* 0x5962d3 */
void __fastcall DoVolChange(byte vol, byte midi);   /* 0x59678d */
void __cdecl SetTickDelta(void);   /* 0x5967b2 */
void __cdecl HandleMasterTrack(void);   /* 0x596845 */
void __cdecl AdvanceMasterTime(void);   /* 0x5968d4 */
void __fastcall RewindMTrack(uint time);   /* 0x59693b */
void __cdecl seqInit(void);   /* 0x596985 */
void __cdecl ClearNotes(void);   /* 0x5969d1 */
void __cdecl InitPublicIds(void);   /* 0x596a46 */
void __cdecl dataInitStack(void);   /* 0x596a60 */
void __fastcall InsertCurves(ushort *ref, POOL_DATA *pool);   /* 0x596a6e */
MEM_DATA * __fastcall GetCurveAddr(ushort id, POOL_DATA *pool);   /* 0x596ac1 */
MEM_DATA * __fastcall GetPoolAddr(ushort id, MEM_DATA *m);   /* 0x596ae2 */
void __fastcall InsertKeymaps(ushort *ref, POOL_DATA *pool);   /* 0x596b23 */
MEM_DATA * __fastcall GetKeymapAddr(ushort id, POOL_DATA *pool);   /* 0x596b76 */
void __fastcall InsertLayers(ushort *ref, POOL_DATA *pool);   /* 0x596b97 */
MEM_DATA * __fastcall GetLayerAddr(ushort id, POOL_DATA *pool);   /* 0x596bf2 */
void __fastcall InsertSamples(ushort *ref, void *samples, SDIR_DATA *sdir);   /* 0x596c13 */
SAMPLE_HEADER * __fastcall GetSampleAddr(ushort sid, void *samples, SDIR_DATA *sdir, void **smpdata);   /* 0x596c7c */
void __fastcall InsertFXTab(FX_DATA *fd);   /* 0x596cdc; custom storage [['ECX']]: __fastcall here */
void __fastcall RemoveFXTab(FX_DATA *fd);   /* 0x596d71; custom storage [['ECX']]: __fastcall here */
bool __fastcall sndPushGroup(GROUP_DATA *prj_data, ushort gid, void *samples, SDIR_DATA *sdir, POOL_DATA *pool);   /* 0x596db2 */
void __fastcall InsertMacros(ushort *ref, POOL_DATA *pool);   /* 0x596ec5 */
MEM_DATA * __fastcall GetMacroAddr(ushort id, POOL_DATA *pool);   /* 0x596f18 */
bool __cdecl sndPopGroup(void);   /* 0x596f38 */
void __fastcall RemoveMacros(ushort *ref);   /* 0x597001; custom storage [['ECX']]: __fastcall here */
void __fastcall RemoveCurves(ushort *ref);   /* 0x597032; custom storage [['ECX']]: __fastcall here */
void __fastcall RemoveKeymaps(ushort *ref);   /* 0x597063; custom storage [['ECX']]: __fastcall here */
void __fastcall RemoveLayers(ushort *ref);   /* 0x597094; custom storage [['ECX']]: __fastcall here */
void __fastcall RemoveSamples(ushort *ref);   /* 0x5970c5; custom storage [['ECX']]: __fastcall here */
bool __fastcall dataUnusedStub(uint param_1, ushort param_2, uint param_3, uint param_4);   /* 0x5970f6 */
uint __fastcall seqPlaySong(ushort sgid, ushort sid, void *arrfile, SND_PLAYPARA *para, byte irq_call);   /* 0x59710b */
uint __fastcall sndSeqPlay(ushort sgid, ushort sid, void *arrfile, SND_PLAYPARA *para);   /* 0x597258 */
bool __fastcall salGetOutputBuffer(void **buffer, uint *bytes);   /* 0x597280 */
bool __fastcall salWriteOutputBuffer(uint bytes);   /* 0x5973ef */
void __cdecl salCopyBuffer(void *dst, void *src, uint bytes);   /* 0x597549 */
void __cdecl salCallback(void);   /* 0x59756e */
void __stdcall salTimerCallback(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2);   /* 0x597766 */
void __cdecl salInitFpu(void);   /* 0x5977cc */
DWORD __stdcall salCallbackThread(LPVOID lpThreadParameter);   /* 0x5977f9 */
void __fastcall salStartCallback(uint period, uint bufferFrames, uint rate);   /* 0x59789b */
void __cdecl salStopCallback(void);   /* 0x597b39 */
uchar __fastcall salCreateSecondaryBuffer(uint *rate, uchar *stereo, uchar *bits, uint *frames, char *deviceName);   /* 0x597bd2 */
void __fastcall salReportDirectSoundError(char *message, HRESULT result);   /* 0x597ece */
uchar __fastcall salInitDirectSound(HWND hwnd, uint *rate, uchar *stereo, uchar *bits, uint *frames, char *deviceName);   /* 0x597ede */
WINBOOL __stdcall salEnumDeviceCallback(LPGUID guid, LPCSTR description, LPCSTR param_3, LPVOID context);   /* 0x59813e */
bool __cdecl salReleaseSecondaryBuffer(void);   /* 0x5981ed */
bool __cdecl salExitDirectSound(void);   /* 0x59824f */
uint __fastcall hwInit(HWND hwnd, uint *frq, ushort numVoices, uchar numStudios, uint maxdelay, uint flags);   /* 0x598314 */
uchar __fastcall salInitOutput(uint rate, uchar stereo, uchar bits, uint frames, ushort voices, uchar numStudios, uint maxdelay, uint flags);   /* 0x59838a */
int __fastcall hwReInit(uint *frq, ushort numVoices, uint maxdelay, uint flags);   /* 0x598499 */
void __cdecl hwExit(void);   /* 0x59850b */
void __cdecl hwReExit(void);   /* 0x598521 */
void __cdecl hwDisableIrq(void);   /* 0x598530 */
void __cdecl hwEnableIrq(void);   /* 0x59855b */
bool __fastcall hwIsActive(uint v);   /* 0x598587 */
byte __cdecl hwGlobalActivity(void);   /* 0x59859a */
void __fastcall hwInitSamplePlayback(uint v, SAMPLE_INFO *newsmp, byte set_defadsr);   /* 0x5985a1 */
void __fastcall hwRelease(uint v, byte off);   /* 0x5985c2 */
void __fastcall hwBreak(uint v);   /* 0x5985f3 */
void __fastcall hwSetADSR(uint v, ADSR_INFO *adsr);   /* 0x598606 */
void __fastcall hwStart(uint v);   /* 0x598621 */
void __fastcall hwKeyOff(uint v);   /* 0x598636 */
void __fastcall hwScaleReverb(uint v);   /* 0x598649 */
void __fastcall hwSetPitch(uint v, uint speed);   /* 0x598654 */
void __fastcall hwSetVolume(uint v, uint vol, uint pan, uint span, uint reverb);   /* 0x59866f */
void __fastcall hwOff(uint v);   /* 0x598698 */
void __fastcall hwClearActive(uint v);   /* 0x5986c9 */
void __fastcall hwSetAuxBusActive(byte state);   /* 0x5986dc */
void __fastcall hwActivateReverb(SND_REVERB *rev);   /* 0x5986ef */
void __cdecl hwDeactivateReverb(void);   /* 0x5986fa */
uint __fastcall hwGetPos(uint v);   /* 0x5986ff */
void __fastcall hwFlushStream(short *samples, int count);   /* 0x598712 */
void __fastcall hwCopyLoopSamples(void *samples, int len);   /* 0x598722 */
void * __fastcall hwTransAddr(void *samples);   /* 0x59877e */
void __fastcall hwSetPaused(byte state);   /* 0x59878c */
void __fastcall salApplyMatrix(float *mat, float *vec, float *out);   /* 0x5987a0 */
float __fastcall salNormalizeVector(float *vec);   /* 0x598849 */
void __fastcall salCrossProduct(float *out, float *a, float *b);   /* 0x5988b9 */
void __fastcall salInvertMatrix(float *out, float *mat);   /* 0x598926 */
float __cdecl sndSqrt(float x);   /* 0x598b3f */
uint __cdecl sndGetPitch(byte key, uint sInfo);   /* 0x598b60 */
uint __cdecl sndPitchUpOne(ushort note);   /* 0x598bbb */
uint __cdecl sndPitchDownOne(ushort note);   /* 0x598bd2 */
uint __cdecl sndPitchUp(ushort note, uint semitones);   /* 0x598be9 */
uint __cdecl sndPitchDown(ushort note, uint semitones);   /* 0x598c06 */
void __cdecl sndPitchBendUp(ushort bend, uint *from, uint *to, ushort note);   /* 0x598c23 */
void __cdecl sndPitchBendDown(ushort bend, uint *from, uint *to, ushort note);   /* 0x598c7e */
void __cdecl CalcBus(float *volA, float *volB, uint vol, uint pan);   /* 0x598cd9 */
void __cdecl MixVoices(SAL_MIX0_VOICE *voices, int frames, void *out);   /* 0x598dc0 */
void __cdecl StartEnvelope(SAL_MIX0_VOICE *voice);   /* 0x598f60; custom storage [['EAX']], purge 0: no convention compiles to it */
SAL_MIX0_VOICE * __cdecl HandleEnvelope(SAL_MIX0_VOICE *voice, int frames);   /* 0x598fa4; custom storage [['EAX'], ['EBX']], purge 0: no convention compiles to it */
void __cdecl salMix0Release(SAL_MIX0_VOICE *svoice);   /* 0x59910c */
void __cdecl SetVoiceMainBus(SAL_MIX0_VOICE *voice);   /* 0x59911b */
void __cdecl salMix0Init(SAL_MIX0_VOICE *voices, uint voiceCount, uint rate, uint format, uchar numStudios, float *auxBus, float *mainBus);   /* 0x599126 */
void __cdecl salMix0Exit(void);   /* 0x599189 */
void __cdecl salMix0Start(SAL_MIX0_VOICE *svoice, byte studio);   /* 0x59918a */
void __cdecl salMix0Break(SAL_MIX0_VOICE *svoice);   /* 0x59920f */
void __cdecl salMix0KeyOff(SAL_MIX0_VOICE *svoice);   /* 0x59923e */
uint __cdecl salCalcPitch(uint frq);   /* 0x599249 */
SAL_MIX0_VOICE * __cdecl MixVoiceStore(SAL_MIX0_VOICE *voice, int frames, float *bus);   /* 0x59926d; custom storage [['EAX'], ['EBX'], ['EDX']], purge 0: no convention compiles to it */
SAL_MIX0_VOICE * __cdecl MixVoiceAdd(SAL_MIX0_VOICE *voice, int frames, float *bus);   /* 0x5995de; custom storage [['EAX'], ['EBX'], ['EDX']], purge 0: no convention compiles to it */
void __cdecl StoreOutput16StereoAux(float *auxBus, float *mainBus, short *out, int frames);   /* 0x599987; custom storage [['EAX'], ['ECX'], ['EDX'], ['EBX']], purge 0: no convention compiles to it */
void __cdecl StoreOutput16Stereo(float *mainBus, short *out, int frames);   /* 0x599a2f; custom storage [['EAX'], ['EDX'], ['EBX']], purge 0: no convention compiles to it */
void __cdecl StoreOutput8Mono(float *mainBus, byte *out, int frames);   /* 0x599ad5; custom storage [['EAX'], ['EDX'], ['EBX']], purge 0: no convention compiles to it */
void __cdecl StoreOutput8MonoAux(float *auxBus, float *mainBus, byte *out, int frames);   /* 0x599b1a; custom storage [['EAX'], ['ECX'], ['EDX'], ['EBX']], purge 0: no convention compiles to it */
void __cdecl StoreOutput8Stereo(float *mainBus, byte *out, int frames);   /* 0x599b6d; custom storage [['EAX'], ['EDX'], ['EBX']], purge 0: no convention compiles to it */
void __cdecl StoreOutput8StereoAux(float *auxBus, float *mainBus, byte *out, int frames);   /* 0x599bf1; custom storage [['EAX'], ['ECX'], ['EDX'], ['EBX']], purge 0: no convention compiles to it */
void __cdecl HandleReverb(float *bus, int frames);   /* 0x599c87; custom storage [['EAX'], ['EDX']], purge 0: no convention compiles to it */
void __cdecl AddDpopSums(float *bus, int frames);   /* 0x599d44; custom storage [['EAX'], ['EDX']], purge 0: no convention compiles to it */
ulonglong __cdecl ReadTimeStamp(void);   /* 0x599d9f */
void __cdecl streamInit(void);   /* 0x599dc0 */
void __cdecl streamHandle(void);   /* 0x599df6 */
void __cdecl streamCorrectLoops(void);   /* 0x599fbb */
uint __fastcall sndStreamAlloc(byte prio, void *buffer, uint size, uint frq, byte vol, byte pan, byte span, byte fxvol, SND_STREAM_UPDATE_CALLBACK update_function, uint user);   /* 0x59a014 */
uint __fastcall sndStreamAllocLength(uint num);   /* 0x59a162 */
void __fastcall sndStreamMixParameter(uint stid, byte vol, byte pan, byte span, byte fxvol);   /* 0x59a174 */
void __fastcall sndStreamFree(uint stid);   /* 0x59a1db */
void __fastcall salMixOutput(SAL_MIX0_VOICE *voices, uint len, void *dest);   /* 0x59a230 */
bool __fastcall salIsActive(byte v);   /* 0x59a279 */
void __fastcall salSetADSR(byte v, ADSR_INFO *adsr);   /* 0x59a2c9 */
void __fastcall salSetRelease(byte v, ushort release);   /* 0x59a372 */
void __fastcall salInitSamplePlayback(byte v, SAMPLE_INFO *newsmp, byte set_defadsr);   /* 0x59a3bc */
void __fastcall salSetPitch(byte v, uint speed);   /* 0x59a4d4 */
void __fastcall salStart(byte v, byte studio);   /* 0x59a545 */
void __fastcall salBreak(byte v);   /* 0x59a594 */
void __fastcall salKeyOff(byte v);   /* 0x59a5dc */
void __fastcall salRelease(byte v);   /* 0x59a624 */
void __fastcall salSetVolume(byte v, uint vol, uint pan, uint span, uint reverb);   /* 0x59a66c */
void __fastcall salCalcVolume(float *mix0, float *mix1, float *mix2, float *mix3, int vol, int pan, int span, int reverb);   /* 0x59a748 */
void __fastcall salClearActive(byte v);   /* 0x59a999 */
uint __fastcall salGetPos(byte v);   /* 0x59a9d9 */
uchar __fastcall salSetupMixer(SAL_MIX0_VOICE *state, uint voices, uint rate, uchar format, uchar numStudios, uint frames, uint maxdelay, uint flags);   /* 0x59aa30 */
void __cdecl salExitMixer(void);   /* 0x59aae9 */
void __fastcall FillBytes(void *dst, byte value, uint count);   /* 0x59ab30 */
uchar __fastcall salInitMixer(uint voices, uint rate, uint frames, uint maxdelay, uint flags);   /* 0x59ab6c */
void __cdecl salMix1Exit(void);   /* 0x59ae06 */
void __fastcall StoreOutput(short *dest, uint len);   /* 0x59ae19 */
void __cdecl StoreOutputFloat(short *dest, uint len);   /* 0x59ae89 */
void __fastcall StartADSR(SAL_MIX1_VOICE *voice);   /* 0x59af20 */
bool __fastcall HandleADSR(byte v);   /* 0x59af46; custom storage [['ECX']]: __fastcall here */
int __cdecl InterpolateLevel(int frac, int from, int to);   /* 0x59b12e */
void __fastcall salMix1Release(byte v);   /* 0x59b156 */
void __fastcall salMix1MixOutput(uint len, void *dest);   /* 0x59b193 */
void __cdecl MixVoice16(SAL_MIX1_PARA *para);   /* 0x59b9c9 */
void __cdecl FillMixBuses(uint len);   /* 0x59bca4 */
void __cdecl FillMixBusesFloat(uint len);   /* 0x59beac */
void __cdecl FadeDpopSums(void);   /* 0x59bf99 */
void __cdecl FadeDpopSumsFloat(void);   /* 0x59bfec */
bool __fastcall salMix1IsActive(byte v);   /* 0x59c03d */
void __fastcall salMix1InitSamplePlayback(byte v, SAMPLE_INFO *newsmp, byte set_defadsr);   /* 0x59c059 */
void __fastcall salMix1SetPitch(byte v, uint speed);   /* 0x59c156 */
void __fastcall salMix1Start(byte v);   /* 0x59c1aa */
void __fastcall salMix1Break(byte v);   /* 0x59c21f */
void __fastcall AddDpop(int *sum, short delta);   /* 0x59c333 */
void __fastcall salMix1ClearActive(byte v);   /* 0x59c3c4 */
void __fastcall salMix1SetVolume(byte v, short vol0, short vol1, short vol2, short vol3);   /* 0x59c3e1 */
void __fastcall salMix1SetADSR(byte v, ADSR_INFO *adsr);   /* 0x59c44e */
void __fastcall salMix1SetRelease(byte v, ushort release);   /* 0x59c4c6 */
void __fastcall salMix1KeyOff(byte v);   /* 0x59c4ed */
uint __fastcall salMix1GetPos(byte v);   /* 0x59c50a */
void __cdecl MixVoiceFloat(SAL_MIX1_PARA *para);   /* 0x59c530 */
void __cdecl MixVoiceFloatNoInterp(SAL_MIX1_PARA *para);   /* 0x59c8fd */
void __cdecl MixVoiceFloatStereoNoInterp(SAL_MIX1_PARA *para);   /* 0x59cbe6 */
void __cdecl MixVoiceFloatStereo(SAL_MIX1_PARA *para);   /* 0x59cdd5 */
uint __fastcall stream_start(uint sample, uint frq, byte prio, byte vol, byte pan, byte span, byte fxvol);   /* 0x59d0b0 */
uint __cdecl stream_lock_acquire(void);   /* 0x59d2c1 */
void __fastcall stream_lock_release(uint lock_state);   /* 0x59d2ee */
uint __fastcall stream_assign_handle(uint slot);   /* 0x59d320 */
bool __fastcall stream_stop(uint handle);   /* 0x59d3fa */
uint __fastcall stream_find_slot(uint handle);   /* 0x59d447 */
void __fastcall stream_release_slot(uint slot);   /* 0x59d49f */
bool __fastcall stream_is_busy(uint handle);   /* 0x59d527 */
bool __fastcall stream_set_mix(uint handle, byte vol, byte pan, byte span, byte fxvol);   /* 0x59d56f */
void __cdecl stream_update(void);   /* 0x59d622 */
bool __fastcall stream_buffer_callback(short *buffer1, uint len1, short *buffer2, uint len2, uint slot);   /* 0x59d91c */
void __cdecl stream_semaphore_wait(void);   /* 0x59d97b */
void __cdecl stream_semaphore_release(void);   /* 0x59d98e */
float __fastcall stream_get_time(uint handle, float *duration);   /* 0x59d9a3 */
bool __fastcall stream_set_package(void *package, int thread_id);   /* 0x59da6a */
void __cdecl stream_init(void);   /* 0x59daaf */
void __cdecl stream_create_lock(void);   /* 0x59db25 */
void __cdecl stream_wait_idle(void);   /* 0x59db3d */
void __cdecl stream_exit(void);   /* 0x59db7c */
void __cdecl stream_close_lock(void);   /* 0x59dbf4 */
int __cdecl virtherc_register(LecShare_ServiceTable *lecshare, char *);   /* 0x5b87d0 */
void __cdecl virtherc_unregister(void);   /* 0x5b8825 */
int __cdecl virtherc_startup(void);   /* 0x5b884b */
void __cdecl virtherc_shutdown(void);   /* 0x5b8963 */
void __cdecl virtherc_set_cursor(int x, int y);   /* 0x5b89a6 */
void __cdecl virtherc_get_cursor(int *x, int *y);   /* 0x5b8a24 */
void __cdecl virtherc_putc(char c);   /* 0x5b8a4a */
void __cdecl virtherc_printf(char *format, ...);   /* 0x5b8a7e */
void __cdecl virtherc_printf_nowrap(char *format, ...);   /* 0x5b8b28 */
void __cdecl virtherc_fill_rect(int x, int y, int width, int height, char fill_char);   /* 0x5b8be8 */
int __cdecl virtherc_get_height(void);   /* 0x5b8c13 */
int __cdecl virtherc_get_width(void);   /* 0x5b8c20 */
char * __cdecl virtherc_get_row(int y);   /* 0x5b8c30 */
void __cdecl virtherc_advance_cursor(int newline, int wrap);   /* 0x5b8c4b */
void __cdecl bitmap_draw_bevel_rect(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, uint hilite, uint face, uint);   /* 0x5b8d30 */
void __cdecl bitmap_xor_rect(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, uint color);   /* 0x5b8df0 */
void __cdecl bitmap_xor_rect_frame(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, uint color);   /* 0x5b8f90 */
void __cdecl bitmap_tile_rect(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, bitmap *src_bitmap, int src_x, int src_y, int src_width, int src_height);   /* 0x5b9050 */
void __cdecl bitmap_tile_rect_rows(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, int height, byte *src_row, int src_pitch, int src_height);   /* 0x5b90f6 */
void __cdecl bitmap_draw_line_pixels8_transparent(bitmap *, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, int src_width, byte *src_row, uint transparent);   /* 0x5b9190 */
void __cdecl bitmap_xor_line(bitmap *, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, uint color);   /* 0x5b9b50 */
void __cdecl bitmap_xor_hline(bitmap *, bitmap_clip_rect *clip, int x, int y, int width, uint color);   /* 0x5ba223 */
void __cdecl bitmap_xor_vline(bitmap *, bitmap_clip_rect *clip, int x, int y, int height, uint color);   /* 0x5ba32d */
void __cdecl bitmap_draw_line_pixels8(bitmap *, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, int src_width, byte *src_row);   /* 0x5ba440 */
int __cdecl rle_encode(byte *out, byte *src, int count, int out_size);   /* 0x5bacf0 */
void __cdecl rle_begin(byte *out, int out_size);   /* 0x5bad44 */
int __cdecl rle_end(void);   /* 0x5bad6e */
int __cdecl rle_put_byte(byte b);   /* 0x5badc6 */
void __fastcall stream_copy_bytes(void *dst, void *src, int count);   /* 0x5bc440 */
void __fastcall stream_fill_bytes(void *dst, byte value, int count);   /* 0x5bc48d */
void __fastcall stream_decoder_init(stream_decoder *dec, byte *source, short *pcm, uint pcm_samples);   /* 0x5bc4c9 */
void __fastcall stream_decoder_update(stream_decoder *dec);   /* 0x5bc5c7 */
uint __fastcall stream_decoder_consume(stream_decoder *dec, uint count);   /* 0x5bca11 */
void __fastcall stream_decoder_play(stream_decoder *dec);   /* 0x5bcac8 */
void __fastcall stream_decoder_stop(stream_decoder *dec);   /* 0x5bcaec */
void __fastcall stream_synth_filter(stream_decoder *dec, short *coeff_codes, short *history, short *out);   /* 0x5bcb10 */
void __fastcall stream_filter_lattice(stream_decoder *dec, short *coeffs, int count, short *in, short *out);   /* 0x5bce13 */
void __fastcall stream_synth_block(stream_decoder *dec, short *coeff_codes, short *lags, short *gains, short *offsets, short *scales, short *pulses, short *out);   /* 0x5bcfc2 */
void __fastcall stream_synth_lag(stream_decoder *dec, short lag, short gain_index, short *block);   /* 0x5bd108 */
void __fastcall stream_synth_pulses(short scale, short offset, short *pulses, short *block);   /* 0x5bd1f5 */
int __fastcall stream_decode_frame(stream_decoder *dec, byte *frame, short *out);   /* 0x5bd3bb */
int __fastcall stream_decode_block(stream_decoder *dec, short *out);   /* 0x5bd7d3 */
void __fastcall stream_zero_bytes(void *dst, int count);   /* 0x5bef13 */

/* the functions it calls or names */
gzFile __cdecl gzopen(char *path, char *mode);   /* 0x5211e4 */
int __cdecl destroy(gz_stream *s);   /* 0x521937 */
int __cdecl gzread(gz_stream *file, voidp buf, uint len);   /* 0x521a4b */
int __cdecl gzwrite(gz_stream *file, voidp buf, uint len);   /* 0x521e08 */
int __cdecl gzflush(gz_stream *file, int flush);   /* 0x521fb7 */
long __cdecl gzseek(gz_stream *file, long offset, int whence);   /* 0x522148 */
int __cdecl gzclose(gz_stream *file);   /* 0x5224a2 */
void __cdecl jpeg_CreateDecompress(j_decompress_ptr cinfo, int version, size_t structsize);   /* 0x53d0f0 */
void __cdecl jpeg_destroy_decompress(j_decompress_ptr cinfo);   /* 0x53d26a */
int __cdecl jpeg_read_header(j_decompress_ptr cinfo, boolean require_image);   /* 0x53d28c */
boolean __cdecl jpeg_finish_decompress(j_decompress_ptr cinfo);   /* 0x53d7e9 */
void __cdecl jpeg_set_file_services(file_services *file);   /* 0x53d900 */
void __cdecl jpeg_stdio_src(j_decompress_ptr cinfo, void *infile);   /* 0x53d90d */
jpeg_error_mgr * __cdecl jpeg_std_error(jpeg_error_mgr *err);   /* 0x53daf0 */
void __cdecl jpeg_set_memory_services(memory_services *memory);   /* 0x53dda0 */
boolean __cdecl jpeg_start_decompress(j_decompress_ptr cinfo);   /* 0x53de80 */
JDIMENSION __cdecl jpeg_read_scanlines(j_decompress_ptr cinfo, JSAMPARRAY scanlines, JDIMENSION max_lines);   /* 0x53e10f */
void __cdecl out_of_memory(j_common_ptr cinfo, int which);   /* 0x542e93 */
void __cdecl srand(uint seed);   /* 0x59dca0 */
int __cdecl rand(void);   /* 0x59dcb0 */
void __cdecl _assert(void *expr, void *filename, uint lineno);   /* 0x59dcf0 */
double __cdecl cos(double x);   /* 0x59e094 */
double __cdecl fabs(double p0);   /* 0x59e160 */
double __cdecl sqrt(double x);   /* 0x59e274 */
double __cdecl sin(double x);   /* 0x59e334 */
double __cdecl fmod(double x, double y);   /* 0x59e3d0 */
void * __cdecl memset(void *dst, int val, size_t count);   /* 0x59e410 */
int __cdecl sprintf(char *, char *format, ...);   /* 0x59e470 */
int __cdecl strcmp(char *src, char *dst);   /* 0x59e570 */
double __cdecl ceil(double p0);   /* 0x59e600 */
size_t __cdecl fwrite(void *buffer, size_t size, size_t count, FILE *stream);   /* 0x59e740 */
int __cdecl fclose(FILE *stream);   /* 0x59e9a0 */
FILE * __cdecl fopen(_TSCHAR__ACCESS *file, _TSCHAR__ACCESS *mode);   /* 0x59ebf0 */
char * __cdecl strcpy(char *dst, char *src);   /* 0x59ec10 */
char * __cdecl strcat(char *dst, char *src);   /* 0x59ec20 */
size_t __cdecl strlen(char *str);   /* 0x59ed00 */
char * __cdecl _strupr(char *);   /* 0x59ed80 */
int __cdecl strncmp(char *first, char *last, size_t count);   /* 0x59ef70 */
int __cdecl _strcmpi(char *dst, char *src);   /* 0x59efb0 */
long __cdecl atol(char *nptr);   /* 0x59f080 */
int __cdecl atoi(char *nptr);   /* 0x59f180 */
char * __cdecl strncpy(char *dest, char *source, size_t count);   /* 0x59f1a0 */
char * __cdecl strstr(char *str1, char *str2);   /* 0x59f2a0 */
int __cdecl abs(int n);   /* 0x59f320 */
void __cdecl qsort(void *base, uint num, uint width, comp *);   /* 0x59f350 */
void __cdecl swap(char *a, char *b, uint width);   /* 0x59f600 */
char * __cdecl strchr(char *, int ch);   /* 0x59f660 */
void * __cdecl malloc(size_t nSize);   /* 0x59f720 */
void * __cdecl realloc(void *pUserData, size_t nNewSize);   /* 0x59fb70 */
void __cdecl free(void *pUserData);   /* 0x5a00f0 */
long __cdecl ftell(FILE *stream);   /* 0x5a1010 */
int __cdecl fseek(FILE *stream, long offset, int whence);   /* 0x5a1320 */
size_t __cdecl fread(void *buffer, size_t size, size_t count, FILE *stream);   /* 0x5a14c0 */
void * __cdecl bsearch(void *key, void *base, size_t num, size_t width, compare *);   /* 0x5a16d0 */
int __cdecl tolower(int c);   /* 0x5a17d0 */
int __cdecl _isctype(int c, int mask);   /* 0x5a19a0 */
void * __cdecl memcpy(void *dst, void *src, size_t count);   /* 0x5a1a60 */
int __cdecl remove(_TSCHAR__ACCESS *path);   /* 0x5a1da0 */
int __cdecl _mkdir(_TSCHAR__ACCESS *path);   /* 0x5a1df0 */
int __cdecl _fileno(FILE *stream);   /* not called in the original */
long __cdecl _filelength(int filedes);   /* 0x5a1e40 */
_Noreturn void __cdecl exit(int code);   /* 0x5a1f40 */
double __cdecl floor(double p0);   /* 0x5a20c0 */
int __cdecl sscanf(char *, char *format, ...);   /* 0x5a24a0 */
int __cdecl printf(char *format, ...);   /* 0x5a2560 */
void __cdecl _splitpath(_TSCHAR__ACCESS *path, _TSCHAR__ACCESS *drive, _TSCHAR__ACCESS *dir, _TSCHAR__ACCESS *fname, _TSCHAR__ACCESS *ext);   /* 0x5a2600 */
void * __cdecl memmove(void *dst, void *src, size_t count);   /* 0x5a2850 */
int __cdecl toupper(int c);   /* 0x5a2b90 */
clock_t __cdecl clock(void);   /* 0x5a2d60 */
int __cdecl vsprintf(char *, char *format, va_list ap);   /* 0x5a2dd0 */
char * __cdecl strrchr(char *, int ch);   /* 0x5a2ed0 */
void * __cdecl memchr(void *buf, int chr, size_t cnt);   /* 0x5a2f00 */
int __cdecl fflush(FILE *stream);   /* 0x5a2fb0 */
int __cdecl _getdrive(void);   /* 0x5a3260 */
int __cdecl _chdrive(int drive);   /* 0x5a32c0 */
int __cdecl rename(_TSCHAR__ACCESS *oldname, _TSCHAR__ACCESS *newname);   /* 0x5a3350 */
char * __cdecl strncat(char *front, char *back, size_t count);   /* 0x5a33a0 */
int __cdecl fprintf(FILE *str, char *format, ...);   /* 0x5a34d0 */
int __cdecl memcmp(void *buf1, void *buf2, size_t count);   /* 0x5a3a30 */
char * __cdecl getenv(_TSCHAR__ACCESS *option);   /* 0x5a3c30 */
_Noreturn void __cdecl longjmp(_JMP_BUF *env, int value);   /* 0x5a3d18 */
int __cdecl _setjmp3(_JMP_BUF *env, int nr_of_args);   /* 0x5a3d94; custom storage [['stack:0x4'], ['stack:0x8']]: __cdecl here */
double __cdecl acos(double x);   /* 0x5a3e24 */
int __cdecl _putenv(_TSCHAR__ACCESS *option);   /* 0x5a3ee0 */
double pow(double x, double y);   /* 0x5a4029 */
int __cdecl _strnicmp(char *first, char *last, size_t count);   /* 0x5a4230 */
int __cdecl _getch(void);   /* 0x5a4340 */
_TSCHAR__ACCESS * __cdecl _getcwd(_TSCHAR__ACCESS *pnbuf, int maxlen);   /* 0x5a4600 */
uint __cdecl _control87(uint p0, uint p1);   /* 0x5b0bf0 */

/* the runtime's functions the compiler expanded in place or calls by an entry of its own, as C declares them */
int abs(int x);
long lrint(double x);
long lrintf(float x);
double tan(double x);

/* globals */
extern DIOBJECTDATAFORMAT c_rgodfDIJoystick[44];   /* 0x005bb0b0 */
extern DIDATAFORMAT c_dfDIJoystick;   /* 0x005bb370 */
extern DIOBJECTDATAFORMAT c_rgodfDIMouse[7];   /* 0x005bb390 */
extern DIDATAFORMAT c_dfDIMouse;   /* 0x005bb400 */
extern DIOBJECTDATAFORMAT c_rgodfDIKeyboard[256];   /* 0x005bb420 */
extern DIDATAFORMAT c_dfDIKeyboard;   /* 0x005bc420 */
extern byte jpeg_zigzag[80];   /* 0x005bfb00 */
extern double jpeg_idct_scale[8];   /* 0x005bfb50 */
extern float lv8_train_alert_dist;   /* 0x005c15f0 = 15.0f in .rdata */
extern float lv8_transport_alert_dist;   /* 0x005c15f4 = 1e+01f in .rdata */
extern float lv9_shuttle_health_warn1;   /* 0x005c1600 = 35.0f in .rdata */
extern float lv9_shuttle_health_warn2;   /* 0x005c1604 = 15.0f in .rdata */
extern float lv9_shuttle_health_warn3;   /* 0x005c1608 = 2.0f in .rdata */
extern float lvb_atpt_near_dist;   /* 0x005c160c = 16.0f in .rdata */
extern float lvb_speech_gap;   /* 0x005c1610 = 12.0f in .rdata */
extern float lvb_music_hold_floor;   /* 0x005c1614 = 0.0f in .rdata */
extern float lve_speech_gap;   /* 0x005c1620 = 6.0f in .rdata */
extern float lvg_ceiling_y;   /* 0x005c1630 = -24.0f in .rdata */
extern double lvh_ceiling_y;   /* 0x005c1638 = -0.3 in .rdata */
extern byte bitmap_blend_table[256][256];   /* 0x005c27f0 */
extern float hal_deg_to_rad;   /* 0x005e2e64 = 0.017453292f in .rdata */
extern uint hal_anim_max_slots;   /* 0x005e2ee8 */
extern float mixCoefScale;   /* 0x005e2f34 = 3.0517578e-05f in .rdata */
extern GUID IID_IDirectDraw4;   /* 0x005e4ae8 */
extern GUID IID_IDirectDrawGammaControl;   /* 0x005e4bc8 */
extern GUID GUID_MiscellaneousCallbacks;   /* 0x005e4ca8 */
extern GUID GUID_D3DCallbacks2;   /* 0x005e4ce8 */
extern GUID GUID_D3DCallbacks3;   /* 0x005e4d08 */
extern GUID GUID_NonLocalVidMemCaps;   /* 0x005e4d18 */
extern GUID GUID_D3DExtendedCaps;   /* 0x005e4d48 */
extern GUID GUID_ZPixelFormats;   /* 0x005e4d58 */
extern GUID GUID_DDMoreSurfaceCaps;   /* 0x005e4d68 */
extern GUID GUID_D3DParseUnknownCommandCallback;   /* 0x005e4db8 */
extern GUID IID_IDirect3D;   /* 0x005e4de8 */
extern GUID IID_IDirect3D2;   /* 0x005e4df8 */
extern GUID IID_IDirect3D3;   /* 0x005e4e08 */
extern GUID IID_IDirect3DRampDevice;   /* 0x005e4e18 */
extern GUID IID_IDirect3DRGBDevice;   /* 0x005e4e28 */
extern GUID IID_IDirect3DHALDevice;   /* 0x005e4e38 */
extern GUID IID_IDirect3DTexture2;   /* 0x005e4eb8 */
extern GUID IID_IDirectInputDevice2A;   /* 0x005e5818 */
extern GUID IID_IDirectInputDevice2W;   /* 0x005e5828 */
extern GUID IID_IDirectInputEffect;   /* 0x005e5838 */
extern GUID GUID_XAxis;   /* 0x005e5848 */
extern GUID GUID_YAxis;   /* 0x005e5858 */
extern GUID GUID_ZAxis;   /* 0x005e5868 */
extern GUID GUID_RxAxis;   /* 0x005e5878 */
extern GUID GUID_RyAxis;   /* 0x005e5888 */
extern GUID GUID_RzAxis;   /* 0x005e5898 */
extern GUID GUID_Slider;   /* 0x005e58a8 */
extern GUID GUID_Button;   /* 0x005e58b8 */
extern GUID GUID_Key;   /* 0x005e58c8 */
extern GUID GUID_POV;   /* 0x005e58d8 */
extern GUID GUID_Unknown;   /* 0x005e58e8 */
extern GUID GUID_SysMouse;   /* 0x005e58f8 */
extern GUID GUID_SysKeyboard;   /* 0x005e5908 */
extern GUID GUID_Joystick;   /* 0x005e5918 */
extern GUID GUID_ConstantForce;   /* 0x005e5928 */
extern GUID GUID_RampForce;   /* 0x005e5938 */
extern GUID GUID_Square;   /* 0x005e5948 */
extern GUID GUID_Sine;   /* 0x005e5958 */
extern GUID IID_IDirectSoundNotify;   /* 0x005e5cf8 */
extern int PlayerTargetChance[4];   /* 0x005e8030 */
extern int PlayerFireConeChance[4];   /* 0x005e8040 */
extern AI_PROBE_GROUP ProbeGroups[8];   /* 0x005e8050 */
extern level_script level_scripts[20];   /* 0x005e8738 */
extern hal_vec3 awing_shot_scale;   /* 0x005e8988 */
extern trail_loc awing_trail_locs[6];   /* 0x005e8998 */
extern trail_desc awing_trail_desc;   /* 0x005e89f8 */
extern ushort awing_target_groups[5];   /* 0x005e8a00 */
extern hal_vec3 awing_cockpit_gun_offsets[2];   /* 0x005e8a10 */
extern hal_vec3 awing_neg_y_axis;   /* 0x005e8a28 */
extern hal_vec3 awing_x_axis;   /* 0x005e8a38 */
extern hal_vec3 cockpit_view_offsets[9];   /* 0x005e8cd8 */
extern char *cockpit_models[10];   /* 0x005e8d48 */
extern float cockpit_scales[9];   /* 0x005e8d70 */
extern COCKPIT_LOOK_LIMIT cockpit_look_limits[9];   /* 0x005e8d98 */
extern float cockpit_near_clips[9];   /* 0x005e8e08 */
extern float cockpit_far_clips[9];   /* 0x005e8e30 */
extern float cockpit_near_clip;   /* 0x005e8e54 = 0.1171875f in .data */
extern float cockpit_far_clip;   /* 0x005e8e58 = 93.75f in .data */
extern float cockpit_blink_times[3][4];   /* 0x005e8e60 */
extern COCKPIT_LAMP cockpit_xwing_lamps[7];   /* 0x005e8e90 */
extern COCKPIT_LAMP cockpit_ywing_lamps[7];   /* 0x005e8ec8 */
extern COCKPIT_LAMP cockpit_awing_lamps[7];   /* 0x005e8f00 */
extern COCKPIT_LAMP cockpit_vwing_lamps[7];   /* 0x005e8f38 */
extern COCKPIT_LAMP cockpit_snowspeeder_lamps[6];   /* 0x005e8f70 */
extern COCKPIT_LAMP cockpit_falcon_lamps[6];   /* 0x005e8fa0 */
extern COCKPIT_LAMP cockpit_tieinter_lamps[6];   /* 0x005e8fd0 */
extern COCKPIT_LAMP cockpit_t16_lamps[7];   /* 0x005e9000 */
extern COCKPIT_LAMP cockpit_koelsch_lamps[7];   /* 0x005e9038 */
extern hal_rgba cockpit_lamp_color_w;   /* 0x005e9070 */
extern hal_rgba cockpit_lamp_color_g;   /* 0x005e9074 */
extern hal_rgba cockpit_lamp_color_r;   /* 0x005e9078 */
extern COCKPIT_LAMP *cockpit_lamps[9];   /* 0x005e9080 */
extern int craft_damage_speech_ids[6];   /* 0x005e9350 */
extern int craft_damage_speech_ids_level15[6];   /* 0x005e9368 */
extern int craft_last_speech;   /* 0x005e9380 */
extern bool craft_warn_health;   /* 0x005e9384 */
extern ENGINE_SOUND_TYPE craft_engine_sounds[18];   /* 0x005e9420 */
extern float craft_fx_lod_dists[4];   /* 0x005e95d0 */
extern hal_vec3 axis_y;   /* 0x005e9700 */
extern ushort collide_group_indices[2];   /* 0x005e970c */
extern char *collide_point_names[5];   /* 0x005e9710 */
extern char *falcon_point_names[2];   /* 0x005e9740 */
extern hal_vec3 falcon_shot_scale;   /* 0x005e9748 */
extern hal_vec3 interceptor_shot_scale;   /* 0x005e9938 */
extern hal_vec3 interceptor_cockpit_gun_offsets[4];   /* 0x005e9948 */
extern hal_vec3 naboo_shot_scale;   /* 0x005e9a18 */
extern trail_loc naboo_trail_locs[4];   /* 0x005e9a28 */
extern trail_desc naboo_trail_desc;   /* 0x005e9a68 */
extern hal_vec3 naboo_cockpit_gun_offsets[2];   /* 0x005e9a70 */
extern ushort throttle_craft_type;   /* 0x005e9bc4 */
extern bool throttle_spring_update;   /* 0x005e9bc8 */
extern hal_vec3 speeder_shot_scale;   /* 0x005e9bd0 */
extern hal_vec3 speeder_cockpit_gun_offsets[2];   /* 0x005e9be0 */
extern trail_loc t16_trail_locs[4];   /* 0x005e9de8 */
extern trail_desc t16_trail_desc;   /* 0x005e9e28 */
extern hal_vec3 t16_shot_scale;   /* 0x005e9e30 */
extern hal_vec3 tc_y_axis;   /* 0x005e9ed0 */
extern hal_rgba trails_speed_color;   /* 0x005e9f78 */
extern hal_rgba trails_mode1_colors[4];   /* 0x005e9f80 */
extern hal_rgba trails_mode2_colors[4];   /* 0x005e9f90 */
extern trail_length_desc trails_length_descs[9];   /* 0x005e9fa0 */
extern hal_vec3 trails_y_axis;   /* 0x005ea0e8 */
extern hal_vec3 vwing_shot_scale;   /* 0x005ea1a0 */
extern trail_loc vwing_trail_locs[4];   /* 0x005ea1b0 */
extern trail_desc vwing_trail_desc;   /* 0x005ea1f0 */
extern hal_vec3 vwing_cockpit_gun_offsets[2];   /* 0x005ea1f8 */
extern byte weapons2_lock_marker_centers[5][2];   /* 0x005ea350 */
extern float weapons2_lock_marker_offsets[5][2];   /* 0x005ea360 */
extern char *overlay_names[10];   /* 0x005ea388 */
extern float weapons2_missile_speed[2];   /* 0x005ea3b0 */
extern float weapons2_missile_power[2];   /* 0x005ea3b8 */
extern float weapons2_torpedo_speed[2];   /* 0x005ea3c0 */
extern float weapons2_torpedo_power[2];   /* 0x005ea3c8 */
extern float weapons2_homing_missile_max_speed[2];   /* 0x005ea3d0 */
extern float weapons2_homing_missile_turn_rate[2];   /* 0x005ea3d8 */
extern float weapons2_homing_missile_power[2];   /* 0x005ea3e0 */
extern float weapons2_homing_torpedo_max_speed[2];   /* 0x005ea3e8 */
extern float weapons2_homing_torpedo_turn_rate[2];   /* 0x005ea3f0 */
extern float weapons2_homing_torpedo_power[2];   /* 0x005ea3f8 */
extern float weapons2_cluster_missile_speed[2];   /* 0x005ea400 */
extern float weapons2_cluster_missile_power[2];   /* 0x005ea408 */
extern float weapons2_bomb_power[2];   /* 0x005ea410 */
extern ushort weapons2_lock_groups[5];   /* 0x005ea418 */
extern hal_vec3 weapons2_missile_shot_scale;   /* 0x005ea428 */
extern hal_vec3 weapons2_cockpit_scnd_offset;   /* 0x005ea438 */
extern hal_vec3 xwing_shot_scale;   /* 0x005ea538 */
extern trail_loc xwing_trail_locs[8];   /* 0x005ea548 */
extern trail_desc xwing_trail_desc;   /* 0x005ea5c8 */
extern hal_vec3 xwing_cockpit_gun_offsets[4];   /* 0x005ea5d0 */
extern hal_vec3 ywing_shot_scale;   /* 0x005ea760 */
extern trail_loc ywing_trail_locs[2];   /* 0x005ea770 */
extern trail_desc ywing_trail_desc;   /* 0x005ea790 */
extern hal_vec3 ywing_cockpit_gun_offsets[2];   /* 0x005ea798 */
extern hal_vec3 ywing_x_axis;   /* 0x005ea7b0 */
extern hal_vec3 ywing_cockpit_scnd_offset;   /* 0x005ea7c0 */
extern char backdrop_box_tex_name[6];   /* 0x005eaebc */
extern undefined4 DAT_005eb13c;   /* 0x005eb13c */
extern undefined2 DAT_005eb140;   /* 0x005eb140 */
extern undefined4 DAT_005eb14c;   /* 0x005eb14c */
extern undefined2 DAT_005eb150;   /* 0x005eb150 */
extern uint cheats_code_crcs[35];   /* 0x005eb300 */
extern byte cheats_saved_list[6];   /* 0x005eb390 */
extern char *CreditsScript;   /* 0x005eb3dc */
extern char *cut_kind_names[3];   /* 0x005ecd08 */
extern int cut_song_fade;   /* 0x005ecd14 */
extern hal_vec3 cut_rank_colors[3];   /* 0x005ecd18 */
extern ushort cut_sfx_ids[104];   /* 0x005ecd40 */
extern cutscene_song cut_songs[94];   /* 0x005ece10 */
extern cutscene_type CUT_TypeData[32];   /* 0x005ecf88 */
extern cutscene_shadow_desc CUT_ShadowData[32];   /* 0x005edb08 */
extern ushort cut_level_tiles[20];   /* 0x005edf68 */
extern char cut_box_tex_name[6];   /* 0x005ee7fc */
extern char *fonts_fx_names[6];   /* 0x005eea40 */
extern char fonts_fx_widths[6];   /* 0x005eea58 */
extern layer_pos fonts_fx_offsets[6];   /* 0x005eea60 */
extern fonts_font fonts_font0_italic35;   /* 0x005eeab0 */
extern fonts_font fonts_font5_italic35;   /* 0x005eebb8 */
extern fonts_font fonts_font1_normal10;   /* 0x005eecf8 */
extern fonts_font fonts_font6_normal10;   /* 0x005eee00 */
extern fonts_font fonts_font2_normal11;   /* 0x005eef40 */
extern fonts_font fonts_font7_normal11;   /* 0x005ef048 */
extern fonts_font fonts_font3_starwars50;   /* 0x005ef1b8 */
extern fonts_font fonts_font4_subtitle8;   /* 0x005ef2f8 */
extern fonts_font fonts_font10_subtitle12;   /* 0x005ef438 */
extern fonts_font fonts_font11_subtitle20;   /* 0x005ef578 */
extern fonts_font fonts_font8_hatten13;   /* 0x005ef6b8 */
extern fonts_font fonts_font9_credits;   /* 0x005ef818 */
extern fonts_font *fonts_table[12];   /* 0x005ef920 */
extern char fonts_tex_name[4];   /* 0x005efd0c */
extern char fonts_fx_tex_name[4];   /* 0x005f0078 */
extern int load_save_unread_int;   /* 0x005f0c98 */
extern char *default_highscore_names[10];   /* 0x005f0ca0 */
extern main_frontend_screen_config main_frontend_screen_configs[16];   /* 0x005f0f40 */
extern uchar main_frontend_demo_levels[6];   /* 0x005f1020 */
extern hal_view main_frontend_choose_view;   /* 0x005f1028 */
extern hal_vec3 math_utility_box_corners[8];   /* 0x005f1220 */
extern byte math_utility_box_edges[12][2];   /* 0x005f1280 */
extern uint joy_button_map[16];   /* 0x005f13d0 */
extern BYTE crawl_text_ids[4];   /* 0x005f1498 */
extern BYTE fly_obj_counts[4];   /* 0x005f149c */
extern char *fly_obj_names[4][4];   /* 0x005f14a0 */
extern char *fly_obj_files[4][4];   /* 0x005f14e0 */
extern hal_rgba scroller_crawl_color;   /* 0x005f1520 */
extern float fly_obj_lod_dists[3];   /* 0x005f1528 */
extern float hangar_lod_dist;   /* 0x005f1a40 = 1e+02f in .data */
extern float hangar_sway;   /* 0x005f1a44 = 0.5f in .data */
extern hal_vec3 hangar_cam_pos;   /* 0x005f1a48 */
extern uchar hangar_slot_craft[9];   /* 0x005f1a58 */
extern uchar hangar_pos_slot[8];   /* 0x005f1a68 */
extern uchar hangar_pos_craft[8];   /* 0x005f1a70 */
extern float hangar_pos_eye_t[8];   /* 0x005f1a78 */
extern float hangar_pos_look_t[8];   /* 0x005f1a98 */
extern float hangar_slot_turn_rate[8];   /* 0x005f1ab8 */
extern SND_CROSSFADE hangar_crossfade;   /* 0x005f1ad8 */
extern hal_vec3 hangar_listener_up;   /* 0x005f1b00 */
extern hal_vec3 hangar_listener_dir;   /* 0x005f1b10 */
extern ushort hangar_speech_slot2[4];   /* 0x005f1b20 */
extern ushort hangar_speech_slot4[5];   /* 0x005f1b28 */
extern ushort hangar_speech_slot1[3];   /* 0x005f1b38 */
extern ushort hangar_speech_slot3[4];   /* 0x005f1b40 */
extern ushort hangar_speech_slot0[3];   /* 0x005f1b48 */
extern ushort hangar_speech_slot5[4];   /* 0x005f1b50 */
extern ushort hangar_speech_slot6[4];   /* 0x005f1b58 */
extern ushort hangar_speech_slot7[1];   /* 0x005f1b60 */
extern ushort *hangar_slot_speech[8];   /* 0x005f1b68 */
extern uchar hangar_shadow_slot[8];   /* 0x005f1b88 */
extern uchar hangar_slot_shadow_mat[9];   /* 0x005f1b90 */
extern hal_vec3 hangar_shadow_size[8];   /* 0x005f1ba0 */
extern BYTE hangar_title_color[4];   /* 0x005f1c00 */
extern BYTE hangar_text_color[4];   /* 0x005f1c04 */
extern BYTE hangar_shadow_color[4];   /* 0x005f1c08 */
extern char *hangar_level_names[20];   /* 0x005f1c10 */
extern uchar hangar_level_side[20];   /* 0x005f1c60 */
extern float hangar_level_planet_scale[20];   /* 0x005f1c78 */
extern hal_quad hangar_shadow_quads[4];   /* 0x005f1cc8 */
extern BYTE select_level_prompt_color[4];   /* 0x005f24d0 */
extern BYTE select_level_text_color[4];   /* 0x005f24d4 */
extern BYTE select_level_green_color[4];   /* 0x005f24d8 */
extern BYTE select_level_craft_locked_color[4];   /* 0x005f24dc */
extern uint select_level_glow_voice;   /* 0x005f24e0 */
extern float select_level_ship_scale_x[9];   /* 0x005f24e8 */
extern float select_level_ship_scale_y[9];   /* 0x005f2510 */
extern layer_pos select_level_icon_layouts[8][8];   /* 0x005f2538 */
extern uchar BlackColor[4];   /* 0x005f29b8 */
extern uchar OffWhiteColor[4];   /* 0x005f29bc */
extern uchar WhiteColor[4];   /* 0x005f29c0 */
extern uchar GoldColor[4];   /* 0x005f29c4 */
extern uchar DarkGoldColor[4];   /* 0x005f29c8 */
extern uchar LightBlueColor[4];   /* 0x005f29cc */
extern uchar BlueColor[4];   /* 0x005f29d0 */
extern uchar GreenColor[4];   /* 0x005f29d4 */
extern uchar LightRedColor[4];   /* 0x005f29d8 */
extern uchar AmberColor[4];   /* 0x005f29dc */
extern uchar TranslucentBlueColor[4];   /* 0x005f29e0 */
extern title_bio Bios[6];   /* 0x005f29e8 */
extern title_option OptionToggles[7];   /* 0x005f2ac0 */
extern ushort LanguageTexts[5];   /* 0x005f2b18 */
extern ushort SpeechSampleList[2];   /* 0x005f2b24 */
extern ushort *ControlSetMasks[4];   /* 0x005f2b28 */
extern char *LetterChars;   /* 0x005f2d00 */
extern hal_light LettersLight;   /* 0x005f2d08 */
extern hal_light LogoLights[2];   /* 0x005f2d60 */
extern short SpeechSamples[4];   /* 0x005f2e10 */
extern hal_light MedalLights[2];   /* 0x005f2e18 */
extern ushort TallyModeText[4];   /* 0x005f2ec8 */
extern char *LegalText[2][10];   /* 0x005f2ed0 */
extern title_song Songs[62];   /* 0x005f2f28 */
extern title_song_group SongGroups[94];   /* 0x005f3118 */
extern title_show_craft ShowCrafts[18];   /* 0x005f3290 */
extern char PasscodeText[9];   /* 0x005f4014 */
extern char SongNameText[30];   /* 0x005f4030 */
extern audio_song_name song_names[97];   /* 0x005f4e50 */
extern int viewport_rects[1][4];   /* 0x005f5640 */
extern camera_desc awing_cameras[16];   /* 0x005f5650 */
extern camera_desc falcon_cameras[16];   /* 0x005f5a10 */
extern camera_desc interceptor_cameras[16];   /* 0x005f5dd0 */
extern camera_desc speeder_cameras[16];   /* 0x005f6190 */
extern camera_desc t16_cameras[16];   /* 0x005f6550 */
extern camera_desc xwing_cameras[16];   /* 0x005f6910 */
extern camera_desc ywing_cameras[16];   /* 0x005f6cd0 */
extern camera_desc vwing_cameras[16];   /* 0x005f7090 */
extern camera_desc naboo_cameras[16];   /* 0x005f7450 */
extern camera_desc *craft_camera_tables[9];   /* 0x005f7810 */
extern char *cable_cam_name;   /* 0x005f7834 */
extern ushort cable_cam_target;   /* 0x005f7838 */
extern bool joystick_enabled;   /* 0x005f7fc8 */
extern bool mouse_enabled;   /* 0x005f7fcc */
extern bool keyboard_enabled;   /* 0x005f7fd0 */
extern bool joystick_flip[3];   /* 0x005f7fd4 */
extern bool mouse_flip[3];   /* 0x005f7fd8 */
extern int mouse_sensitivity[3];   /* 0x005f7fe0 */
extern ushort *control_sets[4];   /* 0x005f7ff0 */
extern char *demo_names[6];   /* 0x005f8048 */
extern ushort exclusive_keyfns[16][2];   /* 0x005f8060 */
extern hal_matrix identity_matrix;   /* 0x005f8468 */
extern int main_frontend_level_crafts[19];   /* 0x005f8498 */
extern game_loop_request game_loop_requests[10];   /* 0x005f8620 */
extern char *player_craft_names[10];   /* 0x005f8670 */
extern message_handler_fn player_craft_handlers[9];   /* 0x005f8698 */
extern int lod_switch_level;   /* 0x005f8870 */
extern bool idf_enabled;   /* 0x005f8874 */
extern bool legal_screen_enabled;   /* 0x005f8878 */
extern bool crap_enabled;   /* 0x005f887c */
extern int opkg_type;   /* 0x005f8880 */
extern int sound_level;   /* 0x005f8884 */
extern int sound_frequency_level;   /* 0x005f8888 */
extern int selected_device;   /* 0x005f888c */
extern bool vdevice_registry_pending;   /* 0x005f8890 */
extern boot_config game_boot_config;   /* 0x005f8898 */
extern level_param level_params[20];   /* 0x005f8ea8 */
extern float lod_dists[4];   /* 0x005f9570 */
extern float view_dist_lo;   /* 0x005f9928 = 16.0f in .data */
extern float view_dist_hi;   /* 0x005f992c = 24.0f in .data */
extern gsys_keystate *snap_keys;   /* 0x005f9930 */
extern gsys_keystate *debug_keys;   /* 0x005f9934 */
extern uchar aspect_dirty;   /* 0x005f9938 */
extern float detail_presets[6][6];   /* 0x005f9940 */
extern int detail_level;   /* 0x005f99d0 */
extern float radar_near_radius;   /* 0x005f9a30 = 0.25f in .data */
extern byte radar_blip_groups[17];   /* 0x005f9a38 */
extern byte radar_palette[16][3];   /* 0x005f9a50 */
extern byte radar_palette_reversed[16][3];   /* 0x005f9a80 */
extern float rsmath_lod_dists[4];   /* 0x005f9b18 */
extern camera_desc rsmath_cameras[16];   /* 0x005f9b40 */
extern char *score_craft_overlays[10];   /* 0x005fa190 */
extern char *score_missile_names[4];   /* 0x005fa1b8 */
extern hal_rgba score_missile_level_colors[3];   /* 0x005fa1c8 */
extern hal_rgba score_missile_colors[3];   /* 0x005fa1d8 */
extern hal_rgba score_health_ramp[6][2];   /* 0x005fa1e8 */
extern byte score_objective_texts[20][4];   /* 0x005fa218 */
extern byte score_objective_speech[21][4];   /* 0x005fa268 */
extern score_menu_item score_pause_page0[14];   /* 0x005fa2c0 */
extern score_menu_item score_pause_page1[11];   /* 0x005fa330 */
extern score_menu_item score_pause_page2[21];   /* 0x005fa388 */
extern score_menu_item score_pause_page3[9];   /* 0x005fa430 */
extern score_menu_item score_pause_page4[9];   /* 0x005fa478 */
extern hal_light score_logo_lights[2];   /* 0x005fa4c0 */
extern char *sfx_shock_models[4];   /* 0x005fa808 */
extern ushort sfx_glow_blink_rates[19][4];   /* 0x005fa818 */
extern hal_rgba sfx_glow_colors[20];   /* 0x005fa8b0 */
extern float sfx_glow_sizes[20];   /* 0x005fa900 */
extern float sfx_glow_offsets[20];   /* 0x005fa950 */
extern SFX_MODEL_FLAGS sfx_model_flags[41];   /* 0x005fa9a0 */
extern hal_rgba sfx_wake_rgba;   /* 0x005faed4 */
extern hal_quad shadows_face_template[4];   /* 0x005fb2b8 */
extern ushort control_set_1[34];   /* 0x005fb3b0 */
extern ushort control_set_2[34];   /* 0x005fb3f8 */
extern ushort control_set_0[34];   /* 0x005fb440 */
extern ushort control_set_3[34];   /* 0x005fb488 */
extern songmgr_song_info sm_Songs[50];   /* 0x005fb4d0 */
extern uchar sm_LevelSongIds[24];   /* 0x005fb600 */
extern ushort sm_JingleSongIds[8];   /* 0x005fb618 */
extern short SpeechTextIndex[756];   /* 0x005fbd10 */
extern char *SpeechPackageNames[1];   /* 0x005fc2f8 */
extern float atat_lod_dists;   /* 0x005fc6a0 = 22.0f in .data */
extern float atat_stopped_lod_dists;   /* 0x005fc6a4 = 22.0f in .data */
extern hal_vec3 atat_forward;   /* 0x005fc6a8 */
extern hal_vec3 atat_shot_scale;   /* 0x005fc6b8 */
extern float atat_step_times[9];   /* 0x005fc6c8 */
extern char atat_step_sounds[8];   /* 0x005fc6f0 */
extern char *atat_point_names[9];   /* 0x005fc6f8 */
extern float atpt_lod_dists[4];   /* 0x005fccb0 */
extern hal_vec3 atpt_forward;   /* 0x005fccc0 */
extern hal_vec3 atpt_shot_scale;   /* 0x005fccd0 */
extern float atpt_step_times_0[5];   /* 0x005fcce0 */
extern char atpt_step_sounds_0[4];   /* 0x005fccf4 */
extern float atpt_step_times_1[4];   /* 0x005fccf8 */
extern char atpt_step_sounds_1[3];   /* 0x005fcd08 */
extern float atpt_step_times_2[2];   /* 0x005fcd10 */
extern float atst_lod_dists[3];   /* 0x005fd248 */
extern hal_vec3 atst_forward;   /* 0x005fd258 */
extern hal_vec3 atst_shot_scale;   /* 0x005fd268 */
extern float atst_step_times_0[5];   /* 0x005fd278 */
extern char atst_step_sounds_0[4];   /* 0x005fd28c */
extern float atst_step_times_1[2];   /* 0x005fd290 */
extern char atst_step_sounds_1[1];   /* 0x005fd298 */
extern float atst_step_times_2[4];   /* 0x005fd2a0 */
extern char atst_step_sounds_2[3];   /* 0x005fd2b0 */
extern float attackcraft_lod_dists_2[2];   /* 0x005fd838 */
extern float attackcraft_lod_dists_3[2];   /* 0x005fd840 */
extern hal_vec3 attackcraft_forward;   /* 0x005fd848 */
extern ACRAFT_SHOT_TYPE attackcraft_shot_types[2];   /* 0x005fd858 */
extern ACRAFT_GUN_TYPE attackcraft_gun_types[2];   /* 0x005fd898 */
extern float convoy_lod_dists[2];   /* 0x005fdb30 */
extern hal_vec3 convoy_forward;   /* 0x005fdb38 */
extern CONVOY_SHADOW_TYPE convoy_shadow_types[3];   /* 0x005fdb48 */
extern CONVOY_SHOT_TYPE convoy_shot_types[4];   /* 0x005fdba0 */
extern CONVOY_GUNS convoy_guns[3];   /* 0x005fdbe0 */
extern GENV_SHADOW_TYPE genericvehicle_shadow_types[5];   /* 0x005fe000 */
extern hal_vec3 gunturret_forward;   /* 0x005fe1d8 */
extern hal_vec3 gunturret_shot_scale;   /* 0x005fe1e8 */
extern float gunturret_gun_heights[5];   /* 0x005fe1f8 */
extern float gunturret_pitch_limits[5][2];   /* 0x005fe210 */
extern float probedroid_lod_dists;   /* 0x005fe98c = 5.4f in .data */
extern hal_vec3 radardish_forward;   /* 0x005fea28 */
extern float shield_hit_min_dot;   /* 0x005febf4 = 6e+04f in .data */
extern uchar shield_hit_col_red[4];   /* 0x005febf8 */
extern uchar shield_hit_col_green[4];   /* 0x005febfc */
extern hal_vec3 shuttle_imp_shot_scale;   /* 0x005feda8 */
extern hal_vec3 shuttle_shot_scale;   /* 0x005fedb8 */
extern hal_vec3 shuttle_missile_shot_scale;   /* 0x005fedc8 */
extern float shuttle_lod_dists[2];   /* 0x005fedd8 */
extern hal_vec3 stormtrooper_forward;   /* 0x005ff2c8 */
extern hal_vec3 stormtrooper_shot_scale;   /* 0x005ff2d8 */
extern float tankdroid_lod_dists;   /* 0x005ff4a0 = 12.0f in .data */
extern hal_vec3 tankdroid_forward;   /* 0x005ff4a8 */
extern hal_vec3 tankdroid_gun0_shot_scale;   /* 0x005ff4b8 */
extern hal_vec3 tankdroid_gun1_shot_scale;   /* 0x005ff4c8 */
extern float tie_fighter_lod_dists[2];   /* 0x005ff7a0 */
extern hal_vec3 tie_fighter_shot_scale;   /* 0x005ff7a8 */
extern float train_lod_dists[2];   /* 0x005ff908 */
extern hal_vec3 train_forward;   /* 0x005ff910 */
extern TRAIN_SHADOW_TYPE train_shadow_types[5];   /* 0x005ff920 */
extern TRAIN_SHOT_TYPE train_shot_types[5];   /* 0x005ff9b0 */
extern TRAIN_GUN_TYPE train_gun_types[5];   /* 0x005ffaa0 */
extern hal_vec3 wingmen_shot_scales[8];   /* 0x00600288 */
extern float wingmen_shot_speeds[8];   /* 0x006002e8 */
extern hal_vec3 worlddevastator_forward;   /* 0x00600498 */
extern WDEV_GUN_TYPE worlddevastator_gun_types[5];   /* 0x006004a8 */
extern float worldobjects_walker_color_scale[3];   /* 0x00600cc0 */
extern byte wpn_light_first_colors[15];   /* 0x00601cd0 */
extern char *wpn_model_names[15];   /* 0x00601ce0 */
extern float wpn_laser_lod_dists[2];   /* 0x00601d20 */
extern float wpn_player_laser_lod_dists[2];   /* 0x00601d28 */
extern hal_vec3 wpn_light_axis;   /* 0x00601d30 */
extern float wpn_missile_lod_dist;   /* 0x00601fb0 = 2.0f in .data */
extern hal_vec3 wpn_missile_split_scale;   /* 0x00601fb8 */
extern hal_vec3s sky_cloud_vertices[4];   /* 0x00602210 */
extern float sky_cloud_tilts[4];   /* 0x00602230 */
extern float world_lod_dists_default[6];   /* 0x006026f8 */
extern float world_view_dist;   /* 0x00602710 = 14.5f in .data */
extern float world_view_corner_dist;   /* 0x00602714 = 16.0f in .data */
extern bool PlayerSaved;   /* 0x00602ccc */
extern char *PlayerFileFormat;   /* 0x00602cd0 */
extern char *BackupFileFormat;   /* 0x00602cd4 */
extern char *PlayerDirectory;   /* 0x00602cd8 */
extern char *BackupDirectory;   /* 0x00602cdc */
extern char *HighScoresFile;   /* 0x00602ce0 */
extern clami_constant ScriptTextConstants[69];   /* 0x00602ce8 */
extern clami_constant ScriptConstants[122];   /* 0x00602f10 */
extern ushort ControlDefaultsJoystick[34];   /* 0x006032e0 */
extern ushort ControlDefaultsMouse[34];   /* 0x00603328 */
extern ushort ControlDefaultsKeyboard1[34];   /* 0x00603370 */
extern ushort ControlDefaultsKeyboard2[34];   /* 0x006033b8 */
extern ushort ControlDefaultsKeyboard3[34];   /* 0x00603400 */
extern ushort ControlAxisDefaultsJoystick[5];   /* 0x00603450 */
extern ushort ControlAxisDefaultsMouse[5];   /* 0x00603460 */
extern ushort ControlMiscDefaultsJoystick[6];   /* 0x00603470 */
extern ushort ControlMiscDefaultsMouse[6];   /* 0x00603480 */
extern ushort *ControlDefaults[5];   /* 0x00603490 */
extern ushort *ControlAxisDefaults[5];   /* 0x006034a8 */
extern ushort *ControlMiscDefaults[5];   /* 0x006034c0 */
extern int AudioDefaults[5];   /* 0x006034d8 */
extern int VideoDefaults[5];   /* 0x006034f0 */
extern int GeneralDefaults[5];   /* 0x00603508 */
extern ResModeInfo ResModes[10];   /* 0x00603520 */
extern bool PlayerFilesNeedRead;   /* 0x00603598 */
extern bool VDeviceNeedsRead;   /* 0x0060359c */
extern ushort Next_N64;   /* 0x00605464 */
extern bool FirstFettStartup;   /* 0x00605468 */
extern ExplanationLine ExplanationLines[154];   /* 0x006056e8 */
extern int ExplanationLineEnabled;   /* 0x00608d8c */
extern LecShare_ModuleInterface game_lecmodule_interface;   /* 0x00608d90 */
extern game_services game_interface;   /* 0x00608da0 */
extern char *pc_cifr_effect_names[20];   /* 0x00608f58 */
extern int pc_cifr_name_index_last[6];   /* 0x00608fa8 */
extern int pc_cifr_axis_limits[9][8];   /* 0x00608fc0 */
extern byte pc_cifr_loaded_craft;   /* 0x006090e0 */
extern float pc_cifr_axis_clamp[8];   /* 0x006090e4 */
extern BYTE lv2_cutscene_flags[4];   /* 0x00609270 */
extern bool video_sprites_poll;   /* 0x00609a10 */
extern LecShare_ModuleInterface rogue_video_lecmodule_interface;   /* 0x00609a40 */
extern video_services rogue_video_interface;   /* 0x00609a50 */
extern sprite_services rogue_video_sprite_interface;   /* 0x00609a80 */
extern int video_mode;   /* 0x00609a9c */
extern int INT_00609aa0;   /* 0x00609aa0 */
extern int video_gamma;   /* 0x00609aa4 */
extern LecShare_ModuleInterface rogue_joystick_lecmodule_interface;   /* 0x00609e38 */
extern joystick_services rogue_joystick_interface;   /* 0x00609e48 */
extern LecShare_ModuleInterface rogue_keyboard_lecmodule_interface;   /* 0x00609eb8 */
extern keyboard_services rogue_keyboard_interface;   /* 0x00609ec8 */
extern rogue_keyboard_key rogue_keyboard_keys[118];   /* 0x00609ed8 */
extern uint rogue_mouse_palette[256];   /* 0x0060aad0 */
extern LecShare_ModuleInterface rogue_mouse_lecmodule_interface;   /* 0x0060aed0 */
extern mouse_services rogue_mouse_interface;   /* 0x0060aee0 */
extern int INT_0060af00;   /* 0x0060af00 */
extern int INT_0060af04;   /* 0x0060af04 */
extern int rogue_mouse_screen_width;   /* 0x0060af08 */
extern int rogue_mouse_screen_height;   /* 0x0060af0c */
extern int rogue_mouse_width;   /* 0x0060af10 */
extern int rogue_mouse_height;   /* 0x0060af14 */
extern int rogue_mouse_clamped_width;   /* 0x0060af18 */
extern int rogue_mouse_clamped_height;   /* 0x0060af1c */
extern uint rogue_mouse_pointer_width;   /* 0x0060af20 */
extern uint rogue_mouse_pointer_height;   /* 0x0060af24 */
extern byte rogue_mouse_shape_pixels[3][256];   /* 0x0060af28 */
extern int rogue_mouse_shape_width[3];   /* 0x0060b228 */
extern int rogue_mouse_shape_height[3];   /* 0x0060b238 */
extern int rogue_mouse_shape_hot_x[3];   /* 0x0060b248 */
extern int rogue_mouse_shape_hot_y[3];   /* 0x0060b258 */
extern LecShare_ModuleInterface rogue_memory_lecmodule_interface;   /* 0x0060b370 */
extern memory_services rogue_memory_interface;   /* 0x0060b380 */
extern memory_services rogue_memory_debug_interface;   /* 0x0060b390 */
extern clami_native rogue_script_natives[131];   /* 0x0060b470 */
extern clami_constant rogue_script_constant_table[89];   /* 0x0060c0b8 */
extern LecShare_Subscription fett_lecshare_subscriptions[25];   /* 0x0060d320 */
extern LecShare_ModuleEntry fett_lecshare_modules[52];   /* 0x0060d450 */
extern byte CDCheckEnabled;   /* 0x0060db0c */
extern int FirstInitialize;   /* 0x0060db10 */
extern int LastInputFrame;   /* 0x0060db14 */
extern int ViewHistoryIndex;   /* 0x0060db18 */
extern int ViewHistoryForwardLimit;   /* 0x0060db1c */
extern int ViewHistoryNewest;   /* 0x0060db20 */
extern int MouseOrKeyboardUsed;   /* 0x0060db24 */
extern char *obj_RolloverTypeChoices[2];   /* 0x0060e060 */
extern gui_form_item obj_ObjectSoundsItems[4];   /* 0x0060e068 */
extern gui_form_desc obj_ObjectSoundsForm;   /* 0x0060e1d8 */
extern LecShare_ModuleInterface obj_LecModuleInterface;   /* 0x0060e298 */
extern gui_file_filter obj_LinkViewFilter;   /* 0x0060e2a8 */
extern int obj_LastMouseX;   /* 0x0060e300 */
extern int obj_LastMouseY;   /* 0x0060e304 */
extern LecShare_ModuleInterface swe_link_lecmodule_interface;   /* 0x0060e8d8 */
extern debug_services swe_link_debug_interface;   /* 0x0060e8e8 */
extern int swe_link_underline_x;   /* 0x0060e8f4 */
extern int swe_link_underline_y;   /* 0x0060e8f8 */
extern LecShare_ModuleInterface swe_debug_lecmodule_interface;   /* 0x0060ec48 */
extern LecShare_ModuleInterface swe_anim_lecmodule_interface;   /* 0x0060ed58 */
extern scrobject_services swe_anim_interface;   /* 0x0060ed68 */
extern gui_file_filter swe_anim_import_filter;   /* 0x0060edb8 */
extern int swe_anim_blit_skip;   /* 0x0060ee10 */
extern char *swe_scroll_bar_type_choices[3];   /* 0x0060f100 */
extern char *swe_scroll_mode_choices[3];   /* 0x0060f110 */
extern char *swe_scroll_style_choices[4];   /* 0x0060f120 */
extern char *swe_scroll_pointer_choices[5];   /* 0x0060f130 */
extern char *swe_scroll_hotspot_choices[3];   /* 0x0060f148 */
extern char *swe_scroll_justify_scroll_choices[3];   /* 0x0060f158 */
extern gui_form_item swe_scroll_properties_items[27];   /* 0x0060f168 */
extern gui_form_desc swe_scroll_properties_form;   /* 0x0060fb20 */
extern gui_form_item swe_scroll_appearance_items[20];   /* 0x0060fb50 */
extern gui_form_desc swe_scroll_appearance_form;   /* 0x00610280 */
extern gui_form_item swe_scroll_animation_items[12];   /* 0x006102b0 */
extern gui_form_desc swe_scroll_animation_form;   /* 0x00610700 */
extern LecShare_ModuleInterface swe_scroll_lecmodule_interface;   /* 0x00610bc8 */
extern scrobject_services swe_scroll_interface;   /* 0x00610bd8 */
extern char *swe_map_style_choices[4];   /* 0x00610ed8 */
extern char *swe_mapnode_justify_text_choices[3];   /* 0x00610ee8 */
extern gui_form_item swe_mapnode_properties_items[22];   /* 0x00610ef8 */
extern gui_form_desc swe_mapnode_properties_form;   /* 0x006116e0 */
extern gui_form_item swe_map_properties_items[43];   /* 0x00611710 */
extern gui_form_desc swe_map_properties_form;   /* 0x00612688 */
extern gui_form_item swe_map_animation_items[12];   /* 0x006126b8 */
extern gui_form_desc swe_map_animation_form;   /* 0x00612b08 */
extern LecShare_ModuleInterface swe_mapnode_lecmodule_interface;   /* 0x00612fd0 */
extern scrobject_services swe_mapnode_node_interface;   /* 0x00612fe0 */
extern scrobject_services swe_mapnode_map_interface;   /* 0x00613030 */
extern uint swe_mapnode_text_color;   /* 0x0061307c */
extern uint swe_mapnode_node_color;   /* 0x00613080 */
extern uint swe_mapnode_link_color;   /* 0x00613084 */
extern gui_file_filter swe_map_view_filter;   /* 0x00613088 */
extern char *swe_radio_style_choices[4];   /* 0x006136a8 */
extern char *swe_radio_pointer_choices[5];   /* 0x006136b8 */
extern gui_form_item swe_radio_properties_items[25];   /* 0x006136d0 */
extern gui_form_desc swe_radio_properties_form;   /* 0x00613fd0 */
extern LecShare_ModuleInterface swe_radio_lecmodule_interface;   /* 0x006141f0 */
extern scrobject_services swe_radio_interface;   /* 0x00614200 */
extern uint swe_radio_foreground_color;   /* 0x0061424c */
extern uint swe_radio_background_color;   /* 0x00614250 */
extern char swe_radio_check_text[20];   /* 0x00614258 */
extern char swe_radio_uncheck_text[20];   /* 0x00614270 */
extern char *swe_arrow_body_type_choices[12];   /* 0x00614580 */
extern char *swe_arrow_head_type_choices[2];   /* 0x006145b0 */
extern gui_form_item swe_arrow_properties_items[8];   /* 0x006145b8 */
extern gui_form_desc swe_arrow_properties_form;   /* 0x00614898 */
extern char *swe_arrow_animation_mode_choices[3];   /* 0x006148c8 */
extern gui_form_item swe_arrow_animation_items[11];   /* 0x006148d8 */
extern gui_form_desc swe_arrow_animation_form;   /* 0x00614cd0 */
extern LecShare_ModuleInterface swe_arrow_lecmodule_interface;   /* 0x00614d00 */
extern scrobject_services swe_arrow_interface;   /* 0x00614d10 */
extern short swe_arrow_body_type_flags[12];   /* 0x00614d60 */
extern LecShare_ModuleInterface swe_string_lecmodule_interface;   /* 0x00615190 */
extern scrobject_services swe_string_interface;   /* 0x006151a0 */
extern char *swe_text_default_font_choices[10];   /* 0x006153f0 */
extern char *swe_text_scroll_bar_choices[3];   /* 0x00615418 */
extern char *swe_text_scroll_bar_type_choices[2];   /* 0x00615428 */
extern char *swe_text_style_choices[5];   /* 0x00615430 */
extern char *swe_text_pointer_choices[8];   /* 0x00615448 */
extern char *swe_text_action_choices[5];   /* 0x00615468 */
extern char *swe_text_hotspot_choices[3];   /* 0x00615480 */
extern char *swe_text_autowrap_text_choices[2];   /* 0x00615490 */
extern char *swe_text_source_type_choices[2];   /* 0x00615498 */
extern char *swe_text_justify_text_choices[3];   /* 0x006154a0 */
extern char *swe_text_align_text_choices[3];   /* 0x006154b0 */
extern char *swe_text_rollover_choices[2];   /* 0x006154c0 */
extern gui_form_item swe_text_properties_items[25];   /* 0x006154c8 */
extern gui_form_desc swe_text_properties_form;   /* 0x00615dc8 */
extern gui_form_item swe_text_appearance_items[28];   /* 0x00615df8 */
extern gui_form_desc swe_text_appearance_form;   /* 0x00616808 */
extern gui_form_item swe_text_animation_items[12];   /* 0x00616838 */
extern gui_form_desc swe_text_animation_form;   /* 0x00616c88 */
extern LecShare_ModuleInterface swe_text_lecmodule_interface;   /* 0x00617318 */
extern scrobject_services swe_text_interface;   /* 0x00617328 */
extern uint swe_text_link_color;   /* 0x00617374 */
extern uint swe_text_hilite_color;   /* 0x00617378 */
extern char *swe_graphic_pointer_choices[8];   /* 0x006177a8 */
extern char *swe_graphic_hotspot_choices[3];   /* 0x006177c8 */
extern char *swe_graphic_action_choices[5];   /* 0x006177d8 */
extern char *swe_graphic_rollover_choices[4];   /* 0x006177f0 */
extern char *swe_graphic_transparency_choices[5];   /* 0x00617800 */
extern char *swe_graphic_scaling_choices[3];   /* 0x00617818 */
extern char *swe_graphic_pageflip_mode_choices[5];   /* 0x00617828 */
extern char *swe_graphic_style_choices[5];   /* 0x00617840 */
extern gui_form_item swe_graphic_properties_items[25];   /* 0x00617858 */
extern gui_form_desc swe_graphic_properties_form;   /* 0x00618158 */
extern gui_form_item swe_graphic_appearance_items[6];   /* 0x00618188 */
extern gui_form_desc swe_graphic_appearance_form;   /* 0x006183b0 */
extern gui_form_item swe_graphic_animation_items[17];   /* 0x006183e0 */
extern gui_form_desc swe_graphic_animation_form;   /* 0x00618a00 */
extern char *swe_graphic_manipulate_choices[6];   /* 0x00618a30 */
extern gui_file_filter swe_graphic_import_filter;   /* 0x00618a48 */
extern LecShare_ModuleInterface swe_graphic_lecmodule_interface;   /* 0x00618aa0 */
extern scrobject_services swe_graphic_interface;   /* 0x00618ab0 */
extern LecShare_ModuleInterface swe_dirtyrect_lecmodule_interface;   /* 0x006196d8 */
extern debug_services swe_dirtyrect_debug_interface;   /* 0x006196e8 */
extern char DiskMessage[200];   /* 0x00619860 */
extern gui_file_filter SettingsFileFilter;   /* 0x00619d70 */
extern gui_file_filter ScriptFileFilter;   /* 0x00619dc8 */
extern gui_file_filter ViewFileFilter;   /* 0x00619e20 */
extern gui_file_filter ObjectFileFilter;   /* 0x00619e78 */
extern gui_file_filter CursorFileFilter;   /* 0x00619ed0 */
extern gui_file_filter FontFileFilter;   /* 0x00619f28 */
extern gui_file_filter IndexFileFilter;   /* 0x00619f80 */
extern char *FileMenu[17];   /* 0x0061a3a8 */
extern int FileMenuKeys[17];   /* 0x0061a3f0 */
extern char *ObjectMenu[38];   /* 0x0061a438 */
extern int ObjectMenuKeys[38];   /* 0x0061a4d0 */
extern char *ToolsMenu[15];   /* 0x0061a568 */
extern char *ConfigMenu[19];   /* 0x0061a5a8 */
extern int ConfigMenuKeys[19];   /* 0x0061a5f8 */
extern gui_file_filter DatabaseFileFilter;   /* 0x0062ca70 */
extern int animframe_overlay_index;   /* 0x0062d720 */
extern int animframe_preload_pos;   /* 0x0062d724 */
extern LecShare_ModuleInterface animframe_lecmodule_interface;   /* 0x0062d728 */
extern animframe_services animframe_interface;   /* 0x0062d738 */
extern debug_services animframe_debug_interface;   /* 0x0062d750 */
extern LecShare_ModuleInterface animplay_lecmodule_interface;   /* 0x0062daa0 */
extern animplay_services animplay_interface;   /* 0x0062dab0 */
extern debug_services animplay_debug_interface;   /* 0x0062dae8 */
extern int animplay_fill_blocks;   /* 0x0062daf4 */
extern char swe_font_pres_0[18436];   /* 0x0061a648 */
extern char swe_font_pres_1[21068];   /* 0x0061ee50 */
extern char swe_font_pres_2[23228];   /* 0x006240a0 */
extern char swe_font_pres_3[12044];   /* 0x00629b60 */
extern char pageres_builtin_pres[18435];   /* 0x0062df68 */
extern LecShare_ModuleInterface pageres_lecmodule_interface;   /* 0x00632770 */
extern animres_services pageres_interface;   /* 0x00632780 */
extern LecShare_ServiceTable LecShare_Services;   /* 0x00632950 */
extern LecShare_ModuleInterface bitmap_lecmodule_interface;   /* 0x00632ac0 */
extern bitmap_services bitmap_interface;   /* 0x00632ad0 */
extern clami_native script_default_natives[2];   /* 0x00632c90 */
extern clami_constant script_default_constants[3];   /* 0x00632cc0 */
extern clami_native *script_natives_option;   /* 0x00632cd8 */
extern clami_constant *script_constants_option;   /* 0x00632cdc */
extern LecShare_ModuleInterface script_lecmodule_interface;   /* 0x00632ce0 */
extern clami_script_services script_interface;   /* 0x00632cf0 */
extern debug_services script_debug_interface;   /* 0x00632d38 */
extern int code_max;   /* 0x00632d44 */
extern int thread_max;   /* 0x00632d48 */
extern int code_autocompile;   /* 0x00632d4c */
extern LecShare_ModuleInterface symtable_lecmodule_interface;   /* 0x00633600 */
extern clami_symtable_services symtable_interface;   /* 0x00633610 */
extern int symtable_max;   /* 0x0063364c */
extern byte variable_type_size[16];   /* 0x00633650 */
extern char clami_operator_right_assoc[64];   /* 0x00633a90 */
extern char clami_operator_precedence[64];   /* 0x00633ad0 */
extern byte clami_type_size[16];   /* 0x00633b10 */
extern clami_keyword clami_keywords[28];   /* 0x00633b20 */
extern LecShare_ModuleInterface stdfile_lecmodule_interface;   /* 0x00634168 */
extern file_services stdfile_interface;   /* 0x00634178 */
extern LecShare_ModuleInterface streamer_lecmodule_interface;   /* 0x00634250 */
extern streamer_services streamer_interface;   /* 0x00634260 */
extern int zfilio_extension_count;   /* 0x00634498 */
extern char *zfilio_extensions[50];   /* 0x006344a0 */
extern uint zfilio_debug_flags;   /* 0x00634568 */
extern LecShare_ModuleInterface zfilio_lecmodule_interface;   /* 0x00634570 */
extern filio_services zfilio_interface;   /* 0x00634580 */
extern bundle_prompt_cb bundle_disk_prompt;   /* 0x00634768 */
extern char bundle_name_format[200];   /* 0x00634770 */
extern int bundle_num_search_paths;   /* 0x00634838 */
extern LecShare_ModuleInterface bundle_lecmodule_interface;   /* 0x00634840 */
extern filio_services bundle_interface;   /* 0x00634850 */
extern debug_services bundle_debug_interface;   /* 0x00634870 */
extern int cache_total_available;   /* 0x00634c80 */
extern int cache_maximum_file_size;   /* 0x00634c84 */
extern LecShare_ModuleInterface cache_lecmodule_interface;   /* 0x00634c88 */
extern filio_services cache_interface;   /* 0x00634c98 */
extern debug_services cache_debug_interface;   /* 0x00634cb8 */
extern LecShare_ModuleInterface stdio_lecmodule_interface;   /* 0x00634fb8 */
extern filio_services stdio_interface;   /* 0x00634fc8 */
extern LecShare_ModuleInterface directory_lecmodule_interface;   /* 0x00635040 */
extern directory_services directory_interface;   /* 0x00635050 */
extern LecShare_ModuleInterface blocky16_lecmodule_interface;   /* 0x00635500 */
extern flobdec_services blocky16_interface;   /* 0x00635510 */
extern blocky16_motion_delta blocky16_motion_deltas[255];   /* 0x00635530 */
extern int blocky16_table_width;   /* 0x0063592c */
extern int blocky16_glyph4_x[16];   /* 0x00635930 */
extern int blocky16_glyph4_y[16];   /* 0x00635970 */
extern int blocky16_glyph8_x[16];   /* 0x006359b0 */
extern int blocky16_glyph8_y[16];   /* 0x006359f0 */
extern int blocky16_last_frame;   /* 0x00635a30 */
extern uint bitmap_bit_masks[9];   /* 0x00635cb0 */
extern LecShare_ModuleInterface img_writetga_lecmodule_interface;   /* 0x00635cd8 */
extern writeanim_services img_writetga_interface;   /* 0x00635ce8 */
extern LecShare_ModuleInterface img_writeauto_lecmodule_interface;   /* 0x00636038 */
extern writeanim_services img_writeauto_interface;   /* 0x00636048 */
extern LecShare_ModuleInterface img_readjpeg_lecmodule_interface;   /* 0x006363b8 */
extern readanim_services img_readjpeg_interface;   /* 0x006363c8 */
extern LecShare_ModuleInterface img_readtga_lecmodule_interface;   /* 0x00636678 */
extern readanim_services img_readtga_interface;   /* 0x00636688 */
extern LecShare_ModuleInterface img_readbm_lecmodule_interface;   /* 0x00636940 */
extern readanim_services img_readbm_interface;   /* 0x00636950 */
extern LecShare_ModuleInterface img_readgif_lecmodule_interface;   /* 0x00636b80 */
extern readanim_services img_readgif_interface;   /* 0x00636b90 */
extern img_readgif_interlace_pass img_readgif_interlace_passes[4];   /* 0x00636bb0 */
extern LecShare_ModuleInterface img_readpcx_lecmodule_interface;   /* 0x00636ef0 */
extern readanim_services img_readpcx_interface;   /* 0x00636f00 */
extern LecShare_ModuleInterface fle_flic_lecmodule_interface;   /* 0x00637218 */
extern readanim_services fle_flic_interface;   /* 0x00637228 */
extern LecShare_ModuleInterface img_readilbm_lecmodule_interface;   /* 0x00637528 */
extern readanim_services img_readilbm_interface;   /* 0x00637538 */
extern byte img_readilbm_plane_masks[8];   /* 0x00637558 */
extern LecShare_ModuleInterface img_readauto_lecmodule_interface;   /* 0x00637900 */
extern readanim_services img_readauto_interface;   /* 0x00637910 */
extern short gif_code_limit;   /* 0x00638ff8 */
extern byte gif_high_mask[9];   /* 0x00639000 */
extern byte gif_low_mask[9];   /* 0x00639010 */
extern short *gif_prefix_table;   /* 0x0063901c */
extern byte *gif_suffix_table;   /* 0x00639020 */
extern LecShare_ModuleInterface memory_lecmodule_interface;   /* 0x00639038 */
extern memory_services memory_interface;   /* 0x00639048 */
extern memory_services memory_debug_interface;   /* 0x00639058 */
extern int random_seed_needed;   /* 0x006392a0 */
extern LecShare_ModuleInterface polyglot_lecmodule_interface;   /* 0x006392a8 */
extern polyglot_services polyglot_interface;   /* 0x006392b8 */
extern LecShare_ModuleInterface resource_lecmodule_interface;   /* 0x006394c8 */
extern resource_services resource_interface;   /* 0x006394d8 */
extern LecShare_ModuleInterface imagebank_lecmodule_interface;   /* 0x00639618 */
extern imagebank_services imagebank_interface;   /* 0x00639628 */
extern char registry_software[104];   /* 0x006398c8 */
extern char registry_company[104];   /* 0x00639930 */
extern char registry_product[104];   /* 0x00639998 */
extern char registry_version[104];   /* 0x00639a00 */
extern LecShare_ModuleInterface registry_lecmodule_interface;   /* 0x00639a68 */
extern registry_services registry_interface;   /* 0x00639a78 */
extern LecShare_ModuleInterface timer_lecmodule_interface;   /* 0x00639af0 */
extern timer_services timer_interface;   /* 0x00639b00 */
extern int INT_00639b24;   /* 0x00639b24 */
extern int text_dbcs_encoding;   /* 0x00639bc0 */
extern int text_dbcs_advance;   /* 0x00639bc4 */
extern int text_dbcs_line_height;   /* 0x00639bc8 */
extern undefined DAT_00639bce;   /* 0x00639bce */
extern LecShare_ModuleInterface text_lecmodule_interface;   /* 0x00639bd0 */
extern text_services text_interface;   /* 0x00639be0 */
extern int text_tab_width;   /* 0x00639c04 */
extern text_bitmap_font text_builtin_font;   /* 0x00639c08 */
extern int text_dbcs_width;   /* 0x0063a3b4 */
extern int text_dbcs_height;   /* 0x0063a3b8 */
extern LecShare_ModuleInterface gui_lecmodule_interface;   /* 0x0063a3c0 */
extern gui_services gui_interface;   /* 0x0063a3d0 */
extern dialog_services gui_dialog_interface;   /* 0x0063a478 */
extern byte gui_default_style[8];   /* 0x0063a4b0 */
extern char *gui_get_values_choice_ptrs[10];   /* 0x0063a860 */
extern char *gui_file_menu[3];   /* 0x0063a8a8 */
extern char *gui_edit_menu[5];   /* 0x0063a988 */
extern int gui_edit_menu_keys[5];   /* 0x0063a9a0 */
extern char gui_edit_newline_measure[2];   /* 0x0063aa0c */
extern char gui_edit_newline_append[2];   /* 0x0063aa38 */
extern uint gui_palette[256];   /* 0x0063aac0 */
extern hal_vec3 hal_vis_diag;   /* 0x0063af60 */
extern float hal_spline_basis[4][4];   /* 0x0063af6c */
extern int hal_dither_modes[5];   /* 0x0063aff4 */
extern hal_rgba hal_white;   /* 0x0063b008 */
extern hal_matrix hal_identity;   /* 0x0063b010 */
extern char *hal_dbg_fontchars;   /* 0x0063b198 */
extern GrLOD_t hal_glide_lod_table[9];   /* 0x0063b208 */
extern GrAspectRatio_t hal_glide_aspect_table[7];   /* 0x0063b22c */
extern hal_d3d_card_mode hal_d3d_card_modes[4];   /* 0x0063b248 */
extern float hal_glide_one;   /* 0x0063b3a0 = 1.0f in .data */
extern float hal_glide_maxalpha;   /* 0x0063b3a4 = 255.0f in .data */
extern float hal_glide_snapbias;   /* 0x0063b3a8 = 786432.0f in .data */
extern float hal_glide_posscale;   /* 0x0063b3ac = 0.00390625f in .data */
extern byte hal_glide_clipbits[6];   /* 0x0063b3b0 */
extern hal_glide_resolution hal_glide_resolutions[17];   /* 0x0063b3b8 */
extern float hal_d3d_one;   /* 0x0063c1c8 = 1.0f in .data */
extern float hal_d3d_maxalpha;   /* 0x0063c1cc = 255.0f in .data */
extern float hal_d3d_posscale;   /* 0x0063c1d0 = 0.00390625f in .data */
extern byte hal_d3d_clipbits[6];   /* 0x0063c1d4 */
extern dword gsys_ff_axes[2];   /* 0x0063d834 */
extern LONG gsys_ff_direction[2];   /* 0x0063d83c */
extern uint last_rnd;   /* 0x0063ec04 */
extern short sndSintab[1024];   /* 0x0063ec08 */
extern uint toneup_tab[128];   /* 0x0063f510 */
extern uint tonedown_tab[128];   /* 0x0063f710 */
extern uint bendup_tab[769];   /* 0x0063f910 */
extern uint benddown_tab[769];   /* 0x00640514 */
extern float musyx_vol_tab[129];   /* 0x00641118, 128 in the original */
extern float pan_center;   /* 0x00641318 = 0.7079f in .data */
extern float pan_tab[3];   /* 0x0064131c */
extern float pan_scale;   /* 0x00641328 = 2.38e-07f in .data */
extern float mixPitchScale;   /* 0x00641340 = 0.00024414062f in .data */
extern float mixRoundBias;   /* 0x00641354 = 12582912.0f in .data */
extern float mixDpopDecay;   /* 0x00641358 = 0.98f in .data */
extern float salVolumeTab[129];   /* 0x0064135c, 128 in the original */
extern float salPanTab[3];   /* 0x0064155c */
extern float salVolumeScale;   /* 0x00641568 = 32767.0f in .data */
extern short mixOnes[4];   /* 0x0064156c */
extern short mixCoefTab[512];   /* 0x00641574 */
extern byte mixTypeTab[4];   /* 0x00641974 */
extern float mixClampLimit;   /* 0x00641978 = 32767.0f in .data */
extern float dpopFadeFactor;   /* 0x0064197c = 0.97f in .data */
extern ushort *_pctype;   /* 0x00641a90 */
extern int __mb_cur_max;   /* 0x00641c9c */
extern LecShare_ModuleInterface virtherc_lecmodule_interface;   /* 0x006458e8 */
extern virtherc_services virtherc_interface;   /* 0x006458f8 */
extern short stream_gain_table[4];   /* 0x00645a00 */
extern float SpreadYaw;   /* 0x00645a10 = 0.0f in .data */
extern float SpreadPitch;   /* 0x00645a14 = 0.0f in .data */
extern AI_EVENT_MSG EventMsg;   /* 0x00645a18 */
extern ai_sys_block *FreeList;   /* 0x00645a34 */
extern ai_sys_block *FullList;   /* 0x00645a38 */
extern COCKPIT_VARS *cockpit_vars;   /* 0x00645a3c */
extern float cockpit_tilt_time;   /* 0x00645a40 = 0.0f in .data */
extern float craft_slope_pitch_blend;   /* 0x00645a48 = 0.0f in .data */
extern float craft_max_x;   /* 0x00645a4c = 0.0f in .data */
extern float craft_max_z;   /* 0x00645a50 = 0.0f in .data */
extern float craft_slope_roll_blend;   /* 0x00645c60 */
extern float craft_max_y;   /* 0x00645e70 */
extern float craft_min_x;   /* 0x00645e74 */
extern float craft_min_z;   /* 0x00645e78 */
extern float craft_min_y;   /* 0x00645e7c */
extern int craft_speech_once_ids[14];   /* 0x00645e80 */
extern craft_ff_effect craft_ff_effects[13];   /* 0x00645eb8 */
extern uchar craft_speech_once_played[14];   /* 0x00645f58 */
extern float craft_speech_timer;   /* 0x00645f68 */
extern byte craft_selfdestruct_speech;   /* 0x00645f6c */
extern bool craft_auto_level;   /* 0x00645f70 */
extern int craft_extvel_ff_level;   /* 0x00645f74 */
extern player_craft *craft_shock_target;   /* 0x00645f78 */
extern hal_vec3 craft_fx_normal_cache[16];   /* 0x00645f80 */
extern ushort craft_fx_normal_keys[16];   /* 0x00646040 */
extern ushort craft_fx_vertex_keys[16];   /* 0x00646060 */
extern hal_vec3 craft_fx_dir_cache[16];   /* 0x00646080 */
extern trail_desc falcon_trail_desc;   /* 0x00646140 */
extern trail_desc interceptor_trail_desc;   /* 0x00646148 */
extern float throttle_mid_speed;   /* 0x00646150 */
extern float throttle_span_above_mid;   /* 0x00646154 */
extern float throttle_min_speed;   /* 0x00646158 */
extern float throttle_craft_accel;   /* 0x0064615c */
extern float throttle_dead_zone_neg;   /* 0x00646160 */
extern float throttle_craft_decel;   /* 0x00646164 */
extern float throttle_brake_rate;   /* 0x00646168 */
extern float throttle_thrust_rate;   /* 0x0064616c */
extern float throttle_dead_zone_pos;   /* 0x00646170 */
extern float throttle_span_below_mid;   /* 0x00646174 */
extern float throttle_dist_rate;   /* 0x00646178 */
extern float throttle_max_speed;   /* 0x0064617c */
extern float throttle_brake_timer;   /* 0x00646180 */
extern float throttle_spring_speed;   /* 0x00646184 */
extern bool throttle_spring_held;   /* 0x00646188 */
extern bool throttle_ff_idle_on;   /* 0x0064618c */
extern SPEEDER_VARS *speeder_vars;   /* 0x00646190 */
extern trail_desc speeder_trail_desc;   /* 0x00646198 */
extern float vwing_boost_brake;   /* 0x006461a0 */
extern int xwing_wing_state[4];   /* 0x006461a8 */
extern float xwing_wing_t[4];   /* 0x006461b8 */
extern float xwing_brake_request;   /* 0x006461c8 */
extern ushort ShadowTD_Mat;   /* 0x006461d0 */
extern char backdrop_alpha_name[64];   /* 0x006461d8 */
extern float backdrop_fade_rate;   /* 0x00646218 */
extern ushort ShadowLR_Mat;   /* 0x0064621c */
extern char backdrop_next_letter;   /* 0x00646220 */
extern backdrop *backdrop_fade;   /* 0x00646224 */
extern byte backdrop_fade_frames;   /* 0x00646228 */
extern backdrop *TheLayer;   /* 0x0064622c */
extern hal_vec3 cut_listener_pos;   /* 0x00646230 */
extern layer_pool *cut_overlay_pool;   /* 0x0064623c */
extern hal_vec3 cut_obj_pos;   /* 0x00646240 */
extern int cut_frame;   /* 0x0064624c */
extern ushort cut_view_height;   /* 0x00646250 */
extern uint cut_loaded_songs[16];   /* 0x00646258 */
extern ushort cut_letterbox;   /* 0x00646298 */
extern hal_vec3 cut_envmap_normals[64];   /* 0x006462a0 */
extern int cut_num_loaded_songs;   /* 0x006465a0 */
extern hal_rect_list cut_clear_rect_list;   /* 0x006465a8 */
extern cutscene_wing_rot cut_wing_rots[16];   /* 0x006465b0 */
extern hal_rect cut_clear_rects[2];   /* 0x006466f0 */
extern backdrop *cut_factor;   /* 0x00646710 */
extern backdrop *cut_nin_pc;   /* 0x00646714 */
extern ushort cut_envmap_tags[64];   /* 0x00646718 */
extern hal_node *cut_node_lists[4];   /* 0x00646798 */
extern float cut_fade_speed;   /* 0x006467a8 */
extern DRAW_MSG cut_draw_msg;   /* 0x006467b0 */
extern hal_rgba *fire_colors[3];   /* 0x00646800 */
extern int cut_song_handles[4];   /* 0x00646810 */
extern uchar cut_skip_list1_head;   /* 0x00646820 */
extern object_inst *cut_ywng;   /* 0x00646824 */
extern uchar cut_destroy_count;   /* 0x00646828 */
extern backdrop *cut_f5;   /* 0x0064682c */
extern uchar cut_song_volume;   /* 0x00646830 */
extern hal_animset *CUT_AnimData[32];   /* 0x00646838 */
extern cutscene_effect cut_effects[64];   /* 0x006468b8 */
extern uchar cut_blank_frames;   /* 0x006474b8 */
extern particle_force cut_fire_force;   /* 0x006474c0 */
extern boot_config cut_saved_config;   /* 0x006474e8 */
extern SND_LISTENER cut_listener;   /* 0x00647538 */
extern cutscene_data *cut_data;   /* 0x006475c0 */
extern ushort cut_screen_height;   /* 0x006475c4 */
extern ushort cut_destroy_models;   /* 0x006475c8 */
extern backdrop *cut_big_cor;   /* 0x006475cc */
extern hal_node cut_camera_node;   /* 0x006475d0 */
extern float cut_medal_scale;   /* 0x0064761c */
extern uchar cut_medal_rank;   /* 0x00647620 */
extern hal_vec3 *cut_camera_pos_ptr;   /* 0x00647624 */
extern ushort cut_linear_tracks;   /* 0x00647628 */
extern uchar cut_finished;   /* 0x0064762c */
extern cutscene_obj *cut_objs;   /* 0x00647630 */
extern float cut_time;   /* 0x00647634 */
extern hal_vec3 cut_camera_pos;   /* 0x00647638 */
extern layer_pool *cut_layer_pool;   /* 0x00647644 */
extern int cut_sfx_handles[4];   /* 0x00647648 */
extern camera cut_camera;   /* 0x00647658 */
extern ushort cut_screen_width;   /* 0x00647750 */
extern uchar cut_show_ywing;   /* 0x00647754 */
extern hal_rgba cut_medal_color;   /* 0x00647758 */
extern ushort cut_event_index;   /* 0x0064775c */
extern hal_mesh cut_camera_mesh;   /* 0x00647760 */
extern int cut_num_song_groups;   /* 0x006477a4 */
extern char cut_next_letter;   /* 0x006477a8 */
extern backdrop *cut_fade_box;   /* 0x006477ac */
extern uchar cut_fade_hold;   /* 0x006477b0 */
extern short fonts_wrap_width;   /* 0x006477b8 */
extern char fonts_format_flags;   /* 0x006477bc */
extern fonts_indent_fn fonts_indent_callback;   /* 0x006477c0 */
extern ushort FONTS_FX_MatIDs_ALPHA[6];   /* 0x006477c8 */
extern ushort FONTS_FX_MatIDs_SOLID[6];   /* 0x006477d8 */
extern short fonts_align_width;   /* 0x006477e4 */
extern save_data saved_data;   /* 0x006477f0 */
extern saved_game current_saved_game;   /* 0x00647c08 */
extern char upgrade_text[64];   /* 0x00647c50 */
extern uchar load_save_unread_byte;   /* 0x00647c90 */
extern boot_config main_frontend_saved_config;   /* 0x00647c98 */
extern ushort main_frontend_screen;   /* 0x00647ce4 */
extern medal_requirements Requirements;   /* 0x00647ce8 */
extern medal_raw_requirements *RawRequirements;   /* 0x00647cf4 */
extern uint buttons_pressed[4];   /* 0x00647cf8 */
extern uint buttons_held[4];   /* 0x00647d08 */
extern uint mouse_dx_latch_time;   /* 0x00647d18 */
extern uint mouse_dy_latch_time;   /* 0x00647d1c */
extern layer_pool *scroller_front_pool;   /* 0x00647d20 */
extern layer_pool *scroller_back_pool;   /* 0x00647d24 */
extern hal_matrix scroller_camera;   /* 0x00647d28 */
extern scroller_obj scroller_objs[2];   /* 0x00647d58 */
extern hal_vec3 listener_prev_pos;   /* 0x00647db8 */
extern fly_obj fly_objs[4];   /* 0x00647dc8 */
extern SND_REVERB scroller_reverb;   /* 0x00648008 */
extern uint scroller_seq_id;   /* 0x00648030 */
extern l3d_dat *scroller_level;   /* 0x00648034 */
extern scroller_letter *Letters;   /* 0x00648038 */
extern SND_LISTENER scroller_listener;   /* 0x00648040 */
extern hal_view scroller_view;   /* 0x006480c8 */
extern float fly_fade;   /* 0x00648124 */
extern uint hangar_fx_voice;   /* 0x00648128 */
extern char model_name_buf[32];   /* 0x00648130 */
extern float hangar_tie_dir;   /* 0x00648150 */
extern float hangar_eye_move_t;   /* 0x00648154 */
extern layer_pool *hangar_layer_pool;   /* 0x00648158 */
extern uchar hangar_eye_route;   /* 0x0064815c */
extern uchar hangar_active_slot;   /* 0x00648160 */
extern uchar aim;   /* 0x00648164 */
extern hal_light hangar_lights[1];   /* 0x00648168 */
extern float hangar_eye_t;   /* 0x006481c0 */
extern hal_vec3 hangar_blend_rot;   /* 0x006481c8 */
extern float hangar_eye_speed;   /* 0x006481d4 */
extern uchar hangar_pos;   /* 0x006481d8 */
extern hal_vec3 hangar_eye_from;   /* 0x006481e0 */
extern float hangar_look_speed;   /* 0x006481ec */
extern ushort hangar_transport1_id;   /* 0x006481f0 */
extern ushort hangar_xwing_id;   /* 0x006481f4 */
extern float hangar_fx_speed;   /* 0x006481f8 */
extern hal_vec3 hangar_blend_pos;   /* 0x00648200 */
extern float hangar_text_opacity;   /* 0x0064820c */
extern ushort object_count;   /* 0x00648210 */
extern char hangar_weapon_text[4][48];   /* 0x00648218 */
extern hal_vec3 hangar_look_from;   /* 0x006482d8 */
extern bool hangar_launch_requested;   /* 0x006482e4 */
extern ushort hangar_stars_id;   /* 0x006482e8 */
extern float hangar_look_t;   /* 0x006482ec */
extern uchar hangar_player;   /* 0x006482f0 */
extern int hangar_result;   /* 0x006482f4 */
extern bool hangar_tie_unlocked;   /* 0x006482f8 */
extern hangar_obj *hangar_objs;   /* 0x006482fc */
extern uchar hangar_saved_pos;   /* 0x00648300 */
extern bool hangar_listener_added;   /* 0x00648304 */
extern bool hangar_falcon_unlocked;   /* 0x00648308 */
extern float hangar_dt;   /* 0x0064830c */
extern hal_vec3 hangar_saved_look;   /* 0x00648310 */
extern hal_vec3 hangar_watch_pos;   /* 0x00648320 */
extern hal_vec3 hangar_camwatch[9];   /* 0x00648330 */
extern uchar hangar_weapon_craft;   /* 0x0064839c */
extern hal_vec3 hangar_camstart[8];   /* 0x006483a0 */
extern bool hangar_speech_cut;   /* 0x00648400 */
extern uchar hangar_cur_pos;   /* 0x00648404 */
extern uint hangar_seq;   /* 0x00648408 */
extern float hangar_launch_t;   /* 0x0064840c */
extern float hangar_shadow_y[8];   /* 0x00648410 */
extern hal_view hangar_view;   /* 0x00648430 */
extern fonts_fade *hangar_weapon_fade;   /* 0x0064848c */
extern uint hangar_launch_seq;   /* 0x00648490 */
extern fonts_fade *hangar_name_fade;   /* 0x00648494 */
extern ushort hangar_pilot_anim;   /* 0x00648498 */
extern hal_vec3 hangar_tie_look;   /* 0x006484a0 */
extern uchar hangar_look_route;   /* 0x006484ac */
extern ushort hangar_transport2_id;   /* 0x006484b0 */
extern float hangar_look_move_t;   /* 0x006484b4 */
extern hal_vec3 hangar_eye;   /* 0x006484b8 */
extern float hangar_cam_pitch;   /* 0x006484c8 */
extern float hangar_cam_yaw;   /* 0x006484cc */
extern float hangar_cam_roll;   /* 0x006484d0 */
extern ushort hangar_dummy_id;   /* 0x006484d4 */
extern float hangar_tie_t;   /* 0x006484d8 */
extern ushort hangar_num_objs;   /* 0x006484dc */
extern speech_queue *hangar_speech;   /* 0x006484e0 */
extern hal_vec3 hangar_saved_eye;   /* 0x006484e8 */
extern bool hangar_speech_said[8];   /* 0x006484f8 */
extern hangar_camroute hangar_camroutes[6];   /* 0x00648500 */
extern float hangar_clock;   /* 0x006485d8 */
extern ushort hangar_tie_inter_id;   /* 0x006485dc */
extern ushort hangar_koelsch_id;   /* 0x006485e0 */
extern ushort hangar_roof_id;   /* 0x006485e4 */
extern float hangar_prompt_alpha;   /* 0x006485e8 */
extern hal_vec3 hangar_tie_eye;   /* 0x006485f0 */
extern float hangar_craft_height;   /* 0x006485fc */
extern uint hangar_craft_mask;   /* 0x00648600 */
extern SND_LISTENER hangar_listener;   /* 0x00648608 */
extern uchar hangar_speech_slot;   /* 0x00648690 */
extern bool hangar_show_koelsch;   /* 0x00648694 */
extern float hangar_speech_delay;   /* 0x00648698 */
extern ushort hangar_planet_id;   /* 0x0064869c */
extern hal_vec3 hangar_look;   /* 0x006486a0 */
extern ushort hangar_pc_id;   /* 0x006486ac */
extern uchar hangar_state;   /* 0x006486b0 */
extern hal_vec3 hangar_listener_pos;   /* 0x006486b8 */
extern l3d_dat *hangar_level;   /* 0x006486c4 */
extern uchar hangar_weapon_text_idx;   /* 0x006486c8 */
extern layer_pool *select_level_layer_pool;   /* 0x006486d8 */
extern float select_level_view_angle;   /* 0x006486dc */
extern float select_level_name_fade_dir;   /* 0x006486e0 */
extern layer *select_level_glitch_layer;   /* 0x006486e4 */
extern hal_light select_level_lights[4];   /* 0x006486e8 */
extern float select_level_hologram_open;   /* 0x00648848 */
extern int select_level_result;   /* 0x0064884c */
extern byte select_level_briefing_shown;   /* 0x00648850 */
extern fonts_fade *select_level_prompt_fade;   /* 0x00648854 */
extern select_level_beam select_level_beams[7];   /* 0x00648858 */
extern int select_level_unread_int;   /* 0x00648e94 */
extern layer *select_level_picture_layer;   /* 0x00648e98 */
extern layer ship_layers[9];   /* 0x00648ea0 */
extern byte select_level_shown_level;   /* 0x00649050 */
extern byte select_level_in_briefing;   /* 0x00649054 */
extern float select_level_view_bob;   /* 0x00649058 */
extern backdrop *select_level_picture;   /* 0x0064905c */
extern uint select_level_bridge_voice;   /* 0x00649060 */
extern byte select_level_intro;   /* 0x00649064 */
extern uchar select_level_player;   /* 0x00649068 */
extern float select_level_dt;   /* 0x0064906c */
extern float select_level_speech_timer;   /* 0x00649070 */
extern ushort ShipImages[9];   /* 0x00649078 */
extern char select_level_picture_name[40];   /* 0x00649090 */
extern byte select_level_unread_byte;   /* 0x006490b8 */
extern byte curr_level;   /* 0x006490bc */
extern l3d_dat *bridge_level;   /* 0x006490c0 */
extern layer select_level_glitch_layer_data;   /* 0x006490c8 */
extern float select_level_view_y;   /* 0x006490f8 */
extern float select_level_light_y;   /* 0x006490fc */
extern layer_pos select_level_icon_pos[9];   /* 0x00649100 */
extern uint select_level_seq_id;   /* 0x00649124 */
extern fonts_glow *select_level_glow;   /* 0x00649128 */
extern hal_view level_view;   /* 0x00649130 */
extern float select_level_view_z;   /* 0x0064918c */
extern byte select_level_force_cancel;   /* 0x00649190 */
extern float select_level_name_alpha;   /* 0x00649194 */
extern float select_level_glitch_timer;   /* 0x00649198 */
extern fonts_fade *select_level_name_fade;   /* 0x0064919c */
extern byte select_level_speech_queued;   /* 0x006491a0 */
extern uint select_level_selectable_levels;   /* 0x006491a4 */
extern byte select_level_prev_level;   /* 0x006491a8 */
extern byte select_level_skip_reload;   /* 0x006491ac */
extern float select_level_hologram_time;   /* 0x006491b0 */
extern byte select_level_state;   /* 0x006491b4 */
extern float select_level_view_pitch;   /* 0x006491b8 */
extern byte select_level_transition;   /* 0x006491bc */
extern speech_queue *select_level_speech;   /* 0x006491c0 */
extern float select_level_transition_time;   /* 0x006491c4 */
extern byte select_level_fade_in_pending;   /* 0x006491c8 */
extern float select_level_time;   /* 0x006491cc */
extern float select_level_picture_alpha;   /* 0x006491d0 */
extern byte select_level_restart_glow;   /* 0x006491d4 */
extern byte select_level_confirmed;   /* 0x006491d8 */
extern float select_level_state_time;   /* 0x006491dc */
extern sbyte select_level_hologram_fade_dir;   /* 0x006491e0 */
extern level_obj level_objs[4];   /* 0x006491e8 */
extern float select_level_text_opacity;   /* 0x00649268 */
extern float select_level_hologram_fade;   /* 0x0064926c */
extern title_slider *Slider;   /* 0x00649278 */
extern char EraseHeading[96];   /* 0x00649280 */
extern float FLOAT_006492e0;   /* 0x006492e0 */
extern short SHORT_006492e4;   /* 0x006492e4 */
extern title_menu MenuData;   /* 0x006492e8 */
extern layer_pool *LayerPool;   /* 0x006493e0 */
extern title_letters *LetterRing;   /* 0x006493e4 */
extern uchar BioSwitching;   /* 0x006493e8 */
extern fonts_glow *BioGlow;   /* 0x006493ec */
extern layer_pool *BackPool;   /* 0x006493f0 */
extern layer *FadeLayer;   /* 0x006493f4 */
extern object_inst *RebelLogo[3];   /* 0x006493f8 */
extern object_inst *Medal;   /* 0x00649404 */
extern hal_vec3 RefNormals[64];   /* 0x00649408 */
extern layer_pool *FrontPool;   /* 0x00649708 */
extern hal_node *SlotLogoNodes;   /* 0x0064970c */
extern ushort RefTags[64];   /* 0x00649710 */
extern hal_node *ShowLists[4];   /* 0x00649790 */
extern layer *TallyShadowLayer;   /* 0x006497a0 */
extern DRAW_MSG ShowDrawMsg;   /* 0x006497a8 */
extern backdrop *TallyShadow;   /* 0x006497f4 */
extern backdrop *Logo;   /* 0x006497f8 */
extern float LettersFade;   /* 0x006497fc */
extern float SlotSpinDir;   /* 0x00649800 */
extern sbyte BioIndex;   /* 0x00649804 */
extern layer LogoShadowLayer;   /* 0x00649808 */
extern float EraseFade;   /* 0x00649838 */
extern hal_mesh *MedalFaces[3];   /* 0x00649840 */
extern uchar CreditsDone;   /* 0x0064984c */
extern uchar KeepBackground;   /* 0x00649850 */
extern uchar SongSel;   /* 0x00649854 */
extern uchar SongPlaying;   /* 0x00649858 */
extern short SHORT_0064985c;   /* 0x0064985c */
extern float HiScoreFade;   /* 0x00649c60 */
extern uchar SpeechOff;   /* 0x00649c64 */
extern float SlotTextAlpha;   /* 0x00649c68 */
extern char SlotTurn;   /* 0x00649c6c */
extern char HiScoreText[2048];   /* 0x00649c70 */
extern sbyte BioSel;   /* 0x0064a470 */
extern backdrop *Background;   /* 0x0064a474 */
extern hob_snode *RebelRefFaceNode;   /* 0x0064a478 */
extern uint SongSeq;   /* 0x0064a47c */
extern SND_REVERB CreditsReverb;   /* 0x0064a480 */
extern title_menu SavedMenu;   /* 0x0064a4a8 */
extern object_inst *ControllerModel;   /* 0x0064a5a0 */
extern hal_view View;   /* 0x0064a5a8 */
extern SND_REVERB ShowroomReverb;   /* 0x0064a808 */
extern hal_node ShowNode;   /* 0x0064a830 */
extern backdrop *SkywalkerHead;   /* 0x0064a87c */
extern title_slot Slot[3];   /* 0x0064a880 */
extern backdrop *Hilite;   /* 0x0064a958 */
extern float HiScoreFadeDir;   /* 0x0064a95c */
extern speech_queue *VoiceQueue;   /* 0x0064a960 */
extern uchar EraseAsked;   /* 0x0064a964 */
extern uchar SlotRelabelled;   /* 0x0064a968 */
extern object_inst *PasscodeModel;   /* 0x0064a96c */
extern uchar EraseState;   /* 0x0064a970 */
extern ushort RefMat;   /* 0x0064a974 */
extern float ScreenTime;   /* 0x0064a978 */
extern backdrop *BioImage;   /* 0x0064a97c */
extern SND_REVERB MenuReverb;   /* 0x0064a980 */
extern char MenuHeading[32];   /* 0x0064a9a8 */
extern float SlotSpin;   /* 0x0064a9c8 */
extern sbyte CurSlot;   /* 0x0064a9cc */
extern hal_mesh ShowMesh;   /* 0x0064a9d0 */
extern layer *TallyHeading;   /* 0x0064aa14 */
extern title_hiscores HiScoreState;   /* 0x0064aa18 */
extern backdrop *NextBackground;   /* 0x0064aac0 */
extern float NameFade;   /* 0x0064aac4 */
extern float EraseSlotFade;   /* 0x0064aac8 */
extern bool SelectReset;   /* 0x0064aacc */
extern bool Erased;   /* 0x0064aad0 */
extern bool EraseExit;   /* 0x0064aad4 */
extern uchar EraseSlotStep;   /* 0x0064aad8 */
extern anim_handle anim_Handles[16];   /* 0x0064ab18 */
extern SND_LISTENER listener;   /* 0x0064ad58 */
extern float listener_last_pos[3];   /* 0x0064ade0 */
extern audio_song song_tab[16];   /* 0x0064adf0 */
extern void *samp_snd;   /* 0x0064ae70 */
extern hal_matrix cable_cam_matrix;   /* 0x0064ae78 */
extern bool cable_cut_scene;   /* 0x0064aea8 */
extern bound_sphere bound_sphere_temp;   /* 0x0064aeb0 */
extern uint demo_saved_options;   /* 0x0064aec0 */
extern uchar demo_saved_volumes[3];   /* 0x0064aec4 */
extern uint demo_saved_mode;   /* 0x0064aec8 */
extern demo_frame *current_demo_data;   /* 0x0064aecc */
extern uchar demo_saved_control_set;   /* 0x0064aed0 */
extern uchar current_joystick;   /* 0x0064aed4 */
extern int demo_frame_index;   /* 0x0064aedc */
extern float keyboard_turn;   /* 0x0064aee0 */
extern float keyboard_pitch;   /* 0x0064aee4 */
extern float mouse_axes[3];   /* 0x0064aee8 */
extern float mouse_axis_timers[3];   /* 0x0064aef8 */
extern char *cut_scene_camera_name;   /* 0x0064af08 */
extern bool reduced_fx;   /* 0x0064af0c */
extern hal_vec3 game_loop_zero_vec;   /* 0x0064af10 */
extern game_event game_events[48];   /* 0x0064af20 */
extern ushort message_free_node;   /* 0x0064b228 */
extern message_obj **free_obj;   /* 0x0064b22c */
extern message_omem *message_omem_large;   /* 0x0064b230 */
extern message_node *nodes_pool;   /* 0x0064b234 */
extern message_obj *obj_pool;   /* 0x0064b238 */
extern message_omem *message_omem_small;   /* 0x0064b23c */
extern ushort object_odir_hash[25];   /* 0x0064b240 */
extern ushort even_frame_inst_count;   /* 0x0064b274 */
extern object_simple_inst *simple_blocks;   /* 0x0064b278 */
extern ushort object_odir_free;   /* 0x0064b27c */
extern ushort odd_frame_inst_count;   /* 0x0064b280 */
extern struct object_odir object_odir[96];   /* 0x0064b288 */
extern byte simple_free_count;   /* 0x0064b708 */
extern uchar simple_free[96];   /* 0x0064b710 */
extern ushort particle_free;   /* 0x0064b770 */
extern particle_force particle_follow_attachment;   /* 0x0064b778 */
extern particle *particle_pool;   /* 0x0064b79c */
extern char debug_key_msg[256];   /* 0x0064b7a0 */
extern int screen_width;   /* 0x0064b8a0 */
extern float screen_aspect;   /* 0x0064b8a4 */
extern float view_dist_lo_prev;   /* 0x0064b8a8 */
extern float view_dist_hi_prev;   /* 0x0064b8ac */
extern int screen_height;   /* 0x0064b8b0 */
extern uchar snap_key_down;   /* 0x0064b9b8 */
extern uchar debug_key_down;   /* 0x0064b9bc */
extern short radar_num_markers;   /* 0x0064b9c0 */
extern ushort radar_group_counts[8];   /* 0x0064b9c8 */
extern radar_vars *radar_current;   /* 0x0064b9d8 */
extern l3d_radar_marker *radar_markers[32];   /* 0x0064b9e0 */
extern ushort score_hud_obj;   /* 0x0064ba60 */
extern sfx_trail_model sfx_trail_mesh;   /* 0x0064ba68 */
extern uchar sfx_glow_num_free;   /* 0x0064bc74 */
extern obj_common *sfx_glow_frames;   /* 0x0064bc78 */
extern int sfx_trail_count;   /* 0x0064bc7c */
extern uchar *sfx_glow_free_slots;   /* 0x0064bc80 */
extern bool sfx_water_loaded;   /* 0x0064bc88 */
extern particle_force sfx_spark_force;   /* 0x0064bc90 */
extern float sfx_burst_time;   /* 0x0064bcb4 */
extern particle_force sfx_drop_force;   /* 0x0064bcb8 */
extern float sfx_scorch_time;   /* 0x0064bcdc */
extern float sfx_wake_time;   /* 0x0064bce0 */
extern particle_force sfx_unused_force;   /* 0x0064bce8 */
extern ushort shadows_ray_count;   /* 0x0064bd0c */
extern uint shadows_ray_frame;   /* 0x0064bd10 */
extern bool sm_Fading;   /* 0x0064bd18 */
extern char sm_NumPausedSongs;   /* 0x0064bd1c */
extern bool sm_ChoiceChanged;   /* 0x0064bd20 */
extern bool sm_Started;   /* 0x0064bd24 */
extern songmgr_song sm_NewLevelSong;   /* 0x0064bd28 */
extern songmgr_box_info sm_BoxInfo;   /* 0x0064bd50 */
extern float sm_Timer;   /* 0x0064bd80 */
extern uchar sm_CounterIndex;   /* 0x0064bd84 */
extern songmgr_song sm_CurrentSong;   /* 0x0064bd88 */
extern bool sm_ChangePending;   /* 0x0064bdac */
extern songmgr_song sm_NextSong;   /* 0x0064bdb0 */
extern uchar sm_FlagValue;   /* 0x0064bdd4 */
extern int sm_LoopTarget;   /* 0x0064bdd8 */
extern uchar sm_FlagIndex;   /* 0x0064bddc */
extern bool sm_JingleRequest;   /* 0x0064bde0 */
extern bool sm_ConditionActive;   /* 0x0064bde4 */
extern songmgr_song sm_LevelSong;   /* 0x0064bde8 */
extern bool sm_JingleStarting;   /* 0x0064be0c */
extern bool sm_ChoiceActive;   /* 0x0064be10 */
extern songmgr_paused sm_PausedSongs[8];   /* 0x0064be18 */
extern bool sm_NewLevelSongPending;   /* 0x0064be98 */
extern int sm_CounterLimit;   /* 0x0064be9c */
extern bool sm_CountingLoops;   /* 0x0064bea0 */
extern byte BYTE_0064bea4;   /* 0x0064bea4 */
extern bool sm_ChoiceWasActive;   /* 0x0064bea8 */
extern byte BYTE_0064beac;   /* 0x0064beac */
extern songmgr_song sm_BaseSong;   /* 0x0064beb0 */
extern bool sm_JingleEnded;   /* 0x0064bed4 */
extern bool sm_JinglePlaying;   /* 0x0064bed8 */
extern byte BYTE_0064bedc;   /* 0x0064bedc */
extern songmgr_song sm_JingleSong;   /* 0x0064bee0 */
extern float sm_TimerLimit;   /* 0x0064bf04 */
extern songmgr_box_info sm_DefaultBoxInfo;   /* 0x0064bf08 */
extern int sm_StartLoop;   /* 0x0064bf38 */
extern bool sm_Playing;   /* 0x0064bf3c */
extern songmgr_stack_entry sm_Stack[8];   /* 0x0064bf40 */
extern uchar sm_StackPtr;   /* 0x0064c020 */
extern bool sm_FadingOut;   /* 0x0064c024 */
extern songmgr_song sm_ChosenSong;   /* 0x0064c028 */
extern bool sm_BoxRequest;   /* 0x0064c04c */
extern songmgr_song sm_BoxSong;   /* 0x0064c050 */
extern bool sm_TimerActive;   /* 0x0064c074 */
extern byte SpeechDisabled;   /* 0x0064c078 */
extern byte SpeechPaused;   /* 0x0064c07c */
extern byte SpeechQueueFree;   /* 0x0064c080 */
extern void *SpeechRAM;   /* 0x0064c084 */
extern float SpeechVolume;   /* 0x0064c088 */
extern uint SpeechStreams[8];   /* 0x0064c090 */
extern float SpeechVolumeScale;   /* 0x0064c0b0 */
extern short SpeechSlot;   /* 0x0064c0b4 */
extern byte SpeechLocked;   /* 0x0064c0b8 */
extern byte SpeechQueueWrite;   /* 0x0064c0bc */
extern byte SpeechQueueRead;   /* 0x0064c0c0 */
extern byte SpeechPlaying;   /* 0x0064c0c4 */
extern byte SpeechStreamVolumes[8];   /* 0x0064c0c8 */
extern int SpeechPackageHandle;   /* 0x0064c0d0 */
extern ushort SpeechPlayingId;   /* 0x0064c0d4 */
extern float SpeechBaseVolume;   /* 0x0064c0d8 */
extern float SpeechDelay;   /* 0x0064c0dc */
extern float SpeechFade;   /* 0x0064c0e0 */
extern speech_queue_entry SpeechQueue[16];   /* 0x0064c0e8 */
extern int tanim_count;   /* 0x0064c1a8 */
extern tex_anim *tanim_tab;   /* 0x0064c1ac */
extern tex_anim_palette_cycle tanim_palette_cycles[8];   /* 0x0064c1b0 */
extern ushort text_count;   /* 0x0064c200 */
extern char TextSayBuffer[384];   /* 0x0064c208 */
extern textres_header text_header;   /* 0x0064c388 */
extern ushort *TextIndexTab;   /* 0x0064c3a4 */
extern ushort *TextSayIndexTab;   /* 0x0064c3a8 */
extern float atpt_next_speech_time;   /* 0x0064c3ac */
extern char atpt_step_sounds_2[1];   /* 0x0064c3b0 */
extern ACRAFT_SHADOW_TYPE attackcraft_shadow_types[2];   /* 0x0064c3b8 */
extern float convoy_next_speech_time;   /* 0x0064c3f0 */
extern hal_rgba *shield_col;   /* 0x0064c3f4 */
extern float train_rebel_last_speech;   /* 0x0064c3f8 */
extern float train_last_speech;   /* 0x0064c3fc */
extern bool worlddevastator_cycles_added;   /* 0x0064c400 */
extern char worldobjects_type_loaded[83];   /* 0x0064c408 */
extern char worldobjects_no_dir[1];   /* 0x0064c45c */
extern byte wpn_free_snd_count;   /* 0x0064c460 */
extern hal_vec3 wpn_hit_ahead_ray;   /* 0x0064c468 */
extern byte wpn_free_snd_slots[4];   /* 0x0064c474 */
extern ushort *WeaponPowerTab;   /* 0x0064c478 */
extern ray_hit wpn_hit_ahead_hit;   /* 0x0064c480 */
extern SND_EMITTER wpn_laser_snds[4];   /* 0x0064c4a8 */
extern hob_object *wpn_models[15];   /* 0x0064c5b8 */
extern byte wpn_laser_phase;   /* 0x0064c5f4 */
extern ushort wpn_tie_bomb_mat;   /* 0x0064c5f8 */
extern byte wpn_missile_num_free_slots;   /* 0x0064c600 */
extern SND_EMITTER wpn_missile_snd_slots[4];   /* 0x0064c608 */
extern byte wpn_missile_free_slots[4];   /* 0x0064c718 */
extern char **lngm_lines;   /* 0x0064c71c */
extern char *lngm_text;   /* 0x0064c720 */
extern int lngm_loaded;   /* 0x0064c724 */
extern uint lngm_num_lines;   /* 0x0064c728 */
extern void **NonGridObjects;   /* 0x0064c72c */
extern int NonGridObjects_num;   /* 0x0064c730 */
extern int cached_tiles_num;   /* 0x0064c734 */
extern world_sorted_tile *world_scan_tiles[256][256];   /* 0x0064c738, 64 by 64 in the original, as are the two of the heights */
extern int world_scan_x0;   /* 0x00650738 */
extern int world_scan_z0;   /* 0x0065073c */
extern ushort sorted_pool_num;   /* 0x00650740 */
extern float world_view_dist_cam_y_hi;   /* 0x00650744 */
extern float world_view_dist_cam_y_lo;   /* 0x00650748 */
extern float world_view_cam_y_lo;   /* 0x0065074c */
extern short world_scan_min_x[272];   /* 0x00650750, 80 in the original */
extern float world_view_cam_y_hi;   /* 0x006507f0 */
extern float world_view_scale;   /* 0x006507f4 */
extern short world_scan_max_x[272];   /* 0x006507f8, 80 in the original */
extern hal_vec3 world_view_volume[5];   /* 0x00650898 */
extern int world_scan_width;   /* 0x006508d4 */
extern int world_scan_height;   /* 0x006508d8 */
extern float *world_lod_dists;   /* 0x006508dc */
extern char world_scan_max_height[256][256];   /* 0x006508e0 */
extern char world_scan_min_height[256][256];   /* 0x006518e0 */
extern float world_split_dist2;   /* 0x006528e4 */
extern ushort water_grid[16];   /* 0x006528e8 */
extern water_tex_anim water_tex_anims[16];   /* 0x00652908 */
extern float water_wave_amplitude;   /* 0x00652a48 */
extern float water_wave_phase_z;   /* 0x00652a4c */
extern tile_cache_tile water_tiles[4];   /* 0x00652a50 */
extern float water_wave_phase_x;   /* 0x00652d30 */
extern byte water_enabled;   /* 0x00652d34 */
extern int water_tile_count;   /* 0x00652d38 */
extern byte water_bank;   /* 0x00652d3c */
extern float water_wave_speed_x;   /* 0x00652d40 */
extern float water_wave_speed_z;   /* 0x00652d44 */
extern hmp_tile water_wave_tiles[2][4];   /* 0x00652d48 */
extern float water_wave_sin[8];   /* 0x00652e38 */
extern sbyte *hmap_buffer_t[2];   /* 0x00652e58 */
extern byte water_tex_anim_order[16];   /* 0x00652e60 */
extern struct world_hmap water_hmap;   /* 0x00652e70 */
extern int water_tex_anim_count;   /* 0x00652ec8 */
extern int water_tile_peak;   /* 0x00652ecc */
extern byte FileCopyBuffer[50];   /* 0x00652ed0 */
extern char PlayerFilePath[50];   /* 0x00652f08 */
extern char DeleteFilePath[50];   /* 0x00652f40 */
extern char BackupFilePath[50];   /* 0x00652f78 */
extern bool PlayerLoaded;   /* 0x00652fac */
extern char VDEVICE[64];   /* 0x00652fb0 */
extern uchar FettStartScreen;   /* 0x00653004 */
extern bool FettShutDown;   /* 0x00653008 */
extern layer video_tile_layer;   /* 0x00653028 */
extern hal_view video_tile_view;   /* 0x00653058 */
extern bool video_tile_layer_created;   /* 0x006530b4 */
extern LecShare_ServiceTable *game_lecshare;   /* 0x006530b8 */
extern char *game_module_config;   /* 0x006530bc */
extern char LastExplanationObject[100];   /* 0x006530c0 */
extern char ExplanationOffName[1];   /* 0x00653124 */
extern char ExplanationNullName[1];   /* 0x00653128 */
extern char ExplanationEmptyText[1];   /* 0x0065312c */
extern LPDIRECTINPUTDEVICE2A pc_cifr_device2;   /* 0x00653130 */
extern LPDIRECTINPUTDEVICEA pc_cifr_device;   /* 0x00653134 */
extern float pc_cifr_axis_duration_x;   /* 0x00653138 */
extern float pc_cifr_axis_duration_y;   /* 0x0065313c */
extern byte pc_cifr_effect_started[19];   /* 0x00653140 */
extern cifr_project pc_cifr_project;   /* 0x00653158 */
extern int lv0_step1_done;   /* 0x00653a58 */
extern int lv0_step2_done;   /* 0x00653a5c */
extern int lv0_step3_done;   /* 0x00653a60 */
extern int lv0_step4_done;   /* 0x00653a64 */
extern int lv0_step5_done;   /* 0x00653a68 */
extern int lv0_step6_done;   /* 0x00653a6c */
extern int lv0_step_waiting;   /* 0x00653a70 */
extern int lv1_ended;   /* 0x00653a74 */
extern int lv1_unused;   /* 0x00653a78 */
extern int lv1_said_DA12C03;   /* 0x00653a7c */
extern int lv2_camera_01_started;   /* 0x00653a80 */
extern int lv2_camera_02_started;   /* 0x00653a84 */
extern int lv2_camera_03_started;   /* 0x00653a88 */
extern int lv3_failed;   /* 0x00653a8c */
extern int lv3_friendlies_lost;   /* 0x00653a90 */
extern int lv4_cm14i27_done;   /* 0x00653a94 */
extern int lv4_cm15i10_ready;   /* 0x00653a98 */
extern int lv4_ywing_tres_done;   /* 0x00653a9c */
extern int lv4_da15i07_done;   /* 0x00653aa0 */
extern int lv4_ywing_uno_ready;   /* 0x00653aa4 */
extern int lv4_objective3_done;   /* 0x00653aa8 */
extern int lv4_failed;   /* 0x00653aac */
extern int lv4_ywing_dos_done;   /* 0x00653ab0 */
extern int lv5_completed;   /* 0x00653ab4 */
extern int lv5_failed;   /* 0x00653ab8 */
extern int lv7_shuttle_cam_done;   /* 0x00653abc */
extern int lv7_cam1c_done;   /* 0x00653ac0 */
extern int lv7_wedge_cam_done;   /* 0x00653ac4 */
extern int lv7_cam1_done;   /* 0x00653ac8 */
extern int lv7_cam2_done;   /* 0x00653acc */
extern int lv8_transport_warn_done;   /* 0x00653ad0 */
extern int lv8_train_warn_done;   /* 0x00653ad4 */
extern int lv8_music_update_on;   /* 0x00653ad8 */
extern float lv8_music_hold_timer;   /* 0x00653adc */
extern int lv8_fail_done;   /* 0x00653ae0 */
extern int lv8_music_alert;   /* 0x00653ae4 */
extern int lv8_win_done;   /* 0x00653ae8 */
extern int lv9_shuttle_warn3_done;   /* 0x00653aec */
extern int lv9_shuttle_warn1_done;   /* 0x00653af0 */
extern int lv9_fail_done;   /* 0x00653af4 */
extern int lv9_shuttle_warn2_done;   /* 0x00653af8 */
extern int lv9_friendlies_lost;   /* 0x00653afc */
extern int lvb_shuttle_win_done;   /* 0x00653b00 */
extern int lvb_win_done;   /* 0x00653b04 */
extern int lvb_music_song;   /* 0x00653b08 */
extern int lvb_turret1_on_done;   /* 0x00653b0c */
extern int lvb_music_started;   /* 0x00653b10 */
extern float lvb_music_hold_timer;   /* 0x00653b14 */
extern int lvb_speech_busy;   /* 0x00653b18 */
extern int lvb_atpt_near_done;   /* 0x00653b1c */
extern int lvb_win_music;   /* 0x00653b20 */
extern int lvb_music_next;   /* 0x00653b24 */
extern int lvb_turret0_on_done;   /* 0x00653b28 */
extern int lvb_said_LU00R12;   /* 0x00653b2c */
extern int lvb_objective1_done;   /* 0x00653b30 */
extern int lvb_facility_cam_done;   /* 0x00653b34 */
extern int lvb_said_IV32I04;   /* 0x00653b38 */
extern int lvb_objective3_done;   /* 0x00653b3c */
extern int lvb_said_LU32I08;   /* 0x00653b40 */
extern int lvb_facility_win_done;   /* 0x00653b44 */
extern float lvc_music_hold_timer;   /* 0x00653b48 */
extern int lvc_music_update_on;   /* 0x00653b4c */
extern int lvc_music_alert;   /* 0x00653b50 */
extern int lvd_camera01_done;   /* 0x00653b54 */
extern int lve_said_MS35I11;   /* 0x00653b58 */
extern int lve_said_MS35I12;   /* 0x00653b5c */
extern int lve_said_MS35I10;   /* 0x00653b60 */
extern int lve_said_MS35I08;   /* 0x00653b64 */
extern int lve_said_MS35I06;   /* 0x00653b68 */
extern int lve_speech_busy;   /* 0x00653b6c */
extern int lve_said_GP00R13;   /* 0x00653b70 */
extern int lve_said_GP35I03;   /* 0x00653b74 */
extern int lve_said_LU00R04;   /* 0x00653b78 */
extern int lve_said_LU35I04;   /* 0x00653b7c */
extern int lve_said_LU35I02;   /* 0x00653b80 */
extern int lve_seerdon_cam_done;   /* 0x00653b84 */
extern int lve_said_GP35I02;   /* 0x00653b88 */
extern int lve_said_GP35I01;   /* 0x00653b8c */
extern int lve_objective3_done;   /* 0x00653b90 */
extern int lvf_counter2_said;   /* 0x00653b94 */
extern int lvf_end_done;   /* 0x00653b98 */
extern float lvf_music_hold;   /* 0x00653b9c */
extern int lvf_music_song;   /* 0x00653ba0 */
extern int lvf_dev_south_said;   /* 0x00653ba4 */
extern int lvg_end_jingle_done;   /* 0x00653ba8 */
extern int lvg_intro_said;   /* 0x00653bac */
extern int lvg_fail_flag20_done;   /* 0x00653bb0 */
extern int lvg_fail_flag22_done;   /* 0x00653bb4 */
extern int lvg_end_done;   /* 0x00653bb8 */
extern int lvg_music_song;   /* 0x00653bbc */
extern int lvg_above_ceiling_done;   /* 0x00653bc0 */
extern int lvg_fail_flag21_done;   /* 0x00653bc4 */
extern int lvi_fail_done;   /* 0x00653bc8 */
extern int lvi_cutscene_done;   /* 0x00653bcc */
extern int lvi_music_song;   /* 0x00653bd0 */
extern int lvi_win_done;   /* 0x00653bd4 */
extern int lvk_ended;   /* 0x00653bd8 */
extern video_sprite video_sprites[10];   /* 0x00653be0 */
extern int video_sprites_dirty;   /* 0x00656750 */
extern int video_sprite_timer;   /* 0x00656754 */
extern int video_sprite_startups;   /* 0x00656758 */
extern hal_lock_info lockInfo;   /* 0x00657b60 */
extern ushort video_fb_width;   /* 0x00657b7c */
extern LecShare_ServiceTable *rogue_video_lecshare;   /* 0x00657b80 */
extern byte video_gamma_ramp[256];   /* 0x00657b88 */
extern ushort video_fb_height;   /* 0x00657c88 */
extern char *rogue_video_module_config;   /* 0x00657cb0 */
extern HANDLE video_lock_mutex;   /* 0x00657cb4 */
extern int video_fb_locked;   /* 0x00657cb8 */
extern byte video_buffer_in_use;   /* 0x00657cbc */
extern int video_lock_count;   /* 0x00657cc4 */
extern int rogue_joystick_rx;   /* 0x00657cc8 */
extern int rogue_joystick_prev_ry;   /* 0x00657ccc */
extern int rogue_joystick_pov;   /* 0x00657cd0 */
extern int rogue_joystick_ry;   /* 0x00657cd4 */
extern int rogue_joystick_prev_rx;   /* 0x00657cd8 */
extern LecShare_ServiceTable *rogue_joystick_lecshare;   /* 0x00657cdc */
extern int rogue_joystick_x;   /* 0x00657ce0 */
extern int rogue_joystick_y;   /* 0x00657ce4 */
extern int rogue_joystick_z;   /* 0x00657ce8 */
extern int rogue_joystick_rz;   /* 0x00657cec */
extern int rogue_joystick_prev_z;   /* 0x00657cf0 */
extern int rogue_joystick_prev_x;   /* 0x00657cf4 */
extern int rogue_joystick_prev_y;   /* 0x00657cf8 */
extern gsys_joystate *rogue_joystick_state;   /* 0x00657cfc */
extern uint rogue_joystick_buttons;   /* 0x00657d00 */
extern char *rogue_joystick_module_config;   /* 0x00657d04 */
extern int rogue_joystick_prev_rz;   /* 0x00657d08 */
extern int rogue_joystick_use_count;   /* 0x00657d0c */
extern LecShare_ServiceTable *rogue_keyboard_lecshare;   /* 0x00657d10 */
extern rogue_keyboard_event rogue_keyboard_queue[256];   /* 0x00657d18 */
extern byte rogue_keyboard_vkey_state[256];   /* 0x00658518 */
extern gsys_keystate *rogue_keyboard_state;   /* 0x00658618 */
extern char *rogue_keyboard_module_config;   /* 0x0065861c */
extern byte rogue_keyboard_keydown[256];   /* 0x00658620 */
extern int rogue_keyboard_queue_write;   /* 0x00658720 */
extern int rogue_keyboard_queue_read;   /* 0x00658724 */
extern int rogue_keyboard_use_count;   /* 0x00658728 */
extern bitmap *rogue_mouse_shape_bitmap;   /* 0x00658734 */
extern gsys_mousestate *rogue_mouse_state;   /* 0x00658738 */
extern bitmap_services *rogue_mouse_bitmap;   /* 0x00658740 */
extern LecShare_ServiceTable *rogue_mouse_lecshare;   /* 0x00658744 */
extern int rogue_mouse_new_z;   /* 0x0065874c */
extern int rogue_mouse_last_x;   /* 0x00658750 */
extern int rogue_mouse_new_y;   /* 0x00658754 */
extern int rogue_mouse_last_z;   /* 0x00658758 */
extern int rogue_mouse_wait_y;   /* 0x0065875c */
extern int rogue_mouse_last_y;   /* 0x00658764 */
extern int rogue_mouse_new_x;   /* 0x00658768 */
extern char *rogue_mouse_module_config;   /* 0x0065876c */
extern uint rogue_mouse_wait_buttons;   /* 0x00658770 */
extern int INT_00658774;   /* 0x00658774 */
extern int rogue_mouse_wait_x;   /* 0x00658778 */
extern video_services *rogue_mouse_video;   /* 0x0065877c */
extern sprite_services *rogue_mouse_sprite;   /* 0x00658780 */
extern int rogue_mouse_ready;   /* 0x00658784 */
extern int rogue_mouse_in_sprite_call;   /* 0x00658788 */
extern int rogue_mouse_moved;   /* 0x0065878c */
extern int rogue_mouse_hot_x;   /* 0x00658790 */
extern int rogue_mouse_hot_y;   /* 0x00658794 */
extern int rogue_mouse_visible[16];   /* 0x00658798 */
extern int rogue_mouse_visible_top;   /* 0x006587d8 */
extern int rogue_mouse_use_count;   /* 0x006587dc */
extern int rogue_mouse_x;   /* 0x006587e0 */
extern int rogue_mouse_y;   /* 0x006587e4 */
extern uint rogue_mouse_buttons;   /* 0x006587e8 */
extern uint rogue_mouse_buttons_held;   /* 0x006587ec */
extern int rogue_mouse_z;   /* 0x006587f0 */
extern int INT_006587f4;   /* 0x006587f4 */
extern int INT_006587f8;   /* 0x006587f8 */
extern int rogue_mouse_pointer_sprite;   /* 0x00658800 */
extern int rogue_mouse_used;   /* 0x00658804 */
extern int rogue_mouse_shape_sprite;   /* 0x00658808 */
extern int rogue_mouse_image_sprite;   /* 0x0065880c */
extern int rogue_mouse_prev_x;   /* 0x00658810 */
extern int rogue_mouse_prev_y;   /* 0x00658814 */
extern int rogue_mouse_prev_z;   /* 0x00658818 */
extern LecShare_ServiceTable *rogue_memory_lecshare;   /* 0x0065881c */
extern char *rogue_memory_module_config;   /* 0x00658820 */
extern int rogue_memory_usage;   /* 0x00658824 */
extern int rogue_memory_log_count;   /* 0x00658828 */
extern int use_rogue_video;   /* 0x00658830 */
extern int use_rogue_memory;   /* 0x00658834 */
extern int use_rogue_mouse;   /* 0x00658838 */
extern int use_rogue_keyboard;   /* 0x0065883c */
extern int use_rogue_joystick;   /* 0x00658840 */
extern clami_constant *rogue_script_constants;   /* 0x00658844 */
extern char main_override_config[256];   /* 0x00658848 */
extern char fett_main_override_config[256];   /* 0x00658948 */
extern char ViewHistoryFiles[10][64];   /* 0x00658a50 */
extern char StartupViewDir[200];   /* 0x00658cd8 */
extern int DebugBoxShown;   /* 0x00658da4 */
extern char StartupViewFile[64];   /* 0x00658da8 */
extern int EditorEnabled;   /* 0x00658df0 */
extern int EditMode;   /* 0x00658df4 */
extern int QuitRequested;   /* 0x00658df8 */
extern int MouseDisabled;   /* 0x00658dfc */
extern int mouse_deselect;   /* 0x00658e00 */
extern int FullRefreshCount;   /* 0x00658e04 */
extern bitmap *display_bitmap;   /* 0x00658e08 */
extern bitmap_clip_rect PendingRefresh;   /* 0x00658e0c */
extern int FrameCount;   /* 0x00658e1c */
extern int TimeMs;   /* 0x00658e20 */
extern int TimeFraction;   /* 0x00658e24 */
extern int LastTicks;   /* 0x00658e28 */
extern int mouse_x;   /* 0x00658e2c */
extern int mouse_y;   /* 0x00658e30 */
extern int mouse_z;   /* 0x00658e34 */
extern uint mouse_b;   /* 0x00658e38 */
extern uint prev_mouse_b;   /* 0x00658e3c */
extern int keyboard_key;   /* 0x00658e40 */
extern int keyboard_scancode;   /* 0x00658e44 */
extern int joystick_x;   /* 0x00658e48 */
extern int joystick_y;   /* 0x00658e4c */
extern int joystick_z;   /* 0x00658e50 */
extern int joystick_xrot;   /* 0x00658e54 */
extern int joystick_yrot;   /* 0x00658e58 */
extern int joystick_zrot;   /* 0x00658e5c */
extern int joystick_pov;   /* 0x00658e60 */
extern int joystick_b;   /* 0x00658e64 */
extern int startup_disk;   /* 0x00658e68 */
extern char *ViewCurrentDir;   /* 0x00658e6c */
extern char *ViewCurrentFile;   /* 0x00658e70 */
extern uint ViewFlags;   /* 0x00658e74 */
extern char ViewHistoryDirs[10][200];   /* 0x00658e78 */
extern byte DebugBoxEnabled;   /* 0x00659648 */
extern int ViewHistoryOldest;   /* 0x0065964c */
extern int prev_mouse_x;   /* 0x00659650 */
extern int prev_mouse_y;   /* 0x00659654 */
extern int prev_joystick_x;   /* 0x00659658 */
extern int prev_joystick_y;   /* 0x0065965c */
extern char StartupSettingsDir[1];   /* 0x00659660 */
extern char StartupScriptDir[1];   /* 0x00659664 */
extern int obj_DragStartX;   /* 0x00659670 */
extern int obj_DragStartY;   /* 0x00659674 */
extern int obj_DragStartWidth;   /* 0x00659678 */
extern int obj_DragStartHeight;   /* 0x0065967c */
extern char obj_LastFindName[100];   /* 0x00659680 */
extern LecShare_ServiceTable *obj_LecShare;   /* 0x006596e4 */
extern int obj_DragMouseX;   /* 0x006596e8 */
extern obj_object_type obj_ObjectTypes[20];   /* 0x006596f0 */
extern int obj_DragMouseY;   /* 0x006597e0 */
extern int obj_ObjectTypeKeys[20];   /* 0x006597e8 */
extern char *obj_ModuleConfig;   /* 0x00659838 */
extern char obj_SelectItemText[200];   /* 0x00659840 */
extern int obj_SelectListSelected;   /* 0x00659908 */
extern int obj_DragStartHitpoly[8];   /* 0x00659910 */
extern char *obj_ObjectTypeNames[20];   /* 0x00659930 */
extern int obj_NumObjects;   /* 0x00659984 */
extern int obj_NumObjectTypes;   /* 0x00659988 */
extern swe_object *obj_CurrentObject;   /* 0x0065998c */
extern swe_object *obj_HiliteObject;   /* 0x00659990 */
extern int obj_Loading;   /* 0x00659994 */
extern swe_object *obj_ReportUnfound;   /* 0x00659998 */
extern int obj_MouseValid;   /* 0x0065999c */
extern int obj_LastMouseTime;   /* 0x006599a0 */
extern animres_services swe_link_animres;   /* 0x006599b0 */
extern list_header swe_link_local_links;   /* 0x006599d0 */
extern LecShare_ServiceTable *swe_link_lecshare;   /* 0x006599e0 */
extern list_header swe_link_index;   /* 0x006599e8 */
extern char *swe_link_module_config;   /* 0x006599f8 */
extern byte swe_link_first_chars[65536];   /* 0x00659a00 */
extern list_header swe_link_user_index;   /* 0x00669a00 */
extern uint swe_link_debug_flags;   /* 0x00669a10 */
extern int swe_link_last_owner;   /* 0x00669a14 */
extern int swe_link_hilite_owner;   /* 0x00669a18 */
extern int swe_link_hilite_changed;   /* 0x00669a1c */
extern link *swe_link_hilite_link;   /* 0x00669a20 */
extern char *swe_link_last_char;   /* 0x00669a24 */
extern int swe_link_cell_offset;   /* 0x00669a28 */
extern int swe_debug_module;   /* 0x00669a30 */
extern LecShare_ServiceTable *swe_debug_lecshare;   /* 0x00669a34 */
extern char *swe_debug_module_names[20];   /* 0x00669a38 */
extern debug_services *swe_debug_modules[20];   /* 0x00669a88 */
extern void *swe_debug_window;   /* 0x00669ad8 */
extern int swe_debug_show;   /* 0x00669adc */
extern char *swe_debug_module_config;   /* 0x00669ae0 */
extern int swe_debug_window_x;   /* 0x00669ae8 */
extern int swe_debug_window_y;   /* 0x00669aec */
extern int swe_debug_window_width;   /* 0x00669af0 */
extern int swe_debug_window_height;   /* 0x00669af4 */
extern int swe_debug_num_modules;   /* 0x00669af8 */
extern LecShare_ServiceTable *swe_anim_lecshare;   /* 0x00669b00 */
extern char swe_anim_line[200];   /* 0x00669b08 */
extern char *swe_anim_module_config;   /* 0x00669bd0 */
extern bitmap *swe_anim_draw_bitmap;   /* 0x00669bd4 */
extern void *swe_anim_blit_table;   /* 0x00669bd8 */
extern char swe_scroll_line[5000];   /* 0x00669be0 */
extern LecShare_ServiceTable *swe_scroll_lecshare;   /* 0x0066af68 */
extern char *swe_scroll_module_config;   /* 0x0066af6c */
extern swe_scroll *swe_scroll_properties_object;   /* 0x0066af70 */
extern uint swe_mapnode_keys;   /* 0x0066afa0 */
extern char swe_map_line[80];   /* 0x0066afa8 */
extern int swe_map_count;   /* 0x0066c330 */
extern char swe_mapnode_line[200];   /* 0x0066c338 */
extern list_header swe_mapnode_list;   /* 0x0066c530 */
extern swe_mapnode_node *swe_mapnode_choose_node;   /* 0x0066c540 */
extern LecShare_ServiceTable *swe_mapnode_lecshare;   /* 0x0066c544 */
extern char *swe_mapnode_module_config;   /* 0x0066c548 */
extern swe_mapnode_node *swe_mapnode_properties_node;   /* 0x0066c54c */
extern list_header swe_map_list;   /* 0x0066c550 */
extern swe_mapnode_map *swe_map_properties_map;   /* 0x0066c560 */
extern int swe_mapnode_count;   /* 0x0066c564 */
extern char swe_map_view_dir[200];   /* 0x0066c598 */
extern char swe_map_view_file[64];   /* 0x0066c660 */
extern int swe_mapnode_justify;   /* 0x0066c6a0 */
extern int swe_mapnode_text_x_offset;   /* 0x0066c6a4 */
extern int swe_mapnode_text_y_offset;   /* 0x0066c6a8 */
extern int swe_map_reading_view;   /* 0x0066c6ac */
extern LecShare_ServiceTable *swe_radio_lecshare;   /* 0x0066c6b8 */
extern char swe_radio_token[5000];   /* 0x0066c6c0 */
extern char swe_radio_line[5000];   /* 0x0066da48 */
extern char *swe_radio_module_config;   /* 0x0066edd0 */
extern swe_radio *swe_radio_properties_object;   /* 0x0066edd4 */
extern LecShare_ServiceTable *swe_arrow_lecshare;   /* 0x0066edf0 */
extern char swe_arrow_line[200];   /* 0x0066edf8 */
extern swe_arrow *swe_arrow_properties_object;   /* 0x00670180 */
extern char *swe_arrow_module_config;   /* 0x00670184 */
extern LecShare_ServiceTable *swe_string_lecshare;   /* 0x00670198 */
extern char swe_string_line[200];   /* 0x006701a0 */
extern char *swe_string_module_config;   /* 0x00670268 */
extern char swe_text_line[5000];   /* 0x00670278 */
extern char swe_text_token[5000];   /* 0x00671600 */
extern LecShare_ServiceTable *swe_text_lecshare;   /* 0x00672988 */
extern int swe_text_source_type;   /* 0x0067298c */
extern char *swe_text_module_config;   /* 0x00672990 */
extern swe_text *swe_text_properties_object;   /* 0x00672994 */
extern int swe_text_form_dummy;   /* 0x00672998 */
extern int swe_graphic_drag_x;   /* 0x006729c0 */
extern int swe_graphic_drag_start_x;   /* 0x006729c4 */
extern LecShare_ServiceTable *swe_graphic_lecshare;   /* 0x006729c8 */
extern bitmap_clip_rect swe_graphic_drag_src;   /* 0x006729d0 */
extern int swe_graphic_drag_start_y;   /* 0x006729e0 */
extern swe_graphic_cache_entry swe_graphic_cache[200];   /* 0x006729e8 */
extern bitmap_clip_rect swe_graphic_drag_object;   /* 0x006a5ca8 */
extern char swe_graphic_import_pattern_text[20][20];   /* 0x006a5cb8 */
extern swe_graphic *swe_graphic_properties_object;   /* 0x006a5e48 */
extern char *swe_graphic_module_config;   /* 0x006a5e4c */
extern int swe_graphic_drag_y;   /* 0x006a5e50 */
extern int swe_graphic_form_dummy;   /* 0x006a5e54 */
extern char swe_graphic_import_dir[200];   /* 0x006a5e58 */
extern char swe_graphic_import_file[64];   /* 0x006a5f20 */
extern bitmap_color_box_entry *swe_graphic_color_table;   /* 0x006a5f60 */
extern int swe_graphic_cache_count;   /* 0x006a5f64 */
extern LecShare_ServiceTable *swe_dirtyrect_lecshare;   /* 0x006a5f78 */
extern virtherc_services *swe_dirtyrect_virtherc;   /* 0x006a5f7c */
extern bitmap_clip_rect dirty_rects[50];   /* 0x006a5f80 */
extern char *swe_dirtyrect_module_config;   /* 0x006a62b0 */
extern int num_dirty_rects;   /* 0x006a62b4 */
extern uint swe_dirtyrect_debug_flags;   /* 0x006a62b8 */
extern sou_sound sou_sounds[256];   /* 0x006a62c0 */
extern int anm_blit_x;   /* 0x006a6ac0 */
extern int anm_blit_y;   /* 0x006a6ac4 */
extern dbs_database *dbs_database_cache[3];   /* 0x006a6ac8 */
extern int dbs_cache_enabled;   /* 0x006a6ad4 */
extern int dbs_cache_bypass_count;   /* 0x006a6ad8 */
extern char dbs_index_dir[200];   /* 0x006a6ae0 */
extern char dbs_index_file[64];   /* 0x006a6ba8 */
extern char SortKeyBuffer[10000];   /* 0x006a6be8 */
extern char CompareBuffer[10000];   /* 0x006a92f8 */
extern char FieldBuffer[10000];   /* 0x006aba08 */
extern char ProcessDir[200];   /* 0x006ae118 */
extern char ProcessFile[64];   /* 0x006ae1e0 */
extern char ProcessOutDir[200];   /* 0x006ae220 */
extern char ProcessOutFile[64];   /* 0x006ae2e8 */
extern char ProcessOutPath[264];   /* 0x006ae328 */
extern char MessageText[200];   /* 0x006ae438 */
extern char FilterPatterns[20][20];   /* 0x006ae500 */
extern wor_state wor;   /* 0x006ae690 */
extern char ViewLine[200];   /* 0x006ae960 */
extern char ScriptDir[200];   /* 0x006aea28 */
extern char ScriptFile[64];   /* 0x006aeaf0 */
extern char SettingsDir[200];   /* 0x006aeb30 */
extern char SettingsFile[64];   /* 0x006aebf8 */
extern char ViewDir[200];   /* 0x006aec38 */
extern char ViewFile[64];   /* 0x006aed00 */
extern char ObjectDir[200];   /* 0x006aed40 */
extern char ObjectFile[64];   /* 0x006aee08 */
extern char CursorDir[200];   /* 0x006aee48 */
extern char CursorFile[64];   /* 0x006aef10 */
extern char FontDir[10][200];   /* 0x006aef50 */
extern char FontFile[10][64];   /* 0x006af720 */
extern char FontPath[10][264];   /* 0x006af9a0 */
extern char IndexDir[200];   /* 0x006b03f0 */
extern char IndexFile[64];   /* 0x006b04b8 */
extern char ChooseRecordText[101];   /* 0x006b0510 */
extern dbs_database *ChooseDatabase;   /* 0x006b0578 */
extern char ChooseFieldText[101];   /* 0x006b0580 */
extern int ToolsMenuKeys[15];   /* 0x006b05e8 */
extern void *MenuBarWindow;   /* 0x006b0624 */
extern void *EditorWindow;   /* 0x006b0628 */
extern void *EditorFont;   /* 0x006b062c */
extern char EditorWindowTitle[1];   /* 0x006b064c */
extern char MenuBarTitle[1];   /* 0x006b0650 */
extern int animframe_flobdec_flags[100];   /* 0x006b0658 */
extern flobdec_services *animframe_flobdec[100];   /* 0x006b07e8 */
extern uint animframe_flobdec_ids[100];   /* 0x006b0978 */
extern char *animframe_module_config;   /* 0x006b0b08 */
extern uint animframe_fade_palette[256];   /* 0x006b0b10 */
extern uint animframe_debug_flags;   /* 0x006b0f10 */
extern int animframe_num_flobdec;   /* 0x006b0f14 */
extern byte *animframe_overlay_buffer;   /* 0x006b0f18 */
extern byte *animframe_preload_buffer;   /* 0x006b0f1c */
extern int animframe_overlay_size;   /* 0x006b0f20 */
extern int animframe_preload_size;   /* 0x006b0f24 */
extern int animframe_preload_used;   /* 0x006b0f28 */
extern uint animframe_fade_steps;   /* 0x006b0f2c */
extern int animframe_preload_last_chunk;   /* 0x006b0f30 */
extern int animframe_preload_first_word;   /* 0x006b0f34 */
extern bitmap_services *animplay_bitmap;   /* 0x006b0f3c */
extern int INT_006b0f40;   /* 0x006b0f40 */
extern int INT_006b0f44;   /* 0x006b0f44 */
extern timer_services *animplay_timer;   /* 0x006b0f48 */
extern char *animplay_module_config;   /* 0x006b0f4c */
extern sound_services *animplay_sound;   /* 0x006b0f50 */
extern uint animplay_debug_flags;   /* 0x006b0f54 */
extern int animplay_sound_started;   /* 0x006b0f58 */
extern memory_services *pageres_memory;   /* 0x006b0f60 */
extern uint pageres_scan_y;   /* 0x006b0f64 */
extern uint pageres_grid_color;   /* 0x006b0f68 */
extern bitmap_services *pageres_bitmap;   /* 0x006b0f6c */
extern LecShare_ServiceTable *pageres_lecshare;   /* 0x006b0f70 */
extern readanim_services *pageres_readanim;   /* 0x006b0f74 */
extern uint pageres_scan_x;   /* 0x006b0f78 */
extern char *pageres_module_config;   /* 0x006b0f7c */
extern pageres_page *pageres_default_page;   /* 0x006b0f80 */
extern char LecShare_CursorName[100];   /* 0x006b0f88 */
extern char LecShare_ConfigBuffer[8192];   /* 0x006b0ff0 */
extern LecShare_Registry LecShare_State;   /* 0x006b2ff0 */
extern int LecShare_CursorIndex;   /* 0x006b4808 */
extern int animplay_last_frame;   /* 0x006b480c */
extern memory_services *bitmap_memory;   /* 0x006b4810 */
extern LecShare_ServiceTable *bitmap_lecshare;   /* 0x006b4814 */
extern char *bitmap_module_config;   /* 0x006b4818 */
extern video_services *bitmap_video;   /* 0x006b481c */
extern memory_services *script_memory;   /* 0x006b4820 */
extern int script_max_threads_option;   /* 0x006b4824 */
extern file_services *script_file;   /* 0x006b4828 */
extern clami_constant *code_constants;   /* 0x006b482c */
extern LecShare_ServiceTable *script_lecshare;   /* 0x006b4830 */
extern clami_native *code_natives;   /* 0x006b4834 */
extern char code_line_buffer[200];   /* 0x006b4838 */
extern int code_num_natives;   /* 0x006b4904 */
extern virtherc_services *script_virtherc;   /* 0x006b4908 */
extern int script_max_code_option;   /* 0x006b490c */
extern char *script_module_config;   /* 0x006b4910 */
extern int code_num_constants;   /* 0x006b4914 */
extern clami_symtable_services *script_symtable;   /* 0x006b4918 */
extern clami_code **code_table;   /* 0x006b491c */
extern clami_thread *thread_table;   /* 0x006b4920 */
extern uint script_debug_flags;   /* 0x006b4924 */
extern int thread_single_step;   /* 0x006b4928 */
extern memory_services *symtable_memory;   /* 0x006b4934 */
extern file_services *symtable_file;   /* 0x006b4938 */
extern int symtable_max_option;   /* 0x006b493c */
extern LecShare_ServiceTable *symtable_lecshare;   /* 0x006b4940 */
extern virtherc_services *symtable_virtherc;   /* 0x006b4944 */
extern char *symtable_module_config;   /* 0x006b4948 */
extern int symtable_used;   /* 0x006b494c */
extern clami_symtable *symtable_table;   /* 0x006b4950 */
extern int clami_symbol_mark;   /* 0x006b4954 */
extern clami_native *clami_natives;   /* 0x006b4958 */
extern clami_constant *clami_constants;   /* 0x006b495c */
extern char *clami_output;   /* 0x006b4960 */
extern int *clami_output_len;   /* 0x006b4964 */
extern int clami_output_max;   /* 0x006b4968 */
extern int clami_popped_state;   /* 0x006b496c */
extern clami_symtable_services *clami_symtab;   /* 0x006b4970 */
extern int clami_compiling;   /* 0x006b4974 */
extern int clami_num_natives;   /* 0x006b4978 */
extern int clami_num_constants;   /* 0x006b497c */
extern int clami_last_error;   /* 0x006b4980 */
extern bitmap_color_box bitmap_color_boxes[256];   /* 0x006b4988 */
extern int bitmap_num_color_boxes;   /* 0x006b8988 */
extern LecShare_ServiceTable *stdfile_lecshare;   /* 0x006b898c */
extern filio_services *stdfile_filio;   /* 0x006b8990 */
extern char *stdfile_module_config;   /* 0x006b8994 */
extern memory_services *streamer_memory;   /* 0x006b8998 */
extern LecShare_ServiceTable *streamer_lecshare;   /* 0x006b899c */
extern filio_services *streamer_filio;   /* 0x006b89a0 */
extern char *streamer_module_config;   /* 0x006b89a4 */
extern int streamer_frame_pending;   /* 0x006b89a8 */
extern memory_services *zfilio_memory;   /* 0x006b89ac */
extern LecShare_ServiceTable *zfilio_lecshare;   /* 0x006b89b0 */
extern virtherc_services *zfilio_virtherc;   /* 0x006b89b4 */
extern char *zfilio_module_config;   /* 0x006b89b8 */
extern memory_services *bundle_memory;   /* 0x006b89c0 */
extern LecShare_ServiceTable *bundle_lecshare;   /* 0x006b89c4 */
extern filio_services *bundle_filio;   /* 0x006b89c8 */
extern virtherc_services *bundle_virtherc;   /* 0x006b89cc */
extern char bundle_search_paths[5][200];   /* 0x006b89d0 */
extern list_header bundle_list;   /* 0x006b8db8 */
extern char *bundle_module_config;   /* 0x006b8dc8 */
extern uint bundle_debug_flags;   /* 0x006b8dcc */
extern char bundle_root_dir[200];   /* 0x006b8dd0 */
extern char bundle_log_path[264];   /* 0x006b8e98 */
extern void *bundle_log_file;   /* 0x006b8fa0 */
extern char bundle_unbundled_dir[200];   /* 0x006b8fa8 */
extern memory_services *cache_memory;   /* 0x006b9078 */
extern int cache_total_used;   /* 0x006b907c */
extern LecShare_ServiceTable *cache_lecshare;   /* 0x006b9080 */
extern list_header cache_handles;   /* 0x006b9088 */
extern filio_services *cache_filio;   /* 0x006b9098 */
extern list_header cache_entries;   /* 0x006b90a0 */
extern virtherc_services *cache_virtherc;   /* 0x006b90b0 */
extern char *cache_module_config;   /* 0x006b90b4 */
extern uint cache_debug_flags;   /* 0x006b90b8 */
extern LecShare_ServiceTable *stdio_lecshare;   /* 0x006b90c0 */
extern char *stdio_module_config;   /* 0x006b90c4 */
extern file_services *directory_file;   /* 0x006b90c8 */
extern LecShare_ServiceTable *directory_lecshare;   /* 0x006b90cc */
extern char *directory_module_config;   /* 0x006b90d0 */
extern memory_services *blocky16_memory;   /* 0x006b9e40 */
extern bitmap_services *blocky16_bitmap;   /* 0x006b9e44 */
extern LecShare_ServiceTable *blocky16_lecshare;   /* 0x006b9e48 */
extern char *blocky16_module_config;   /* 0x006b9e4c */
extern blocky16_blit blocky16_blit_hook;   /* 0x006b9e50 */
extern bitmap *blocky16_frame_bitmap;   /* 0x006b9e54 */
extern ushort *blocky16_cur_pixels;   /* 0x006b9e58 */
extern ushort *blocky16_work_buffer;   /* 0x006b9e5c */
extern int blocky16_table_dst_fields[3];   /* 0x006b9e60 */
extern int blocky16_bitmap_type;   /* 0x006b9e6c */
extern bitmap *blocky16_frame_bitmap1;   /* 0x006b9e70 */
extern bitmap *blocky16_frame_bitmap2;   /* 0x006b9e74 */
extern bitmap *blocky16_frame_bitmap3;   /* 0x006b9e78 */
extern int blocky16_frame_pixels;   /* 0x006b9e7c */
extern void *blocky16_decoded_pixels;   /* 0x006b9e80 */
extern uint bitmap_blit_alpha_src_row[2560];   /* 0x006b9e88 */
extern uint bitmap_blit_alpha_dst_row[2560];   /* 0x006bc688 */
extern int bitmap_blit_alpha_depth;   /* 0x006bee88 */
extern uint bitmap_convert_toggle;   /* 0x006bee8c */
extern int swe_anim_blitting;   /* 0x006bee90 */
extern byte bitmap_fill_rect_alpha_row[5120];   /* 0x006bee98 */
extern uint bitmap_blit_color_src_row[2560];   /* 0x006c0298 */
extern uint bitmap_blit_color_dst_row[2560];   /* 0x006c2a98 */
extern int bitmap_blit_color_depth;   /* 0x006c5298 */
extern memory_services *img_writetga_memory;   /* 0x006c529c */
extern file_services *img_writetga_file;   /* 0x006c52a0 */
extern bitmap_services *img_writetga_bitmap;   /* 0x006c52a4 */
extern LecShare_ServiceTable *img_writetga_lecshare;   /* 0x006c52a8 */
extern char *img_writetga_module_config;   /* 0x006c52ac */
extern memory_services *img_writeauto_memory;   /* 0x006c52b4 */
extern file_services *img_writeauto_file;   /* 0x006c52b8 */
extern LecShare_ServiceTable *img_writeauto_lecshare;   /* 0x006c52bc */
extern char *img_writeauto_module_config;   /* 0x006c52c0 */
extern memory_services *img_readjpeg_memory;   /* 0x006c52c8 */
extern jpeg_error_mgr img_readjpeg_error_mgr;   /* 0x006c52d0 */
extern file_services *img_readjpeg_file;   /* 0x006c5394 */
extern bitmap_services *img_readjpeg_bitmap;   /* 0x006c5398 */
extern LecShare_ServiceTable *img_readjpeg_lecshare;   /* 0x006c539c */
extern char *img_readjpeg_module_config;   /* 0x006c53a0 */
extern memory_services *img_readtga_memory;   /* 0x006c53a8 */
extern file_services *img_readtga_file;   /* 0x006c53ac */
extern bitmap_services *img_readtga_bitmap;   /* 0x006c53b0 */
extern LecShare_ServiceTable *img_readtga_lecshare;   /* 0x006c53b4 */
extern char *img_readtga_module_config;   /* 0x006c53b8 */
extern memory_services *img_readbm_memory;   /* 0x006c53c0 */
extern file_services *img_readbm_file;   /* 0x006c53c4 */
extern bitmap_services *img_readbm_bitmap;   /* 0x006c53c8 */
extern LecShare_ServiceTable *img_readbm_lecshare;   /* 0x006c53cc */
extern char *img_readbm_module_config;   /* 0x006c53d0 */
extern memory_services *img_readgif_memory;   /* 0x006c53d8 */
extern file_services *img_readgif_file;   /* 0x006c53dc */
extern LecShare_ServiceTable *img_readgif_lecshare;   /* 0x006c53e0 */
extern char *img_readgif_module_config;   /* 0x006c53e4 */
extern memory_services *img_readpcx_memory;   /* 0x006c53ec */
extern file_services *img_readpcx_file;   /* 0x006c53f0 */
extern LecShare_ServiceTable *img_readpcx_lecshare;   /* 0x006c53f4 */
extern char *img_readpcx_module_config;   /* 0x006c53f8 */
extern memory_services *fle_flic_memory;   /* 0x006c5400 */
extern file_services *fle_flic_file;   /* 0x006c5404 */
extern LecShare_ServiceTable *fle_flic_lecshare;   /* 0x006c5408 */
extern char *fle_flic_module_config;   /* 0x006c540c */
extern memory_services *img_readilbm_memory;   /* 0x006c5418 */
extern file_services *img_readilbm_file;   /* 0x006c541c */
extern LecShare_ServiceTable *img_readilbm_lecshare;   /* 0x006c5420 */
extern byte img_readilbm_row_buffer[2000];   /* 0x006c5428 */
extern char *img_readilbm_module_config;   /* 0x006c5bf8 */
extern memory_services *img_readauto_memory;   /* 0x006c5c00 */
extern file_services *img_readauto_file;   /* 0x006c5c04 */
extern LecShare_ServiceTable *img_readauto_lecshare;   /* 0x006c5c08 */
extern char *img_readauto_module_config;   /* 0x006c5c0c */
extern short gif_old_code;   /* 0x006c5c20 */
extern short gif_start_code_size;   /* 0x006c5c24 */
extern byte gif_cur_byte;   /* 0x006c5c28 */
extern int gif_first_free_code;   /* 0x006c5c2c */
extern short gif_free_code;   /* 0x006c5c30 */
extern short gif_first_pixel;   /* 0x006c5c34 */
extern byte gif_block[256];   /* 0x006c5c38 */
extern int gif_hash[5003];   /* 0x006c5d38 */
extern file_services *gif_file;   /* 0x006cab64 */
extern short gif_hash_shift;   /* 0x006cab68 */
extern ushort gif_prefix_code;   /* 0x006cab6c */
extern short gif_block_pos;   /* 0x006cab70 */
extern int gif_clear_code;   /* 0x006cab74 */
extern byte gif_stack[5004];   /* 0x006cab78 */
extern int gif_hash_key;   /* 0x006cbf04 */
extern int gif_end_code;   /* 0x006cbf08 */
extern byte *gif_stack_ptr;   /* 0x006cbf0c */
extern short gif_code_size;   /* 0x006cbf10 */
extern short gif_first_byte;   /* 0x006cbf14 */
extern int gif_cleared;   /* 0x006cbf18 */
extern short gif_bit_pos;   /* 0x006cbf1c */
extern short gif_code_table[5003];   /* 0x006cbf20 */
extern short gif_block_size;   /* 0x006ce638 */
extern short gif_max_code;   /* 0x006ce63c */
extern int gif_write_errors;   /* 0x006ce640 */
extern list_header requests;   /* 0x006ce648 */
extern LecShare_ServiceTable *memory_lecshare;   /* 0x006ce658 */
extern char *memory_module_config;   /* 0x006ce65c */
extern int usage;   /* 0x006ce660 */
extern int maximum_usage;   /* 0x006ce664 */
extern char native_printf_queue[20][200];   /* 0x006ce670 */
extern int native_printf_write;   /* 0x006cf610 */
extern int native_printf_pending;   /* 0x006cf614 */
extern uint random_seed;   /* 0x006cf618 */
extern int rle_decode_count;   /* 0x006cf61c */
extern int rle_decode_state;   /* 0x006cf620 */
extern byte rle_decode_value;   /* 0x006cf624 */
extern byte *rle_decode_src;   /* 0x006cf628 */
extern memory_services *polyglot_memory;   /* 0x006cf62c */
extern file_services *polyglot_file;   /* 0x006cf630 */
extern polyglot_context *polyglot_default_context;   /* 0x006cf634 */
extern LecShare_ServiceTable *polyglot_lecshare;   /* 0x006cf638 */
extern char *polyglot_module_config;   /* 0x006cf63c */
extern memory_services *resource_memory;   /* 0x006cf640 */
extern file_services *resource_file;   /* 0x006cf644 */
extern LecShare_ServiceTable *resource_lecshare;   /* 0x006cf648 */
extern char *resource_module_config;   /* 0x006cf64c */
extern memory_services *imagebank_memory;   /* 0x006cf650 */
extern bitmap_services *bitmap_storage;   /* 0x006cf654 */
extern LecShare_ServiceTable *imagebank_lecshare;   /* 0x006cf658 */
extern char *imagebank_module_config;   /* 0x006cf65c */
extern LecShare_ServiceTable *registry_lecshare;   /* 0x006cf660 */
extern char *registry_module_config;   /* 0x006cf664 */
extern char registry_class_software[1];   /* 0x006cf668 */
extern char registry_class_company[1];   /* 0x006cf66c */
extern char registry_class_product[1];   /* 0x006cf670 */
extern char registry_class_version[1];   /* 0x006cf674 */
extern memory_services *timer_memory;   /* 0x006cf678 */
extern int timer_rate;   /* 0x006cf67c */
extern HANDLE timer_event;   /* 0x006cf680 */
extern _JMP_BUF timer_jmpbuf;   /* 0x006cf688 */
extern _JMP_BUF timer_jmpbuf_2;   /* 0x006cf6c8 */
extern int timer_clock;   /* 0x006cf708 */
extern LecShare_ServiceTable *timer_lecshare;   /* 0x006cf70c */
extern int INT_006cf710;   /* 0x006cf710 */
extern int INT_006cf714;   /* 0x006cf714 */
extern timer_entry timer_entries[20];   /* 0x006cf718 */
extern HANDLE timer_thread;   /* 0x006cf998 */
extern char *timer_module_config;   /* 0x006cf99c */
extern HANDLE timer_mutex;   /* 0x006cf9a0 */
extern int timer_time_step;   /* 0x006cf9a4 */
extern DWORD timer_last_ms;   /* 0x006cf9a8 */
extern int INT_006cf9ac;   /* 0x006cf9ac */
extern int timer_ticking;   /* 0x006cf9b0 */
extern int INT_006cf9b4;   /* 0x006cf9b4 */
extern int timer_open_count;   /* 0x006cf9b8 */
extern int timer_suspend_count;   /* 0x006cf9bc */
extern int timer_deferred_disabled;   /* 0x006cf9c0 */
extern int timer_deferred_busy;   /* 0x006cf9c4 */
extern int INT_006cf9c8;   /* 0x006cf9c8 */
extern int timer_calling_deferred;   /* 0x006cf9cc */
extern int timer_deferred_countdown;   /* 0x006cf9d0 */
extern memory_services *text_memory;   /* 0x006cf9d8 */
extern animres_services *animres_renderer;   /* 0x006cf9dc */
extern text_font *text_current_font;   /* 0x006cf9e0 */
extern LecShare_ServiceTable *text_lecshare;   /* 0x006cf9e4 */
extern char text_dbcs_font[100];   /* 0x006cf9e8 */
extern char *text_module_config;   /* 0x006cfa4c */
extern resource_services *text_resource;   /* 0x006cfa50 */
extern char text_printf_buffer[512];   /* 0x006cfa58 */
extern void *text_dbcs_glyphs;   /* 0x006cfc5c */
extern text_font *text_default_font;   /* 0x006cfc60 */
extern uint text_no_format_codes;   /* 0x006cfc64 */
extern resource_services *text_dbcs_resource;   /* 0x006cfc68 */
extern char *gui_module_config;   /* 0x006cfc6c */
extern int gui_open_count;   /* 0x006cfc70 */
extern uint gui_last_buttons;   /* 0x006cfc74 */
extern int gui_last_y;   /* 0x006cfc78 */
extern int gui_last_x;   /* 0x006cfc7c */
extern int gui_get_edit_x;   /* 0x006cfc80 */
extern int gui_get_edit_y;   /* 0x006cfc84 */
extern int gui_get_edit_width;   /* 0x006cfc88 */
extern int gui_get_edit_height;   /* 0x006cfc8c */
extern int gui_choice_result;   /* 0x006cfc90 */
extern char gui_get_values_choices[11][100];   /* 0x006cfc98 */
extern int gui_edit_last_key;   /* 0x006d00e8 */
extern int gui_edit_prev_key;   /* 0x006d00ec */
extern int gui_edit_key_count;   /* 0x006d00f0 */
extern int gui_menu_key;   /* 0x006d00f8 */
extern void *gui_active_history[50];   /* 0x006d0100 */
extern int gui_active_history_pos;   /* 0x006d01c8 */
extern int gui_purge_pending;   /* 0x006d01cc */
extern float hal_vis_fov;   /* 0x006d01d0 */
extern float hal_vis_cot;   /* 0x006d01d4 */
extern hal_rect_list *hal_clear_rects;   /* 0x006d01d8 */
extern float hal_build_time_sum;   /* 0x006d01e0 */
extern float hal_build_time_count;   /* 0x006d01e4 */
extern float hal_render_time_sum;   /* 0x006d01e8 */
extern float hal_render_time_count;   /* 0x006d01ec */
extern float hal_render_time;   /* 0x006d01f0 */
extern float hal_build_time;   /* 0x006d01f4 */
extern float hal_elapsed_time;   /* 0x006d01f8 */
extern ulonglong hal_render_stamp;   /* 0x006d01fc */
extern ulonglong hal_build_stamp;   /* 0x006d0204 */
extern ulonglong hal_elapsed_stamp;   /* 0x006d020c */
extern ulonglong hal_frame_stamp;   /* 0x006d0214 */
extern float hal_frame_time;   /* 0x006d021c */
extern bool hal_border_pending;   /* 0x006d0220 */
extern HANDLE hal_render_semaphore;   /* 0x006d0224 */
extern HANDLE hal_lock_semaphore;   /* 0x006d0228 */
extern uchar hal_glide_dual_tmu_palette[768];   /* 0x006d022c */
extern int hal_d3d_format_map[12];   /* 0x006d052c */
extern GrVertex hal_glide_rectverts[4];   /* 0x006d0560 */
extern float *hal_glide_projmatrix;   /* 0x006d0650 */
extern short hal_glide_sorttri_cur;   /* 0x006d0654 */
extern short hal_glide_sorttri_prev;   /* 0x006d0656 */
extern short hal_glide_sorttri_num;   /* 0x006d0658 */
extern short hal_glide_sorttri_head;   /* 0x006d065a */
extern float hal_glide_matrix[16];   /* 0x006d0660 */
extern byte hal_glide_sortorder;   /* 0x006d06a0 */
extern int hal_glide_cliplist_a[10];   /* 0x006d06a4 */
extern int hal_glide_cliplist_b[10];   /* 0x006d06cc */
extern hal_glide_sorttri hal_glide_sorttris[128];   /* 0x006d06f8 */
extern byte hal_glide_lockmode;   /* 0x006d12f8 */
extern boot_display_mode hal_glide_modes[4][2];   /* 0x006d12fa */
extern undefined DAT_006d132a;   /* 0x006d132a */
extern HMODULE hal_glide_dll;   /* 0x006d132c */
extern PFN_ConvertAndDownloadRle ConvertAndDownloadRle;   /* 0x006d1330 */
extern PFN_grAADrawLine grAADrawLine;   /* 0x006d1334 */
extern PFN_grAADrawPoint grAADrawPoint;   /* 0x006d1338 */
extern PFN_grAADrawPolygon grAADrawPolygon;   /* 0x006d133c */
extern PFN_grAADrawPolygonVertexList grAADrawPolygonVertexList;   /* 0x006d1340 */
extern PFN_grAADrawTriangle grAADrawTriangle;   /* 0x006d1344 */
extern PFN_grAlphaBlendFunction grAlphaBlendFunction;   /* 0x006d1348 */
extern PFN_grAlphaCombine grAlphaCombine;   /* 0x006d134c */
extern PFN_grAlphaControlsITRGBLighting grAlphaControlsITRGBLighting;   /* 0x006d1350 */
extern PFN_grAlphaTestFunction grAlphaTestFunction;   /* 0x006d1354 */
extern PFN_grAlphaTestReferenceValue grAlphaTestReferenceValue;   /* 0x006d1358 */
extern PFN_grBufferClear grBufferClear;   /* 0x006d135c */
extern PFN_grBufferNumPending grBufferNumPending;   /* 0x006d1360 */
extern PFN_grBufferSwap grBufferSwap;   /* 0x006d1364 */
extern PFN_grCheckForRoom grCheckForRoom;   /* 0x006d1368 */
extern PFN_grChromakeyMode grChromakeyMode;   /* 0x006d136c */
extern PFN_grChromakeyValue grChromakeyValue;   /* 0x006d1370 */
extern PFN_grClipWindow grClipWindow;   /* 0x006d1374 */
extern PFN_grColorCombine grColorCombine;   /* 0x006d1378 */
extern PFN_grColorMask grColorMask;   /* 0x006d137c */
extern PFN_grConstantColorValue grConstantColorValue;   /* 0x006d1380 */
extern PFN_grConstantColorValue4 grConstantColorValue4;   /* 0x006d1384 */
extern PFN_grCullMode grCullMode;   /* 0x006d1388 */
extern PFN_grDepthBiasLevel grDepthBiasLevel;   /* 0x006d138c */
extern PFN_grDepthBufferFunction grDepthBufferFunction;   /* 0x006d1390 */
extern PFN_grDepthBufferMode grDepthBufferMode;   /* 0x006d1394 */
extern PFN_grDepthMask grDepthMask;   /* 0x006d1398 */
extern PFN_grDisableAllEffects grDisableAllEffects;   /* 0x006d139c */
extern PFN_grDitherMode grDitherMode;   /* 0x006d13a0 */
extern PFN_grDrawLine grDrawLine;   /* 0x006d13a4 */
extern PFN_grDrawPlanarPolygon grDrawPlanarPolygon;   /* 0x006d13a8 */
extern PFN_grDrawPlanarPolygonVertexList grDrawPlanarPolygonVertexList;   /* 0x006d13ac */
extern PFN_grDrawPoint grDrawPoint;   /* 0x006d13b0 */
extern PFN_grDrawPolygon grDrawPolygon;   /* 0x006d13b4 */
extern PFN_grDrawPolygonVertexList grDrawPolygonVertexList;   /* 0x006d13b8 */
extern PFN_grDrawTriangle grDrawTriangle;   /* 0x006d13bc */
extern PFN_grErrorSetCallback grErrorSetCallback;   /* 0x006d13c0 */
extern PFN_grFogColorValue grFogColorValue;   /* 0x006d13c4 */
extern PFN_grFogMode grFogMode;   /* 0x006d13c8 */
extern PFN_grFogTable grFogTable;   /* 0x006d13cc */
extern PFN_grGammaCorrectionValue grGammaCorrectionValue;   /* 0x006d13d0 */
extern PFN_grGlideGetState grGlideGetState;   /* 0x006d13d4 */
extern PFN_grGlideGetVersion grGlideGetVersion;   /* 0x006d13d8 */
extern PFN_grGlideInit grGlideInit;   /* 0x006d13dc */
extern PFN_grGlideSetState grGlideSetState;   /* 0x006d13e0 */
extern PFN_grGlideShamelessPlug grGlideShamelessPlug;   /* 0x006d13e4 */
extern PFN_grGlideShutdown grGlideShutdown;   /* 0x006d13e8 */
extern PFN_grHints grHints;   /* 0x006d13ec */
extern PFN_grLfbConstantAlpha grLfbConstantAlpha;   /* 0x006d13f0 */
extern PFN_grLfbConstantDepth grLfbConstantDepth;   /* 0x006d13f4 */
extern PFN_grLfbLock grLfbLock;   /* 0x006d13f8 */
extern PFN_grLfbReadRegion grLfbReadRegion;   /* 0x006d13fc */
extern PFN_grLfbUnlock grLfbUnlock;   /* 0x006d1400 */
extern PFN_grLfbWriteColorFormat grLfbWriteColorFormat;   /* 0x006d1404 */
extern PFN_grLfbWriteColorSwizzle grLfbWriteColorSwizzle;   /* 0x006d1408 */
extern PFN_grLfbWriteRegion grLfbWriteRegion;   /* 0x006d140c */
extern PFN_grRenderBuffer grRenderBuffer;   /* 0x006d1410 */
extern PFN_grResetTriStats grResetTriStats;   /* 0x006d1414 */
extern PFN_grSplash grSplash;   /* 0x006d1418 */
extern PFN_grSstControl grSstControl;   /* 0x006d141c */
extern PFN_grSstIdle grSstIdle;   /* 0x006d1420 */
extern PFN_grSstIsBusy grSstIsBusy;   /* 0x006d1424 */
extern PFN_grSstOrigin grSstOrigin;   /* 0x006d1428 */
extern PFN_grSstPerfStats grSstPerfStats;   /* 0x006d142c */
extern PFN_grSstQueryBoards grSstQueryBoards;   /* 0x006d1430 */
extern PFN_grSstQueryHardware grSstQueryHardware;   /* 0x006d1434 */
extern PFN_grSstResetPerfStats grSstResetPerfStats;   /* 0x006d1438 */
extern PFN_grSstScreenHeight grSstScreenHeight;   /* 0x006d143c */
extern PFN_grSstScreenWidth grSstScreenWidth;   /* 0x006d1440 */
extern PFN_grSstSelect grSstSelect;   /* 0x006d1444 */
extern PFN_grSstStatus grSstStatus;   /* 0x006d1448 */
extern PFN_grSstVRetraceOn grSstVRetraceOn;   /* 0x006d144c */
extern PFN_grSstVideoLine grSstVideoLine;   /* 0x006d1450 */
extern PFN_grSstWinClose grSstWinClose;   /* 0x006d1454 */
extern PFN_grSstWinOpen grSstWinOpen;   /* 0x006d1458 */
extern PFN_grTexCalcMemRequired grTexCalcMemRequired;   /* 0x006d145c */
extern PFN_grTexClampMode grTexClampMode;   /* 0x006d1460 */
extern PFN_grTexCombine grTexCombine;   /* 0x006d1464 */
extern PFN_grTexCombineFunction grTexCombineFunction;   /* 0x006d1468 */
extern PFN_grTexDetailControl grTexDetailControl;   /* 0x006d146c */
extern PFN_grTexDownloadMipMap grTexDownloadMipMap;   /* 0x006d1470 */
extern PFN_grTexDownloadMipMapLevel grTexDownloadMipMapLevel;   /* 0x006d1474 */
extern PFN_grTexDownloadMipMapLevelPartial grTexDownloadMipMapLevelPartial;   /* 0x006d1478 */
extern PFN_grTexDownloadTable grTexDownloadTable;   /* 0x006d147c */
extern PFN_grTexDownloadTablePartial grTexDownloadTablePartial;   /* 0x006d1480 */
extern PFN_grTexFilterMode grTexFilterMode;   /* 0x006d1484 */
extern PFN_grTexLodBiasValue grTexLodBiasValue;   /* 0x006d1488 */
extern PFN_grTexMaxAddress grTexMaxAddress;   /* 0x006d148c */
extern PFN_grTexMinAddress grTexMinAddress;   /* 0x006d1490 */
extern PFN_grTexMipMapMode grTexMipMapMode;   /* 0x006d1494 */
extern PFN_grTexMultibase grTexMultibase;   /* 0x006d1498 */
extern PFN_grTexMultibaseAddress grTexMultibaseAddress;   /* 0x006d149c */
extern PFN_grTexNCCTable grTexNCCTable;   /* 0x006d14a0 */
extern PFN_grTexSource grTexSource;   /* 0x006d14a4 */
extern PFN_grTexTextureMemRequired grTexTextureMemRequired;   /* 0x006d14a8 */
extern PFN_grTriStats grTriStats;   /* 0x006d14ac */
extern PFN_gu3dfGetInfo gu3dfGetInfo;   /* 0x006d14b0 */
extern PFN_gu3dfLoad gu3dfLoad;   /* 0x006d14b4 */
extern PFN_guAADrawTriangleWithClip guAADrawTriangleWithClip;   /* 0x006d14b8 */
extern PFN_guAlphaSource guAlphaSource;   /* 0x006d14bc */
extern PFN_guColorCombineFunction guColorCombineFunction;   /* 0x006d14c0 */
extern PFN_guDrawPolygonVertexListWithClip guDrawPolygonVertexListWithClip;   /* 0x006d14c4 */
extern PFN_guDrawTriangleWithClip guDrawTriangleWithClip;   /* 0x006d14c8 */
extern PFN_guEncodeRLE16 guEncodeRLE16;   /* 0x006d14cc */
extern PFN_guEndianSwapBytes guEndianSwapBytes;   /* 0x006d14d0 */
extern PFN_guEndianSwapWords guEndianSwapWords;   /* 0x006d14d4 */
extern PFN_guFogGenerateExp guFogGenerateExp;   /* 0x006d14d8 */
extern PFN_guFogGenerateExp2 guFogGenerateExp2;   /* 0x006d14dc */
extern PFN_guFogGenerateLinear guFogGenerateLinear;   /* 0x006d14e0 */
extern PFN_guFogTableIndexToW guFogTableIndexToW;   /* 0x006d14e4 */
extern PFN_guTexAllocateMemory guTexAllocateMemory;   /* 0x006d14e8 */
extern PFN_guTexChangeAttributes guTexChangeAttributes;   /* 0x006d14ec */
extern PFN_guTexCombineFunction guTexCombineFunction;   /* 0x006d14f0 */
extern PFN_guTexCreateColorMipMap guTexCreateColorMipMap;   /* 0x006d14f4 */
extern PFN_guTexDownloadMipMap guTexDownloadMipMap;   /* 0x006d14f8 */
extern PFN_guTexDownloadMipMapLevel guTexDownloadMipMapLevel;   /* 0x006d14fc */
extern PFN_guTexGetCurrentMipMap guTexGetCurrentMipMap;   /* 0x006d1500 */
extern PFN_guTexGetMipMapInfo guTexGetMipMapInfo;   /* 0x006d1504 */
extern PFN_guTexMemQueryAvail guTexMemQueryAvail;   /* 0x006d1508 */
extern PFN_guTexMemReset guTexMemReset;   /* 0x006d150c */
extern PFN_guTexSource guTexSource;   /* 0x006d1510 */
extern bool hal_glide_loaded;   /* 0x006d1514 */
extern DDCAPS *hal_d3d_enumcaps;   /* 0x006d1518 */
extern float *hal_d3d_projmatrix;   /* 0x006d151c */
extern D3DTLVERTEX hal_d3d_primverts[4];   /* 0x006d1520 */
extern boot_display_mode *hal_d3d_modelist;   /* 0x006d15a0 */
extern boot_display_mode hal_d3d_modes[4][255];   /* 0x006d15a8, 32 for each in the original */
extern uint hal_d3d_max_screen;   /* not in the original */
extern ushort hal_d3d_desktop_width;   /* not in the original */
extern ushort hal_d3d_desktop_height;   /* not in the original */
extern short hal_d3d_sorttri_cur;   /* 0x006d18a8 */
extern short hal_d3d_sorttri_prev;   /* 0x006d18aa */
extern short hal_d3d_sorttri_num;   /* 0x006d18ac */
extern short hal_d3d_sorttri_head;   /* 0x006d18ae */
extern float hal_d3d_xform[16];   /* 0x006d18b0 */
extern byte hal_d3d_sorttri_order;   /* 0x006d18f0 */
extern D3DTLVERTEX hal_d3d_rectverts[4];   /* 0x006d18f8 */
extern int hal_d3d_cliplist_a[10];   /* 0x006d1978 */
extern int hal_d3d_cliplist_b[10];   /* 0x006d19a0 */
extern D3DTLVERTEX hal_d3d_clipverts[9];   /* 0x006d19c8 */
extern hal_d3d_sorttri hal_d3d_sorttris[128];   /* 0x006d1ae8 */
extern byte hal_d3d_device_num;   /* 0x006d26e8 */
extern byte hal_d3d_lockmode;   /* 0x006d26e9 */
extern HANDLE hal_hooklock_semaphore;   /* 0x006d26ec */
extern HANDLE hal_hookquit_event;   /* 0x006d26f0 */
extern MMRESULT hal_hooktimer_id;   /* 0x006d26f4 */
extern HANDLE hal_hookdone_event;   /* 0x006d26f8 */
extern byte hal_invert_alpha;   /* 0x006d26fc */
extern byte hal_d3d_driver_num;   /* 0x006d2700 */
extern void *hal_light_normals;   /* 0x006d2708 */
extern void *hal_light_positions;   /* 0x006d270c */
extern hal_material_desc *hal_light_params;   /* 0x006d2710 */
extern uint hal_light_norm_num;   /* 0x006d2714 */
extern byte hal_light_norm_float;   /* 0x006d2718 */
extern hal_light *hal_light_free;   /* 0x006d271c */
extern hal_matrix hal_light_matrix;   /* 0x006d2720 */
extern hal_light *hal_view_lights;   /* 0x006d2750 */
extern hal_light hal_lights[32];   /* 0x006d2758 */
extern hal_light_cache_entry hal_light_cache[1024];   /* 0x006d3258 */
extern uint hal_light_cache_valid[32];   /* 0x006de258 */
extern byte hal_light_pos_float;   /* 0x006de2d8 */
extern uint hal_light_vtx_num;   /* 0x006de2dc */
extern hal_light *hal_local_lights;   /* 0x006de2e0 */
extern hal_anim_slot hal_anim_slots[32];   /* 0x006de2e8 */
extern hal_matrix **hal_anim_node_cursor;   /* 0x006de568 */
extern CRITICAL_SECTION gsys_mem_lock;   /* 0x006de578 */
extern uint gsys_mem_unused;   /* 0x006de590 */
extern uint gsys_mem_available;   /* 0x006de594 */
extern gsys_mem_table *gsys_mem_persistent;   /* 0x006de598 */
extern uint gsys_mem_pool_size;   /* 0x006de59c */
extern gsys_mem_table *gsys_mem_temporary;   /* 0x006de5a0 */
extern bool gsys_mem_initialized;   /* 0x006de5a4 */
extern bool gsys_mem_fill_freed;   /* 0x006de5a8 */
extern CRITICAL_SECTION gsys_key_lock;   /* 0x006de5b0 */
extern int gsys_ff_serial;   /* 0x006de5c8 */
extern gsys_ffentry gsys_ff_table[128];   /* 0x006de5d0 */
extern gsys_joyff *gsys_ff_enum_target;   /* 0x006debd0 */
extern int gsys_ff_table_serial;   /* 0x006debd4 */
extern gsys_keyevent gsys_key_events[64];   /* 0x006debd8 */
extern gsys_joystate *gsys_joy_state;   /* 0x006dedd8 */
extern gsys_mousestate *gsys_mouse_state;   /* 0x006deddc */
extern uchar gsys_key_event_count;   /* 0x006dede0 */
extern gsys_keystate *gsys_key_state;   /* 0x006dede4 */
extern bool gsys_key_events_on;   /* 0x006dede8 */
extern uint gsys_res_cache_size;   /* 0x006dedf0 */
extern gsys_reshandle gsys_res_handles[16];   /* 0x006dedf8 */
extern gsys_resjob gsys_res_jobs[8];   /* 0x006def78 */
extern gsys_resmap *gsys_res_map;   /* 0x006df138 */
extern void *gsys_res_cache;   /* 0x006df13c */
extern CRITICAL_SECTION gsys_res_lock;   /* 0x006df140 */
extern int gsys_res_jobs_free;   /* 0x006df158 */
extern gsys_file *gsys_res_datafile;   /* 0x006df15c */
extern uint UINT_006df160;   /* 0x006df160 */
extern int gsys_res_job_cur;   /* 0x006df164 */
extern int gsys_res_jobmsgs_free;   /* 0x006df168 */
extern gsys_resmsg gsys_res_jobmsgs[8];   /* 0x006df170 */
extern int gsys_res_map_count;   /* 0x006df2b0 */
extern gsys_resmap *gsys_pc_resmap;   /* 0x006df2b4 */
extern gsys_resfile gsys_res_files[4];   /* 0x006df2b8 */
extern int gsys_res_thread;   /* 0x006df3ec */
extern int gsys_res_job_next;   /* 0x006df3f0 */
extern int gsys_res_jobmsg_next;   /* 0x006df3f4 */
extern uint gsys_pc_resmap_size;   /* 0x006df3f8 */
extern uint UINT_006df3fc;   /* 0x006df3fc */
extern HANDLE hal_done_event;   /* 0x006df400 */
extern uint hal_timer_id;   /* 0x006df404 */
extern HANDLE hal_quit_event;   /* 0x006df408 */
extern char boot_log_buffer[256];   /* 0x006df40c */
extern uint boot_fpu_cw;   /* 0x006df50c */
extern bool boot_sound_enabled;   /* 0x006df510 */
extern HANDLE hal_timer_sem;   /* 0x006df514 */
extern float boot_cpu_clock_mhz;   /* 0x006df518 */
extern int hal_thread_id;   /* 0x006df51c */
extern bool boot_running;   /* 0x006df520 */
extern char boot_app_name_buffer[256];   /* 0x006df524 */
extern HANDLE ev_handle;   /* 0x006df624 */
extern boot_device_list boot_devices;   /* 0x006df628 */
extern HANDLE hal_timerdone_event;   /* 0x006dfa88 */
extern char boot_log_path[256];   /* 0x006dfa8c */
extern ulonglong boot_clock_stamp;   /* 0x006dfb8c */
extern bool boot_quitting;   /* 0x006dfb98 */
extern ushort gsys_msg_serial;   /* 0x006dfba0 */
extern int gsys_last_thread_id;   /* 0x006dfba4 */
extern gsys_thread *gsys_threads;   /* 0x006dfba8 */
extern CRITICAL_SECTION gsys_thread_lock[1];   /* 0x006dfbb0 */
extern bool gsys_threads_initialized;   /* 0x006dfbc8 */
extern char gsys_error_text[2048];   /* 0x006dfbd0 */
extern int gsys_error_log;   /* 0x006e03d0 */
extern uint gsys_cache_size;   /* 0x006e03d4 */
extern uint gsys_cache_free_bytes;   /* 0x006e03d8 */
extern gsys_cache_block *gsys_cache_end;   /* 0x006e03dc */
extern gsys_cache_block *gsys_cache_first;   /* 0x006e03e0 */
extern int gsys_file_error;   /* 0x006e03e8 */
extern CRITICAL_SECTION gsys_file_lock;   /* 0x006e03f0 */
extern CHAR gsys_file_base_dir[260];   /* 0x006e0408 */
extern gsys_file gsys_files[8];   /* 0x006e0510 */
extern bool gsys_files_initialized;   /* 0x006e0d90 */
extern ushort shell_new_window_id;   /* 0x006e0d94 */
extern START_GROUP startGroup[32];   /* 0x006e0d98 */
extern RUN_LIST runList[32];   /* 0x006e0f18 */
extern byte startGroupNum;   /* 0x006e1098 */
extern SND_EMITTER tmpEmitter;   /* 0x006e10a0 */
extern START_LIST startListNum[32];   /* 0x006e10e8 */
extern byte runListNum;   /* 0x006e1468 */
extern byte startListNumnum;   /* 0x006e1469 */
extern MAC_SUBTAB *macroResult;   /* 0x006e1470 */
extern MAC_SUBTAB macroKey;   /* 0x006e1478 */
extern VID_LIST *vidList;   /* 0x006e1480 */
extern SAMPLE_INFO startSample;   /* 0x006e1488 */
extern VID_LIST *vidFreeList;   /* 0x006e14a4 */
extern int macroBase;   /* 0x006e14a8 */
extern uint nextVid;   /* 0x006e14ac */
extern LAYER_TAB *layerResult;   /* 0x006e14b0 */
extern DATA_TAB curveKey;   /* 0x006e14b8 */
extern LAYER_TAB layerKey;   /* 0x006e14c0 */
extern int deltaTime;   /* 0x006e14c8 */
extern VID_LIST vidTable[64];   /* 0x006e14d0 */
extern SAMPLE_TAB sampleKey;   /* 0x006e18d0 */
extern MSTEP cstep;   /* 0x006e18e0 */
extern uint synthTicksPerSecond[9];   /* 0x006e18e8 */
extern int macroGroup;   /* 0x006e190c */
extern DATA_TAB *curveResult;   /* 0x006e1910 */
extern FX_TAB fxKey;   /* 0x006e1918 */
extern byte allocBlocked;   /* 0x006e1924 */
extern DATA_TAB *keymapResult;   /* 0x006e1928 */
extern DATA_TAB keymapKey;   /* 0x006e1930 */
extern SAMPLE_HEADER *sampleHeader;   /* 0x006e1938 */
extern SAMPLE_TAB *sampleResult;   /* 0x006e193c */
extern uchar sndActive;   /* 0x006e1940 */
extern uint nextPublicId;   /* 0x006e1944 */
extern void *lockPtr1;   /* 0x006e1948 */
extern void *lockPtr2;   /* 0x006e194c */
extern DWORD lockBytes1;   /* 0x006e1950 */
extern DWORD lockBytes2;   /* 0x006e1954 */
extern byte isWindowsNT;   /* 0x006e1958 */
extern HANDLE irqSemaphore;   /* 0x006e195c */
extern uint fpuControlWord;   /* 0x006e1960 */
extern byte outputPaused;   /* 0x006e1964 */
extern uint outputFrameBytes;   /* 0x006e1968 */
extern uint writeOffset;   /* 0x006e196c */
extern void *mixBuffer;   /* 0x006e1970 */
extern uint totalFramesMixed;   /* 0x006e1974 */
extern MMRESULT timerId;   /* 0x006e1978 */
extern uint timerPeriod;   /* 0x006e197c */
extern byte fpuInitPending;   /* 0x006e1980 */
extern byte useNotify;   /* 0x006e1981 */
extern HANDLE serviceSemaphore;   /* 0x006e1984 */
extern HANDLE callbackThread;   /* 0x006e1988 */
extern DWORD callbackThreadId;   /* 0x006e198c */
extern uint notifyCount;   /* 0x006e1990 */
extern DSBPOSITIONNOTIFY *notifyPositions;   /* 0x006e1994 */
extern HANDLE *notifyEvents;   /* 0x006e1998 */
extern uint writeAheadBytes;   /* 0x006e199c */
extern byte outputActive;   /* 0x006e19a0 */
extern uint writeErrors;   /* 0x006e19a4 */
extern uint restoreErrors;   /* 0x006e19a8 */
extern uint lastServiceTick;   /* 0x006e19ac */
extern uint hwIrqLevel;   /* 0x006e19b0 */
extern SAL_REVERB salReverb;   /* 0x006e19c0 */
extern float mixDpopSum0;   /* 0x006e1b68 */
extern float mixDpopSum1;   /* 0x006e1b6c */
extern uint mixVoiceCount;   /* 0x006e1b70 */
extern uint mixRate;   /* 0x006e1b74 */
extern uint mixFormat;   /* 0x006e1b78 */
extern float blockMs;   /* 0x006e1b7c */
extern float *auxBusBuffer;   /* 0x006e1b80 */
extern float *mainBusBuffer;   /* 0x006e1b84 */
extern float busTail0;   /* 0x006e1b88 */
extern float busTail1;   /* 0x006e1b8c */
extern uchar mixNumStudios;   /* 0x006e1b90 */
extern byte auxBusActive;   /* 0x006e1b91 */
extern float *mix0BusBlock;   /* 0x006e1b94 */
extern byte salMixerType;   /* 0x006e1b98 */
extern uint stream_next_handle;   /* 0x006e1ba0 */
extern stream_slot stream_slots[8];   /* 0x006e1ba8 */
extern HANDLE stream_lock;   /* 0x00702ae8 */
extern bool stream_owns_package;   /* 0x00702aec */
extern bool stream_ready;   /* 0x00702aed */
extern int stream_lock_depth;   /* 0x00702af0 */
extern memory_services *virtherc_memory;   /* 0x00703100 */
extern bitmap_services *virtherc_bitmap;   /* 0x00703104 */
extern LecShare_ServiceTable *virtherc_lecshare;   /* 0x00703108 */
extern int virtherc_width;   /* 0x0070310c */
extern int virtherc_height;   /* 0x00703110 */
extern bitmap *virtherc_screen;   /* 0x00703118 */
extern int virtherc_cursor_x;   /* 0x0070311c */
extern int virtherc_cursor_y;   /* 0x00703120 */
extern char virtherc_text_buffer[1000];   /* 0x00703124 */
extern char *virtherc_module_config;   /* 0x0070350c */
extern int rle_state;   /* 0x00703510 */
extern int rle_out_size;   /* 0x00703514 */
extern byte *rle_out;   /* 0x00703518 */
extern int rle_out_len;   /* 0x0070351c */
extern byte *rle_count_at;   /* 0x00703520 */
extern int rle_repeat_count;   /* 0x00703524 */
extern byte rle_prev_byte;   /* 0x00703528 */
extern bool LeaveFett;   /* 0x00703529 */
extern bool GamePaused;   /* 0x0070352a */
extern video_tile *video_tiles;   /* 0x00703540 */
extern int video_screen_width;   /* 0x00703544 */
extern int video_screen_height;   /* 0x00703548 */
extern int video_tile_width;   /* 0x0070354c */
extern int video_tile_height;   /* 0x00703550 */
extern int video_tile_count;   /* 0x00703554 */
extern int video_tile_columns;   /* 0x00703558 */
extern int video_tile_rows;   /* 0x0070355c */
extern int video_bytes_per_pixel;   /* 0x00703560 */
extern uchar FettQuitRequested;   /* 0x00703564 */
extern boot_config FrontendBootConfig;   /* 0x00703580 */
extern ResModeInfo UsableResModes[64];   /* not in the original, which has the bits of ResModeMask at 0x007035cc */
extern int FirstResMode;   /* not in the original */
extern PlayerSettings CurrentSettings;   /* 0x007035e0 */
extern int NumPlayers;   /* 0x00703968 */
extern char CurrentPlayer;   /* 0x0070396c */
extern PlayerProfile PlayerProfiles[11];   /* 0x00703970 */
extern int NumResModes;   /* 0x00703dbc */
extern int water_level;   /* 0x00703dc0 */
extern float world_fog_unread;   /* 0x00703dc4 */
extern float water_wave_height;   /* 0x00703dc8 */
extern ushort map_nodes_free;   /* 0x00703dcc */
extern ushort map_nodes_unread;   /* 0x00703dce */
extern hal_light world_lights[4];   /* 0x00703de0 */
extern hmp_file *world_map;   /* 0x00703f40 */
extern float world_fog_start_frac;   /* 0x00703f44 */
extern char world_level_name[40];   /* 0x00703f60 */
extern hal_rgb world_clear_color;   /* 0x00703f88 */
extern world_map_node *map_nodes_pool;   /* 0x00703f8c */
extern world_sorted_tile *sorted_pool;   /* 0x00703f90 */
extern struct world_hmap world_hmap;   /* 0x00703fa0 */
extern float world_object_light[3];   /* 0x00704000 */
extern ushort *cnorm_free;   /* 0x0070400c */
extern int tile_dcol_num;   /* 0x00704010 */
extern hal_rgba *tile_dcol_bufs[2];   /* 0x00704018 */
extern int cnorm_free_size;   /* 0x00704020 */
extern D3DVECTOR *cnorm_pool;   /* 0x00704024 */
extern int tile_dcol_left;   /* 0x00704028 */
extern ushort cnorm_free_count;   /* 0x0070402c */
extern hal_rgba *tile_dcol_pool;   /* 0x00704030 */
extern tile_cache_tile *cached_tiles_pool;   /* 0x00704034 */
extern l3d_state l3d;   /* 0x00704040 */
extern hal_vec3 game_loop_cut_scene_pos;   /* 0x00704060 */
extern float laser_homing_rate;   /* 0x0070406c */
extern hal_rgba *wpn_explo_colors;   /* 0x00704070 */
extern hal_rgba explosions_water_colors[16];   /* 0x00704080 */
extern ushort explosions_iexplo_tx[6];   /* 0x007040c0 */
extern hal_rgba explosions_dust_colors[16];   /* 0x007040e0 */
extern ushort explosions_explo_tex[20];   /* 0x00704120 */
extern ushort explosions_explh_tex[20];   /* 0x00704160 */
extern ushort explosions_iexpl2_tx[8];   /* 0x00704190 */
extern ushort explosions_sexplo_tx;   /* 0x007041a0 */
extern ushort worldobjects_tex_anims[8];   /* 0x007041b0 */
extern byte turret_active[6];   /* 0x007041c0 */
extern subtitle *sub;   /* 0x007041c8 */
extern ushort subtitles_font;   /* 0x007041cc */
extern byte SpeechSoundsLowered;   /* 0x007041ce */
extern bool cutscene_playing;   /* 0x007041cf */
extern level_stats current_level_stats;   /* 0x007041d0 */
extern bool main_frontend_running;   /* 0x007041e0 */
extern gsys_mousestate mouse_state;   /* 0x007041f0 */
extern bool cutscene_after_level;   /* 0x00704200 */
extern game_state current_game;   /* 0x00704220 */
extern ushort world_node_id;   /* 0x00704260 */
extern int game_level;   /* 0x00704264 */
extern float game_time;   /* 0x00704268 */
extern bool cutscene_is_ending;   /* 0x0070426c */
extern gsys_inputinfo input_info;   /* 0x00704280 */
extern gsys_joystate joystick_state[4];   /* 0x007048c0 */
extern game_progress current_progress;   /* 0x00704940 */
extern gsys_keystate keyboard_state;   /* 0x00704980 */
extern ushort shadows_materials[14];   /* 0x00704ca0 */
extern hal_rgba score_wipe_color;   /* 0x00704cbc */
extern float hud_alpha;   /* 0x00704cc0 */
extern ushort *particle_mats;   /* 0x00704cc4 */
extern hal_rgba *particle_colors;   /* 0x00704cc8 */
extern int simple_used_count;   /* 0x00704ccc */
extern int next_free_obj;   /* 0x00704cd0 */
extern bool all_fx_enabled;   /* 0x00704cd4 */
extern bool opkg_type_set;   /* 0x00704cd5 */
extern boot_device_list *d3d_devices;   /* 0x00704cd8 */
extern float level_time;   /* 0x00704cdc */
extern int game_loop_black_frames;   /* 0x00704ce0 */
extern float mission_timers[8];   /* 0x00704d00 */
extern byte game_loop_phase;   /* 0x00704d20 */
extern uint game_loop_flags;   /* 0x00704d24 */
extern game_loop_state_id game_loop_state;   /* 0x00704d28 */
extern byte game_loop_pause_set_bit8;   /* 0x00704d2c */
extern float game_loop_timer;   /* 0x00704d30 */
extern byte game_loop_dead_player;   /* 0x00704d34 */
extern uint game_loop_pending;   /* 0x00704d38 */
extern player_info players[1];   /* 0x00704d40 */
extern short hud_variant;   /* 0x00704fe0 */
extern uint game_frame_count;   /* 0x00704fe4 */
extern uint game_loop_hal_flags_off;   /* 0x00704fe8 */
extern bool game_loop_first_attempt;   /* 0x00704fec */
extern bool game_loop_free_camera;   /* 0x00704fed */
extern int game_thread_id;   /* 0x00704ff0 */
extern short opkg_variant;   /* 0x00704ff4 */
extern uchar UCHAR_00h_00704ff6;   /* 0x00704ff6 */
extern camera_viewport viewports[1];   /* 0x00705000 */
extern uint game_loop_hal_flags_on;   /* 0x0070512c */
extern uchar UCHAR_00h_00705130;   /* 0x00705130 */
extern hal_light viewport_lights[1][2];   /* 0x00705140 */
extern int game_resource_file;   /* 0x007051f0 */
extern uchar UCHAR_00h_007051f4;   /* 0x007051f4 */
extern bool game_loop_paused;   /* 0x007051f5 */
extern bool game_loop_camera_hold;   /* 0x007051f6 */
extern int num_viewports;   /* 0x007051f8 */
extern char game_loop_debug_text[92];   /* 0x00705200 */
extern int game_counters[129];   /* 0x0070525c */
extern hal_vec3 game_world_center;   /* 0x00705460 */
extern byte game_flags[129];   /* 0x0070547f */
extern uchar UCHAR_00h_00705500;   /* 0x00705500 */
extern int game_loop_frames;   /* 0x00705504 */
extern int game_difficulty;   /* 0x00705508 */
extern camera cameras[1][16];   /* 0x00705520 */
extern bool free_camera_game_running;   /* 0x007064a0 */
extern int hmap_reserved;   /* 0x007064a4 */
extern camera_viewport *main_viewport;   /* 0x007064a8 */
extern camera special_cameras[1][4];   /* 0x007064c0 */
extern gsys_mousestate prev_mouse_state;   /* 0x007068a0 */
extern float axis_effect_time[3][6];   /* 0x007068c0 */
extern float axis_values[3][5];   /* 0x00706920 */
extern uchar prev_keys[256];   /* 0x00706961 */
extern ushort locked_buttons[3];   /* 0x00706c68 */
extern ushort axis_map[2][5];   /* 0x00706c80 */
extern ushort key_bindings[5][34];   /* 0x00706ca0 */
extern ushort locked_keys[34];   /* 0x00706e00 */
extern float hold_times[5][34];   /* 0x00706e60 */
extern gsys_joystate prev_joystick_state[4];   /* 0x00707120 */
extern ushort group_ids[32];   /* 0x007071a0 */
extern bound_sphere bound_sphere_cache[128];   /* 0x007071e0 */
extern ushort bound_sphere_free_count;   /* 0x007079e0 */
extern uchar bound_sphere_free[128];   /* 0x00707a00 */
extern float listener_pos[3];   /* 0x00707a80 */
extern void *proj_snd;   /* 0x00707a8c */
extern void *pool_snd;   /* 0x00707a90 */
extern float listener_dir[3];   /* 0x00707aa0 */
extern float listener_up[3];   /* 0x00707ab0 */
extern void *sdir_snd;   /* 0x00707abc */
extern hal_vec3 listener_vel;   /* 0x00707ac0 */
extern WEAPONS2_VARS weapons2_vars[2];   /* 0x00707ae0 */
extern hob_snode *trails_glow_snodes[2];   /* 0x00707fe0 */
extern byte trails_num_glows;   /* 0x00707ff0 */
extern byte trails_num_glow_faces;   /* 0x00707ff1 */
extern hal_vec3s *trails_glow_verts[4][4];   /* 0x00707ff4 */
extern hal_vec3s trails_glow_rest[4][4];   /* 0x00708034 */
extern hal_vec3s trails_glow_centers[4];   /* 0x007080b4 */
extern float trails_last_speed;   /* 0x007080d4 */
extern float trails_length;   /* 0x007080d8 */
extern trail_info trail[1];   /* 0x007080e0 */
extern tc_segment *tc_info;   /* 0x007080f8 */
extern tc_cable tc_state;   /* 0x00708100 */
extern int throttle_spring_gain;   /* 0x00708154 */
extern int throttle_last_target;   /* 0x00708158 */
extern ushort craft_fx_ref_material;   /* 0x0070815c */
extern memory_services *rogue_video_memory;   /* 0x00708160 */
extern timer_services *rogue_video_timer;   /* 0x00708164 */
extern uint video_palette[256];   /* 0x00708180 */
extern bitmap video_bitmap;   /* 0x00708580 */
extern int video_bitmap_valid;   /* 0x007085d4 */
extern int video_blit_count;   /* 0x007085d8 */
extern int video_sprite_busy;   /* 0x007085dc */
extern int INT_007085e0;   /* 0x007085e0 */
extern int INT_007085e4;   /* 0x007085e4 */
extern bitmap_services *rogue_video_bitmap;   /* 0x007085e8 */
extern list_header obj_ObjectList;   /* 0x007085f0 */
extern int EditModePending;   /* 0x00708600 */
extern directory_services *app_directory;   /* 0x00708604 */
extern timer_services *app_timer;   /* 0x00708608 */
extern bitmap_services *app_bitmap;   /* 0x0070860c */
extern animplay_services *app_animplay;   /* 0x00708610 */
extern LecShare_ServiceTable *fett_lecshare;   /* 0x00708614 */
extern virtherc_services *app_virtherc;   /* 0x00708618 */
extern video_services *app_video;   /* 0x0070861c */
extern imagebank_services *app_imagebank;   /* 0x00708620 */
extern readanim_services *app_readanim;   /* 0x00708624 */
extern registry_services *app_registry;   /* 0x00708628 */
extern text_services *app_text;   /* 0x0070862c */
extern clami_symtable_services *app_symtable;   /* 0x00708630 */
extern mouse_services *app_mouse;   /* 0x00708634 */
extern game_services *app_game;   /* 0x00708638 */
extern filio_services *app_filio;   /* 0x0070863c */
extern gui_services *app_gui;   /* 0x00708640 */
extern file_services *app_file;   /* 0x00708644 */
extern polyglot_services *app_polyglot;   /* 0x00708648 */
extern keyboard_services *app_keyboard;   /* 0x0070864c */
extern writeanim_services *app_writeanim;   /* 0x00708650 */
extern joystick_services *app_joystick;   /* 0x00708654 */
extern memory_services *app_memory;   /* 0x00708658 */
extern clami_script_services *app_script;   /* 0x0070865c */
extern resource_services *app_resource;   /* 0x00708660 */
extern animres_services *app_animres;   /* 0x00708664 */
extern virtherc_services *animplay_virtherc;   /* 0x00708668 */
extern animframe_services *animplay_animframe;   /* 0x0070866c */
extern streamer_services *animplay_streamer;   /* 0x00708670 */
extern memory_services *animplay_memory;   /* 0x00708674 */
extern LecShare_ServiceTable *animplay_lecshare;   /* 0x00708678 */
extern memory_services *animframe_memory;   /* 0x0070867c */
extern bitmap_services *animframe_bitmap;   /* 0x00708680 */
extern LecShare_ServiceTable *animframe_lecshare;   /* 0x00708684 */
extern virtherc_services *animframe_virtherc;   /* 0x00708688 */
extern video_services *animframe_video;   /* 0x0070868c */
extern filio_services *zfilio_filio;   /* 0x00708690 */
extern int blocky16_block_row_step;   /* 0x00708694 */
extern short *blocky16_motion_table;   /* 0x00708698 */
extern blocky16_glyph8 *blocky16_glyph8_cur;   /* 0x0070869c */
extern short *blocky16_fill_colors;   /* 0x007086a0 */
extern int blocky16_ref1_offset;   /* 0x007086a4 */
extern byte blocky16_block_rows_left;   /* 0x007086a8 */
extern byte blocky16_block_cols_left;   /* 0x007086a9 */
extern int blocky16_frame_width;   /* 0x007086ac */
extern byte blocky16_block_cols;   /* 0x007086b0 */
extern int blocky16_ref2_offset;   /* 0x007086b4 */
extern ushort *blocky16_color_table;   /* 0x007086b8 */
extern blocky16_glyph4 *blocky16_glyph4_cur;   /* 0x007086bc */
extern ushort *blocky16_prev2_pixels;   /* 0x007086c0 */
extern blocky16_glyph8 blocky16_glyph8_table[256];   /* 0x007086e0 */
extern ushort *blocky16_prev_pixels;   /* 0x00720ae0 */
extern blocky16_glyph4 blocky16_glyph4_table[256];   /* 0x00720b00 */
extern short blocky16_motion_offsets[255];   /* 0x00728b00 */
extern uint bitmap_convert_rows[2][1280];   /* 0x00728d00 */
extern void *gui_get_file_list;   /* 0x0072b500 */
extern void *gui_get_file_field;   /* 0x0072b504 */
extern void *gui_font;   /* 0x0072b520 */
extern int gui_char_width;   /* 0x0072b524 */
extern int gui_char_height;   /* 0x0072b528 */
extern winobj *gui_root;   /* 0x0072b52c */
extern winobj *gui_active;   /* 0x0072b530 */
extern winobj *gui_modal;   /* 0x0072b534 */
extern char *gui_clipboard;   /* 0x0072b538 */
extern int gui_clipboard_lines;   /* 0x0072b53c */
extern bitmap_services *bitmap_buffers;   /* 0x0072b540 */
extern directory_services *gui_directory;   /* 0x0072b544 */
extern keyboard_services *keyboard_input;   /* 0x0072b548 */
extern memory_services *gui_memory;   /* 0x0072b54c */
extern mouse_services *mouse_input;   /* 0x0072b550 */
extern text_services *gui_text;   /* 0x0072b554 */
extern timer_services *gui_timer;   /* 0x0072b558 */
extern video_services *video_display;   /* 0x0072b55c */
extern LecShare_ServiceTable *gui_lecshare;   /* 0x0072b560 */
extern hal_color *hal_hm_colors;   /* 0x0072b564 */
extern byte hal_hm_shift;   /* 0x0072b568 */
extern hal_vec3 *hal_hm_points;   /* 0x0072b56c */
extern float *hal_hm_heights;   /* 0x0072b570 */
extern ushort hal_hm_dim;   /* 0x0072b574 */
extern LPDIRECTDRAW hal_d3d_ddraw1;   /* 0x0072b580 */
extern IUnknown *PTR_0072b584;   /* 0x0072b584 */
extern LPDIRECTDRAW4 hal_d3d_ddraw;   /* 0x0072b588 */
extern GUID hal_d3d_ddraw_guid;   /* 0x0072b58c */
extern bool hal_d3d_ddraw_guid_set;   /* 0x0072b59c */
extern DDDEVICEIDENTIFIER hal_d3d_device_identifier;   /* 0x0072b5a0 */
extern DDCAPS hal_d3d_ddhwcaps;   /* 0x0072b9c8 */
extern DDCAPS hal_d3d_ddhelcaps;   /* 0x0072bb44 */
extern hal_d3d_texture *hal_d3d_textures[2048];   /* 0x0072bcc0 */
extern hal_d3d_texformat hal_d3d_texformats[16];   /* 0x0072dce0 */
extern uchar hal_d3d_texformat_num;   /* 0x0072dfa0 */
extern uint hal_tmu_frame;   /* 0x0072dfa4 */
extern byte hal_tmu_count;   /* 0x0072dfc0 */
extern bool hal_glide_texreset_enabled;   /* 0x0072dfc1 */
extern FxU32 hal_tmu_min_addr[2];   /* 0x0072dfc4 */
extern FxU32 hal_tmu_max_addr[2];   /* 0x0072dfcc */
extern GrHwConfiguration hal_glide_hwconfig;   /* 0x0072dfe0 */
extern hal_glide_stateflags hal_glide_state;   /* 0x0072e074 */
extern short hal_glide_bordertop;   /* 0x0072e078 */
extern short hal_glide_borderbottom;   /* 0x0072e07a */
extern GrScreenResolution_t hal_glide_curres;   /* 0x0072e07c */
extern byte hal_glide_board;   /* 0x0072e080 */
extern float hal_glide_fixedoow;   /* 0x0072e084 */
extern float hal_glide_nearclip;   /* 0x0072e088 */
extern float hal_glide_farclip;   /* 0x0072e08c */
extern float hal_glide_wscale;   /* 0x0072e090 */
extern float hal_glide_oowscale;   /* 0x0072e094 */
extern float hal_glide_fogstart;   /* 0x0072e098 */
extern float hal_glide_fogend;   /* 0x0072e09c */
extern float hal_glide_fogstartdepth;   /* 0x0072e0a0 */
extern float hal_glide_fogenddepth;   /* 0x0072e0a4 */
extern float hal_glide_fogscale;   /* 0x0072e0a8 */
extern int hal_glide_vtx_num;   /* 0x0072e0ac */
extern float hal_glide_centerx;   /* 0x0072e0b0 */
extern float hal_glide_centery;   /* 0x0072e0b4 */
extern float hal_glide_roundcenterx;   /* 0x0072e0b8 */
extern float hal_glide_roundcentery;   /* 0x0072e0bc */
extern float hal_glide_scalex;   /* 0x0072e0c0 */
extern float hal_glide_scaley;   /* 0x0072e0c4 */
extern hal_xvertex *hal_glide_xverts;   /* 0x0072e0cc */
extern GrVertex *hal_glide_verts;   /* 0x0072e0d0 */
extern hal_glide_texture *hal_glide_curtexture;   /* 0x0072e0d4 */
extern byte hal_glide_tmu;   /* 0x0072e0d8 */
extern hal_material_desc *hal_glide_curmaterial;   /* 0x0072e0dc */
extern byte hal_glide_lighting;   /* 0x0072e0e0 */
extern char hal_glide_splashenv[1024];   /* 0x0072e0e1 */
extern hal_glide_tmublock *hal_tmu_used_lists[2];   /* 0x0072e4e8 */
extern hal_glide_tmublock *hal_tmu_free_lists[2];   /* 0x0072e4f0 */
extern hal_glide_palette hal_glide_palettes[2048];   /* 0x0072e500 */
extern hal_glide_texture *hal_glide_textures[2048];   /* 0x00732500 */
extern hal_d3d_palette hal_d3d_palettes[2048];   /* 0x00734500 */
extern hal_d3d_vars d3d;   /* 0x0073a500 */
extern uchar hal_d3d_texcoord_mode;   /* 0x0073a788 */
extern hal_dbg_char hal_dbg_chars[2048];   /* 0x0073a7a0 */
extern short hal_dbg_charcount;   /* 0x0073d7a0 */
extern ushort hal_dbg_fontmat;   /* 0x0073d7a2 */
extern byte hal_dbg_fontready;   /* 0x0073d7a4 */
extern ushort hal_dbg_cursorx;   /* 0x0073d7a6 */
extern ushort hal_dbg_cursory;   /* 0x0073d7a8 */
extern ushort hal_dbg_fontwidth;   /* 0x0073d7aa */
extern ushort hal_dbg_fontheight;   /* 0x0073d7ac */
extern uint hal_mesh_num;   /* 0x0073d7b0 */
extern uint hal_tri_num;   /* 0x0073d7b4 */
extern uint hal_hmtile_num;   /* 0x0073d7b8 */
extern uint hal_view_num;   /* 0x0073d7bc */
extern uint hal_uncache_num;   /* 0x0073d7c0 */
extern void *hal_matrix_next;   /* 0x0073d7c4 */
extern uchar *hal_frame_dl;   /* 0x0073d7c8 */
extern hal_matrix_pair *hal_matrix_bufs[2];   /* 0x0073d7d0 */
extern hal_dl_chunk *hal_dl_frame_tail;   /* 0x0073d7d8 */
extern hal_dl_chunk *hal_uncache_list[256];   /* 0x0073d7e0 */
extern uchar *hal_frame_dl_end;   /* 0x0073dbe0 */
extern hal_viewlist hal_viewlists[16];   /* 0x0073dc00 */
extern uint hal_layer_num;   /* 0x0073dd00 */
extern hal_solidlist hal_solidlists[1024];   /* 0x0073dd20 */
extern hal_dl_chunk **hal_dl_head;   /* 0x00741d40 */
extern hal_sortnode *hal_depth_buckets[1024];   /* 0x00741d60 */
extern uchar hal_depth_stamps[1024];   /* 0x00742d60 */
extern hal_dl_chunk **hal_dl_tail;   /* 0x00743160 */
extern float hal_fixed_z;   /* 0x00743164 */
extern hal_dl_chunk *hal_dl_frame_lists[2];   /* 0x00743168 */
extern short hal_view_x0;   /* 0x00743170 */
extern uint hal_solidlist_num;   /* 0x00743174 */
extern short hal_view_x1;   /* 0x00743178 */
extern short hal_view_y0;   /* 0x0074317a */
extern hal_sortnode *hal_mat_buckets[4098];   /* 0x00743180 */
extern uchar hal_mat_stamps[4098];   /* 0x00747188 */
extern short hal_view_y1;   /* 0x0074818c */
extern uchar *hal_layer_dls[64];   /* 0x007481a0 */
extern float hal_fixed_scale;   /* 0x007482a0 */
extern shell_window shell_windows[9];   /* 0x007482c0 */
extern WNDCLASSA shell_wndclass;   /* 0x007905a0 */
extern boot_config *boot_app_config;   /* 0x007905c8 */
extern hal_vec3 *hal_vtxbufs[2];   /* 0x007905d0 */
extern uint hal_layernode_num;   /* 0x007905d8 */
extern hal_layernode hal_layernodes[64];   /* 0x007905e0 */
extern short hal_screen_width;   /* 0x007907e0 */
extern short hal_screen_height;   /* 0x007907e2 */
extern short hal_border_top;   /* 0x007907e4 */
extern short hal_display_height;   /* 0x007907e6 */
extern float hal_aspect;   /* 0x007907e8 */
extern float hal_layer_scale_x;   /* not in the original */
extern float hal_layer_scale_y;   /* not in the original */
float __cdecl hal_GetViewAspect(hal_view *view);   /* not in the original */
extern ushort hal_screen_depth;   /* 0x007907ec */
extern uint hal_dither_mode;   /* 0x007907f0 */
extern hal_hook hal_hooks[8];   /* 0x007907f4 */
extern uint hal_pass_stamp;   /* 0x00790814 */
extern uchar hal_frame_index;   /* 0x00790818 */
extern bool hal_fog_enable;   /* 0x00790819 */
extern bool hal_alpha_test;   /* 0x0079081a */
extern bool hal_clear_enable;   /* 0x0079081b */
extern bool hal_clear_depth;   /* 0x0079081c */
extern bool hal_clear_color;   /* 0x0079081d */
extern hal_rgb hal_clear_rgb;   /* 0x0079081e */
extern hal_rect hal_window;   /* 0x00790822 */
extern hal_rgb hal_border_rgb;   /* 0x0079082a */
extern bool hal_borders;   /* 0x0079082e */
extern uchar hal_driver;   /* 0x00790830 */
extern bool hal_restored;   /* 0x00790831 */
extern hal_sortnode hal_sortnodes[3000];   /* 0x00790840 */
extern uint hal_depth_stamp_pos;   /* 0x00796600 */
extern HINSTANCE boot_hInstance;   /* 0x00796620 */
extern LPSTR boot_cmdline;   /* 0x00796624 */
extern HWND boot_hWnd;   /* 0x00796628 */
extern ushort boot_log_window_id;   /* 0x0079662c */
extern DWORD boot_win_minor;   /* 0x00796630 */
extern DWORD boot_win_major;   /* 0x00796634 */
extern DWORD boot_win_build;   /* 0x00796638 */
extern DWORD boot_page_size;   /* 0x0079663c */
extern DWORD boot_alloc_granularity;   /* 0x00796640 */
extern DWORD boot_num_processors;   /* 0x00796644 */
extern DWORD boot_processor_mask;   /* 0x00796648 */
extern uchar boot_win_version;   /* 0x0079664c */
extern uchar boot_cpu_type;   /* 0x0079664d */
extern ushort boot_cpu_mhz;   /* 0x0079664e */
extern bool boot_app_active;   /* 0x00796650 */
extern bool boot_log_window;   /* 0x00796651 */
extern bool boot_log_file;   /* 0x00796652 */
extern int hal_translist_num;   /* 0x00796654 */
extern hal_viewbuckets hal_view_buckets[16];   /* 0x00796660 */
extern uchar hal_sort_stamp;   /* 0x00797e60 */
extern uint hal_mat_stamp_pos;   /* 0x00797e64 */
extern uint hal_vtx_num;   /* 0x00797e68 */
extern hal_translist hal_translists[512];   /* 0x00797e80 */
extern hal_material_desc hal_materials[2048];   /* 0x0079ae80 */
extern uchar *hal_dl_limit;   /* 0x007ace80 */
extern WNDCLASSA boot_wndclass;   /* 0x007acea0 */
extern gsys_ffslot gsys_ff_slots[16];   /* 0x007acee0 */
extern LPDIRECTINPUTA gsys_dinput;   /* 0x007acfa0 */
extern DWORD gsys_dinput_version;   /* 0x007acfa4 */
extern bool gsys_ff_disabled;   /* 0x007acfa8 */
extern uchar gsys_joy_count;   /* 0x007acfa9 */
extern gsys_joystick gsys_joysticks[4];   /* 0x007acfac */
extern LPDIRECTINPUTDEVICEA gsys_key_device;   /* 0x007bed7c */
extern DIDEVICEINSTANCE_DX3A gsys_key_info;   /* 0x007bed80 */
extern bool gsys_key_present;   /* 0x007befb0 */
extern bool gsys_key_need_acquire;   /* 0x007befb1 */
extern LPDIRECTINPUTDEVICEA gsys_mouse_device;   /* 0x007befb4 */
extern DIDEVICEINSTANCE_DX3A gsys_mouse_info;   /* 0x007befb8 */
extern bool gsys_mouse_present;   /* 0x007bf1e8 */
extern bool gsys_mouse_need_acquire;   /* 0x007bf1e9 */
extern DIDEVCAPS gsys_mouse_caps;   /* 0x007bf1ec */
extern float mixInterpCoefsFloat[512];   /* 0x007bf220 */
extern SAL_MIX1_VOICE salMix1Voice[64];   /* 0x007bfa20 */
extern uint mix1VoiceCount;   /* 0x007c1620 */
extern void *mixBus0;   /* 0x007c1624 */
extern void *mixBus1;   /* 0x007c1628 */
extern void *mixBusSur[2];   /* 0x007c162c */
extern void *mixBusAux[64];   /* 0x007c1634 */
extern byte *mixBusBlock;   /* 0x007c1734 */
extern byte mixSurIndex;   /* 0x007c1738 */
extern byte mixAuxIndex;   /* 0x007c1739 */
extern byte mixAuxCount;   /* 0x007c173a */
extern byte mixFloatMode;   /* 0x007c173b */
extern byte mixType;   /* 0x007c173c */
extern int blockMs16;   /* 0x007c1740 */
extern SAL_MIX1_DPOP_SUM dpopSum0;   /* 0x007c1750 */
extern SAL_MIX1_DPOP_SUM dpopSum1;   /* 0x007c1754 */
extern SAL_MIX1_DPOP_SUM dpopSum2;   /* 0x007c1758 */
extern SAL_MIX1_DPOP_SUM dpopSum3;   /* 0x007c175c */
extern STREAM_INFO streamInfo[64];   /* 0x007c1760 */
extern uint maxFramesToMix;   /* 0x007c1d60 */
extern uint seqTicks;   /* 0x007c1d64 */
extern SAL_DEVICE deviceList[8];   /* 0x007c1d80 */
extern WAVEFORMATEX primaryFormat;   /* 0x007c2620 */
extern uint synthTicks;   /* 0x007c2634 */
extern uint framesToMix;   /* 0x007c2638 */
extern uint streamTicks;   /* 0x007c263c */
extern SAL_MIX0_VOICE salMix0Voice[64];   /* 0x007c2640 */
extern LPDIRECTSOUNDNOTIFY secondaryBufferNotify;   /* 0x007c3b40 */
extern LPDIRECTSOUNDBUFFER primaryBuffer;   /* 0x007c3b44 */
extern LPDIRECTSOUND directSound;   /* 0x007c3b48 */
extern ushort deviceCount;   /* 0x007c3b4c */
extern LPDIRECTSOUNDBUFFER secondaryBuffer;   /* 0x007c3b50 */
extern DSBCAPS secondaryBufferCaps;   /* 0x007c3b60 */
extern uint serviceInterval;   /* 0x007c3b74 */
extern uint emitterTicks;   /* 0x007c3b78 */
extern ushort deviceIndex;   /* 0x007c3b7c */
extern GROUP_DATA *groupStack[16];   /* 0x007c3b80 */
extern short groupStackDepth;   /* 0x007c3bc0 */
extern SEQ_NOTE *freeNotes;   /* 0x007c3bc4 */
extern SEQ_INSTANCE seqInstance[8];   /* 0x007c3be0 */
extern bool curFadeOut;   /* 0x007cb3a0 */
extern uint curSet;   /* 0x007cb3a4 */
extern SEQ_NOTE notePool[256];   /* 0x007cb3c0 */
extern SEQ_INSTANCE *curSeq;   /* 0x007ccbc0 */
extern int fxNum;   /* 0x007ccbc4 */
extern byte sfxVoiceNum;   /* 0x007ccbc8 */
extern uint outputBlockFrames;   /* 0x007ccbcc */
extern FX_TAB fxTable[256];   /* 0x007ccbe0 */
extern int sampleNum;   /* 0x007cd7e0 */
extern int layerNum;   /* 0x007cd7e4 */
extern LAYER_TAB layerTable[256];   /* 0x007cd800 */
extern SAMPLE_TAB sampleTable[256];   /* 0x007ce000 */
extern byte synthTrackVolume[64];   /* 0x007cec00 */
extern byte fx_ctrl[64][134];   /* 0x007cec40 */
extern byte midi_lastNote[8][16];   /* 0x007d0dc0 */
extern int curveNum;   /* 0x007d0e40 */
extern DATA_TAB curveTable[256];   /* 0x007d0e60 */
extern byte monoMode;   /* 0x007d1660 */
extern byte fx_portstate[64];   /* 0x007d1680 */
extern byte midi_portstate[8][16];   /* 0x007d16c0 */
extern int keymapNum;   /* 0x007d1740 */
extern DATA_TAB keymapTable[256];   /* 0x007d1760 */
extern byte flagTable[16];   /* 0x007d1f60 */
extern SYNTH_VOICE synthVoice[64];   /* 0x007d1f80 */
extern SYNTHMasterFader synthMasterFader[32];   /* 0x007d7e80 */
extern int macroNum;   /* 0x007d8380 */
extern MAC_SUBTAB macroTable[1024];   /* 0x007d83a0 */
extern byte voiceNum;   /* 0x007da3a0 */
extern byte midi_ctrl[8][16][134];   /* 0x007da3c0 */
extern byte fx_lastNote[64];   /* 0x007de6c0 */
extern SND_PLAYBACKINFO sndPlayBackInfo;   /* 0x007de700 */
extern uint synthInitTime;   /* 0x007de908 */
extern int mixFrq;   /* 0x007de90c */
extern byte musicVoiceNum;   /* 0x007de910 */
extern MAC_MAINTAB macroGroups[512];   /* 0x007de920 */
extern SND_LISTENER *listenerList;   /* 0x007df120 */
extern SND_EMITTER *emitterList;   /* 0x007df124 */
extern uint *stream_package_entries;   /* 0x007df128 */
extern byte *stream_package_base;   /* 0x007df12c */
extern uint stream_package_entry_count;   /* 0x007df130 */
