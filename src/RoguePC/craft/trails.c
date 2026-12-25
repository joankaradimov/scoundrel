#include "rs3d_decls.h"

/* trails.c: the trails that points of the player's craft draw behind them, and the stretching of its engine
   glow. A trail_desc of the craft's module names the points. There are two kinds of trails: the mode trails,
   which the craft's module asks for with trails_SetMode while the craft thrusts, boosts or closes its wings,
   and the speed trails, which come by themselves while the X-wing's wings are closed or an A-wing, V-wing,
   T-16 or Naboo fighter flies faster than its type's limit, but not on Jade Moon and the silver bonus level.
   The engine glow's faces grow and shrink with the craft's speed. The craft's module calls trails_Update
   each frame, always for trail 0; the start and the end of a cut scene in a level delete the trails, and so
   does the craft's crash or explosion. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* game_level: the second bonus level */
#ifndef LEVEL_SILVER_BONUS
#define LEVEL_SILVER_BONUS 17
#endif

/* player_craft.type */
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_AWING
#define CRAFT_AWING 2
#endif
#ifndef CRAFT_VWING
#define CRAFT_VWING 3
#endif
#ifndef CRAFT_T16
#define CRAFT_T16 7
#endif
#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif

/* trail_info.loc: one list of trail objects for each kind of trail */
#ifndef TRAIL_LIST_MODE
#define TRAIL_LIST_MODE 0
#endif
#ifndef TRAIL_LIST_SPEED
#define TRAIL_LIST_SPEED 1
#endif
#ifndef NUM_TRAIL_LISTS
#define NUM_TRAIL_LISTS 2
#endif

/* trail_info.state: the mode trails */
#ifndef TRAIL_STATE_OFF
#define TRAIL_STATE_OFF 0
#endif
#ifndef TRAIL_STATE_ON
#define TRAIL_STATE_ON 1
#endif
#ifndef TRAIL_STATE_STOPPED
#define TRAIL_STATE_STOPPED 2
#endif

/* trail_loc.flags */
#ifndef TRAIL_LOC_MODE
#define TRAIL_LOC_MODE 0x1
#endif
#ifndef TRAIL_LOC_SPEED
#define TRAIL_LOC_SPEED 0x2
#endif
#ifndef TRAIL_LOC_COLOR
#define TRAIL_LOC_COLOR 0xf0
#endif

#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8
#endif

/* The second word of a face: where its vertex indexes start and how long it is, both in words. */
#ifndef HAL_FACE_MODE_VERTICES
#define HAL_FACE_MODE_VERTICES 0xfc0000
#endif
#ifndef HAL_FACE_MODE_SIZE
#define HAL_FACE_MODE_SIZE 0x3f000000
#endif

#define MESH_VERTICES(mesh) ((hal_vec3s *)(mesh)->vertices)
#ifndef LEVEL_JADE_MOON
#define LEVEL_JADE_MOON 5
#endif

/* Deletes every trail object of trail tn at once, those of both lists, and sets its state to off. Its
   mode stays, so trails_Update creates the mode trails again while one is set; its speed_trails stays too,
   so speed trails deleted here come back only once the craft has been at or below their limit (the X-wing:
   has had its wings open).
   trail[tn].desc has to be set. */
void __cdecl trails_Clear(uchar tn)
{
    uchar list;
    uchar loc;

    trail[tn].state = TRAIL_STATE_OFF;
    for (list = 0; list < NUM_TRAIL_LISTS; list++) {
        for (loc = 0; loc < trail[tn].desc->num_locs; loc++) {
            if (trail[tn].loc[list][loc] != NODE_NIL) {
                message_DeleteObject(trail[tn].loc[list][loc]);
                trail[tn].loc[list][loc] = NODE_NIL;
            }
        }
    }
}

/* Deletes every trail object of trail tn as trails_Clear does, but leaves the state at stopped, in which
   trails_Update creates no mode trails until trails_Clear or trails_Reset sets it to off. */
void __cdecl trails_Stop(uchar tn)
{
    uchar list;
    uchar loc;

    trail[tn].state = TRAIL_STATE_STOPPED;
    for (list = 0; list < NUM_TRAIL_LISTS; list++) {
        for (loc = 0; loc < trail[tn].desc->num_locs; loc++) {
            if (trail[tn].loc[list][loc] != NODE_NIL) {
                message_DeleteObject(trail[tn].loc[list][loc]);
                trail[tn].loc[list][loc] = NODE_NIL;
            }
        }
    }
}

/* Deletes trail tn's objects, clears its state, speed trails and modes (not its timer) and resets the
   length of the engine glow. */
void __cdecl trails_Reset(uchar tn)
{
    trails_Clear(tn);
    trail[tn].state = TRAIL_STATE_OFF;
    trail[tn].speed_trails = false;
    trail[tn].mode = 0;
    trail[tn].prev_mode = 0;
    trails_ResetLength(trail[tn].craft);
}

/* Sets the engine glow's length factor to 1 and takes the craft's speed as the last one seen. */
void __cdecl trails_ResetLength(player_craft *cv)
{
    trails_last_speed = cv->speed;
    trails_length = 1.0f;
}

/* Sets up trail tn for a craft: keeps the craft and its trail description, allocates the two lists of
   object ids where the description has locations, all empty, and sets up the engine glow. trails_Free
   frees the lists. */
void __cdecl trails_Init(player_craft *craft, uchar tn, trail_desc *desc)
{
    uchar list;
    uchar loc;

    trail[tn].desc = desc;
    trail[tn].craft = craft;
    if (desc->num_locs != 0) {
        trail[tn].loc[TRAIL_LIST_MODE] = gsys_malloc(desc->num_locs * sizeof(ushort), 0);
        trail[tn].loc[TRAIL_LIST_SPEED] = gsys_malloc(desc->num_locs * sizeof(ushort), 0);
        if (trail[tn].loc[TRAIL_LIST_MODE] == NULL) {
            _assert("trail[tn].loc[0]!=NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\trails.c", 418);
        }
        if (trail[tn].loc[TRAIL_LIST_SPEED] == NULL) {
            _assert("trail[tn].loc[1]!=NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\trails.c", 419);
        }
        for (list = 0; list < NUM_TRAIL_LISTS; list++) {
            for (loc = 0; loc < trail[tn].desc->num_locs; loc++) {
                trail[tn].loc[list][loc] = NODE_NIL;
            }
        }
        trails_Reset(tn);
    }
    trails_InitLength(craft);
}

/* Finds the craft's engine glow meshes ("glw_a", and "glw_b" on the X-wing; for other craft than the X-wing,
   Y-wing, A-wing, V-wing and T-16 it looks for none), takes them out of the mesh cache, since trails_UpdateLength
   changes their vertices, and records each face's four vertices, their positions at rest and their
   center. Then it resets the length as trails_ResetLength does.
   note: neither a glow node that is missing nor a fifth face is checked for. */
void __cdecl trails_InitLength(player_craft *cv)
{
    uchar glow;
    uint i;
    uint *face;
    ushort *vertex_idx;
    hal_mesh *mesh;

    switch (cv->type) {
    case CRAFT_XWING:
        trails_glow_snodes[0] = object_FindSNode(cv->inst, "glw_a");
        trails_glow_snodes[1] = object_FindSNode(cv->inst, "glw_b");
        trails_num_glows = 2;
        break;
    case CRAFT_YWING:
    case CRAFT_AWING:
    case CRAFT_VWING:
    case CRAFT_T16:
        trails_glow_snodes[0] = object_FindSNode(cv->inst, "glw_a");
        trails_num_glows = 1;
        break;
    default:
        trails_num_glows = 0;
        break;
    }

    trails_num_glow_faces = 0;
    for (glow = 0; glow < trails_num_glows; glow++) {
        mesh = trails_glow_snodes[glow]->fn;
        mesh->format &= ~HAL_MESH_CACHE;
        face = mesh->list.face->faces;
        for (i = 0; i < mesh->list.face->face_num; i++) {
            vertex_idx = (ushort *)(face + ((face[1] & HAL_FACE_MODE_VERTICES) >> 18));

            trails_glow_verts[trails_num_glow_faces][0] = &MESH_VERTICES(mesh)[vertex_idx[0]];
            trails_glow_rest[trails_num_glow_faces][0] = MESH_VERTICES(mesh)[vertex_idx[0]];
            trails_glow_verts[trails_num_glow_faces][1] = &MESH_VERTICES(mesh)[vertex_idx[1]];
            trails_glow_rest[trails_num_glow_faces][1] = MESH_VERTICES(mesh)[vertex_idx[1]];
            trails_glow_verts[trails_num_glow_faces][2] = &MESH_VERTICES(mesh)[vertex_idx[2]];
            trails_glow_rest[trails_num_glow_faces][2] = MESH_VERTICES(mesh)[vertex_idx[2]];
            trails_glow_verts[trails_num_glow_faces][3] = &MESH_VERTICES(mesh)[vertex_idx[3]];
            trails_glow_rest[trails_num_glow_faces][3] = MESH_VERTICES(mesh)[vertex_idx[3]];

            trails_glow_centers[trails_num_glow_faces].x =
                (short)((uint)(trails_glow_verts[trails_num_glow_faces][0]->x +
                               trails_glow_verts[trails_num_glow_faces][1]->x +
                               trails_glow_verts[trails_num_glow_faces][2]->x +
                               trails_glow_verts[trails_num_glow_faces][3]->x) / 4);
            trails_glow_centers[trails_num_glow_faces].y =
                (short)((uint)(trails_glow_verts[trails_num_glow_faces][0]->y +
                               trails_glow_verts[trails_num_glow_faces][1]->y +
                               trails_glow_verts[trails_num_glow_faces][2]->y +
                               trails_glow_verts[trails_num_glow_faces][3]->y) / 4);
            trails_glow_centers[trails_num_glow_faces].z =
                (short)((uint)(trails_glow_verts[trails_num_glow_faces][0]->z +
                               trails_glow_verts[trails_num_glow_faces][1]->z +
                               trails_glow_verts[trails_num_glow_faces][2]->z +
                               trails_glow_verts[trails_num_glow_faces][3]->z) / 4);

            face += (face[1] & HAL_FACE_MODE_SIZE) >> 24;
            trails_num_glow_faces++;
        }
    }

    trails_last_speed = cv->speed;
    trails_length = 1.0f;
}

/* Deletes trail tn's objects and frees its two lists; does nothing where its description has no
   locations. The pointers to the lists stay as they are. */
void __cdecl trails_Free(uchar tn)
{
    if (trail[tn].desc->num_locs != 0) {
        trails_Clear(tn);
        gsys_free(trail[tn].loc[TRAIL_LIST_MODE]);
        gsys_free(trail[tn].loc[TRAIL_LIST_SPEED]);
    }
}

/* Asks for trail tn's mode trails: mode 0 is none, 1 takes the colors of trails_mode1_colors, any other
   those of trails_mode2_colors and a longer trail. timer is how many seconds they last, 0 for no limit.
   trails_Update acts on it. */
void __cdecl trails_SetMode(uchar tn, uchar mode, float timer)
{
    trail[tn].mode = mode;
    trail[tn].timer = timer;
}

/* Returns the mode trails_Update last created trail tn's mode trails for, 0 once it has faded them out.
   trails_Clear and trails_Stop, which delete them, leave it as it is. */
uchar __cdecl trails_GetPrevMode(uchar tn)
{
    return trail[tn].prev_mode;
}

/* Returns trail tn's timer: the seconds trails_SetMode gave, less the time its mode trails have been there;
   0 for trails without a limit. */
float __cdecl trails_GetTimer(uchar tn)
{
    return trail[tn].timer;
}

/* Per-frame update of trail tn, dt in seconds. Creates the mode trails when a mode is set, and fades them
   out when their time is up or the mode changes (a new mode's trails come in the next update). Creates
   the speed trails while the craft flies faster than its type's limit, for the X-wing while its wings are
   closed, and fades them out after that; other craft than the X-wing, A-wing, V-wing, T-16 and Naboo
   fighter have none. On level 5 and the second bonus level there are no speed trails, and only the
   locations with a color index get a mode trail. In every case it ends with the length of the engine
   glow. */
void __cdecl trails_Update(uchar tn, float dt)
{
    trail_info *ti;
    uchar loc;
    bool allow_trails;
    bool speed_trails;

    switch (game_level) {
    case LEVEL_JADE_MOON:
    case LEVEL_SILVER_BONUS:
        allow_trails = false;
        break;
    default:
        allow_trails = true;
        break;
    }

    ti = &trail[tn];
    if (ti->desc->num_locs != 0) {
        switch (ti->state) {
        case TRAIL_STATE_OFF:
            if (ti->mode != 0) {
                for (loc = 0; loc < ti->desc->num_locs; loc++) {
                    if ((ti->desc->locs[loc].flags & TRAIL_LOC_MODE) != 0 &&
                        (allow_trails || (ti->desc->locs[loc].flags & TRAIL_LOC_COLOR) != 0)) {
                        if (ti->mode == 1) {
                            ti->loc[TRAIL_LIST_MODE][loc] = sfx_holger_CreateNodeTrail(
                                ti->craft->obj_id, ti->desc->locs[loc].width * 0.0035f,
                                (uchar)(int)(ti->desc->locs[loc].length * 6.0f), ti->desc->locs[loc].name,
                                ti->desc->locs[loc].node,
                                &trails_mode1_colors[(ti->desc->locs[loc].flags & TRAIL_LOC_COLOR) >> 4], true);
                        } else {
                            ti->loc[TRAIL_LIST_MODE][loc] = sfx_holger_CreateNodeTrail(
                                ti->craft->obj_id, ti->desc->locs[loc].width * 0.0035f,
                                (uchar)(int)(ti->desc->locs[loc].length * 7.0f), ti->desc->locs[loc].name,
                                ti->desc->locs[loc].node,
                                &trails_mode2_colors[(ti->desc->locs[loc].flags & TRAIL_LOC_COLOR) >> 4], true);
                        }
                    }
                }
                ti->state = TRAIL_STATE_ON;
                ti->prev_mode = ti->mode;
            }
            break;
        case TRAIL_STATE_ON:
            if (ti->timer != 0.0f && (ti->timer -= dt) <= 0.0f) {
                ti->mode = 0;
            } else if (ti->mode == ti->prev_mode) {
                break;
            }
            for (loc = 0; loc < ti->desc->num_locs; loc++) {
                if ((ti->desc->locs[loc].flags & TRAIL_LOC_MODE) != 0 && ti->loc[TRAIL_LIST_MODE][loc] != NODE_NIL) {
                    sfx_holger_FadeOutTrail(ti->loc[TRAIL_LIST_MODE][loc]);
                    ti->loc[TRAIL_LIST_MODE][loc] = NODE_NIL;
                }
            }
            ti->prev_mode = 0;
            ti->state = TRAIL_STATE_OFF;
            break;
        }

        if (allow_trails) {
            switch (ti->craft->type) {
            case CRAFT_XWING:
                speed_trails = !xwing_AreWingsOpen(0);
                break;
            case CRAFT_AWING:
                speed_trails = ti->craft->speed > 4.5f;
                break;
            case CRAFT_VWING:
                speed_trails = ti->craft->speed > 3.6000001f;
                break;
            case CRAFT_T16:
                speed_trails = ti->craft->speed > 3.8999999f;
                break;
            case CRAFT_NABOO:
                speed_trails = ti->craft->speed > 4.8f;
                break;
            default:
                speed_trails = false;
                break;
            }

            if (speed_trails) {
                if (!ti->speed_trails) {
                    for (loc = 0; loc < ti->desc->num_locs; loc++) {
                        if ((ti->desc->locs[loc].flags & TRAIL_LOC_SPEED) != 0) {
                            ti->loc[TRAIL_LIST_SPEED][loc] = sfx_holger_CreateNodeTrail(
                                ti->craft->obj_id, ti->desc->locs[loc].width * 0.008f,
                                (uchar)(int)(ti->desc->locs[loc].length * 3.0f), ti->desc->locs[loc].name,
                                ti->desc->locs[loc].node, &trails_speed_color, true);
                        }
                    }
                    ti->speed_trails = true;
                }
            } else if (ti->speed_trails) {
                for (loc = 0; loc < ti->desc->num_locs; loc++) {
                    if ((ti->desc->locs[loc].flags & TRAIL_LOC_SPEED) != 0 &&
                        ti->loc[TRAIL_LIST_SPEED][loc] != NODE_NIL) {
                        sfx_holger_FadeOutTrail(ti->loc[TRAIL_LIST_SPEED][loc]);
                        ti->loc[TRAIL_LIST_SPEED][loc] = NODE_NIL;
                    }
                }
                ti->speed_trails = false;
            }
        }
    }
    trails_UpdateLength(ti->craft, dt);
}

/* Stretches the engine glow trails_InitLength found, dt in seconds; does nothing where it found none. The
   length to reach follows from the craft's speed and its type's trail_length_desc, more while the craft
   speeds up and less while it slows down, and trails_length moves there at the type's rates. Each glow
   face is scaled about its center by that length, at most 2.2, and turned about its normal by 90 degrees
   times the y component of the craft's down vector. */
void __cdecl trails_UpdateLength(player_craft *cv, float dt)
{
    trail_length_desc *desc;
    float base_length;
    float target_length;
    float accel;
    float scale;
    float angle;
    uint face;
    uint vtx;
    hal_vec3s *center;
    hal_vec3 corners[4];
    hal_vec3 vec;
    hal_quat rot;

    if (trails_num_glow_faces != 0) {
        desc = &trails_length_descs[cv->type];
        base_length = (cv->speed - desc->min_speed) * desc->length_span / (desc->max_speed - desc->min_speed) +
                      desc->base_length;
        if (trails_last_speed < cv->speed) {
            accel = (cv->speed - trails_last_speed) / dt;
            if (accel > desc->max_accel) {
                accel = desc->max_accel;
            }
            target_length = base_length + desc->accel_length / desc->max_accel * accel;
        } else if (trails_last_speed > cv->speed) {
            accel = (trails_last_speed - cv->speed) / dt;
            if (accel > desc->max_accel) {
                accel = desc->max_accel;
            }
            target_length = base_length - desc->brake_length / desc->max_accel * accel;
        } else {
            target_length = base_length;
        }

        if (target_length > trails_length) {
            trails_length += desc->grow_rate * dt;
            if (trails_length > target_length) {
                trails_length = target_length;
            }
        } else {
            trails_length -= desc->shrink_rate * dt;
            if (trails_length < target_length) {
                trails_length = target_length;
            }
        }

        scale = trails_length < 2.2f ? trails_length : 2.2f;
        for (face = 0; face < trails_num_glow_faces; face++) {
            center = &trails_glow_centers[face];
            for (vtx = 0; vtx < 4; vtx++) {
                corners[vtx].x = (float)(trails_glow_rest[face][vtx].x - center->x) * scale;
                corners[vtx].y = (float)(trails_glow_rest[face][vtx].y - center->y) * scale;
                corners[vtx].z = (float)(trails_glow_rest[face][vtx].z - center->z) * scale;
            }
            angle = hal_vec_Dot(&trails_y_axis, &cv->common.down) * 90.0f;
            hal_vec_Cross(&vec, &corners[0], &corners[1]);
            hal_quat_SetAxisAngleNormalized(&rot, &vec, angle);
            for (vtx = 0; vtx < 4; vtx++) {
                hal_quat_RotateVector(&rot, &corners[vtx], &vec);
                trails_glow_verts[face][vtx]->x = (short)(center->x + (int)vec.x);
                trails_glow_verts[face][vtx]->y = (short)(center->y + (int)vec.y);
                trails_glow_verts[face][vtx]->z = (short)(center->z + (int)vec.z);
            }
        }
        trails_last_speed = cv->speed;
    }
}
