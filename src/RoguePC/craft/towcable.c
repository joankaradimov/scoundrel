#include "rs3d_decls.h"

/* towcable.c: the snowspeeder's tow cable, of which there is one at a time (tc_state). It is a ring of
   TC_NUM_SEGMENTS segments, each an instance of the cable model: while the cable is laid, new segments begin
   at the craft and the older ones are pulled toward the AT-AT's nearest leg point; when it is dropped or the
   walker falls, they sink to the ground. It also follows the craft round the four leg points and counts the
   laps. speeder.c starts, moves and draws it. */

/* tc_info is a ring of this many segments */
#ifndef TC_NUM_SEGMENTS
#define TC_NUM_SEGMENTS 60
#endif

/* the AT-AT's leg points the cable wraps round */
#ifndef TC_NUM_LEGS
#define TC_NUM_LEGS 4
#endif

/* tc_cable.state */
#ifndef TC_STATE_IDLE
#define TC_STATE_IDLE 0
#endif
#ifndef TC_STATE_STARTED
#define TC_STATE_STARTED 1
#endif
#ifndef TC_STATE_LAYING
#define TC_STATE_LAYING 2
#endif
#ifndef TC_STATE_RELEASED
#define TC_STATE_RELEASED 3
#endif
#ifndef TC_STATE_FALLING
#define TC_STATE_FALLING 4
#endif

/* the direction of the wrap, the first of towcable_CheckWrap's two state bytes */
#ifndef TC_WRAP_NONE
#define TC_WRAP_NONE 0
#endif
#ifndef TC_WRAP_FORWARD
#define TC_WRAP_FORWARD 1
#endif
#ifndef TC_WRAP_BACKWARD
#define TC_WRAP_BACKWARD 2
#endif

/* Allocates the ring of cable segments, loads the tow cable model, creates one instance of it per
   segment and sets the cable number to 0. It leaves the cable's state and the segments' other
   members as they are. */
void __cdecl towcable_Init(void)
{
    hob_object *op;
    uint i;

    tc_info = gsys_malloc(TC_NUM_SEGMENTS * sizeof(tc_segment), 0);
    if (tc_info == NULL) {
        _assert("tc_info!=NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\towcable.c", 131);
    }
    object_LoadHMTAndHOB("gnrc_stuff/tow_cable", NULL, 0, 0);
    op = object_FindObject("cable");
    if (op == NULL) {
        _assert("op!=NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\towcable.c", 135);
    }
    for (i = 0; i < TC_NUM_SEGMENTS; i++) {
        object_InitSimpleInstance(op, &tc_info[i].inst);
    }
    tc_state.cable_id = 0;
}

/* Puts the tow cable in the idle state, whatever it was doing. */
void __cdecl towcable_Reset(void)
{
    tc_cable *tc = &tc_state;

    tc->state = TC_STATE_IDLE;
}

/* Starts a new tow cable from the point launch, with no segment yet, and takes the next cable
   number. target is the point to aim at, or NULL for none. wrap_state is the two bytes
   towcable_CheckWrap works on, the direction and the leg; both are set to 0. */
void __cdecl towcable_Start(obj_common *launch, hal_vec3 *target, byte *wrap_state)
{
    tc_cable *tc = &tc_state;

    if (target != NULL) {
        tc->target = *target;
        tc->has_target = true;
    } else {
        tc->has_target = false;
    }
    tc->state = TC_STATE_STARTED;
    tc->launch = *launch;
    tc->head = 0;
    tc->count = 0;
    wrap_state[0] = TC_WRAP_NONE;
    wrap_state[1] = 0;
    tc->cable_id++;
}

/* Returns the number of the cable last started, 0 when none was since towcable_Init. */
int __cdecl towcable_GetCableId(void)
{
    return tc_state.cable_id;
}

/* Advances the tow cable by dt seconds; an idle cable is left alone. pos is the end at the craft.
   A cable just started gets its first segment, between pos and the launch point. While the cable
   is laid, the newest segment stretches to pos, and a new one begins there once it is 0.33 long.
   While it is laid or released, every segment but the two newest is pulled toward the nearest leg
   point; points holds the four leg points, and with NULL the older segments are neither pulled
   nor turned. While it falls, the segments and the free end drop to the ground, and the cable is
   idle once every active segment has reached it. */
void __cdecl towcable_Update(hal_vec3 *pos, obj_common *points, float dt)
{
    tc_cable *tc = &tc_state;
    hal_vec3 dir;
    hal_vec3 nearest_dir;
    float len;
    float nearest;
    float pull;
    float step;
    float ground_y;
    int i;
    int idx;
    int prev;
    int leg;
    bool falling;
    bool any_air;

    switch (tc->state) {
    case TC_STATE_STARTED:
        if (tc->has_target) {
            tc->has_target = towcable_CheckTarget(&tc->launch.pos, &tc->target, dt);
        }
        dir.x = tc->launch.pos.x - pos->x;
        dir.y = tc->launch.pos.y - pos->y;
        dir.z = tc->launch.pos.z - pos->z;
        len = hal_vec_Length(&dir);
        if (len != 0.0f) {
            dir.x /= len;
            dir.y /= len;
            dir.z /= len;
            towcable_SetSegmentMatrix(tc, tc_info, &dir, len, pos);
            tc_info->pos = *pos;
            tc_info->vel_y = 0.0f;
            tc_info->grounded = false;
            tc_info->active = true;
            tc->count = 1;
            tc->state = TC_STATE_LAYING;
        }
        break;

    case TC_STATE_LAYING:
        if (tc->has_target) {
            /* note: the ring's first segment, not the one at head */
            tc->has_target = towcable_CheckTarget(&tc_info->pos, &tc->target, dt);
        }
        dir.x = tc_info[tc->head].pos.x - pos->x;
        dir.y = tc_info[tc->head].pos.y - pos->y;
        dir.z = tc_info[tc->head].pos.z - pos->z;
        len = hal_vec_Length(&dir);
        if (len != 0.0f) {
            tc_info[tc->head].active = true;
            dir.x /= len;
            dir.y /= len;
            dir.z /= len;
        }
        if (tc_info[tc->head].active) {
            towcable_SetSegmentMatrix(tc, &tc_info[tc->head], &dir, len, pos);
            if (len >= 0.33f) {
                tc->head = (tc->head + 1) % TC_NUM_SEGMENTS;
                if (tc->count < TC_NUM_SEGMENTS) {
                    tc->count++;
                }
                tc_info[tc->head].pos = *pos;
                tc_info[tc->head].vel_y = 0.0f;
                tc_info[tc->head].grounded = false;
                tc_info[tc->head].active = false;
            }
        }
        /* fall through */

    case TC_STATE_RELEASED:
        if (points != NULL) {
            pull = dt * 0.42f;
            for (i = 2; i < tc->count; i++) {
                idx = tc->head - i;
                if (idx < 0) {
                    idx += TC_NUM_SEGMENTS;
                }
                if (tc_info[idx].active) {
                    nearest = 1000.0f;
                    for (leg = 0; leg < TC_NUM_LEGS; leg++) {
                        dir.x = points[leg].pos.x - tc_info[idx].pos.x;
                        dir.y = points[leg].pos.y - tc_info[idx].pos.y;
                        dir.z = points[leg].pos.z - tc_info[idx].pos.z;
                        len = hal_vec_Length(&dir);
                        if (nearest > len) {
                            nearest = len;
                            nearest_dir = dir;
                        }
                    }
                    /* note: when every leg point is 1000 or more away, nearest_dir is unset here or
                       still an earlier segment's */
                    if (nearest > 0.17f) {
                        step = pull / nearest;
                        tc_info[idx].pos.x += nearest_dir.x * step;
                        tc_info[idx].pos.y += nearest_dir.y * step;
                        tc_info[idx].pos.z += nearest_dir.z * step;
                    }
                }
            }
            i = 1;
            towcable_UpdateEndPos(tc);
            falling = false;
            goto update_matrices;
        }
        break;

    case TC_STATE_FALLING:
        /* y grows downward */
        for (i = 0; i < tc->count; i++) {
            idx = tc->head - i;
            if (idx < 0) {
                idx += TC_NUM_SEGMENTS;
            }
            if (tc_info[idx].active) {
                tc_info[idx].pos.y += tc_info[idx].vel_y * dt;
                tc_info[idx].vel_y += 0.22f * dt;
                ground_y = hmap_GetHeight(tc_info[idx].pos.x, tc_info[idx].pos.z, &hmap_reserved,
                                          NULL);
                if (ground_y < tc_info[idx].pos.y) {
                    tc_info[idx].pos.y = ground_y;
                    tc_info[idx].grounded = true;
                }
            }
        }
        tc->end_pos.y += tc->end_vel_y * dt;
        tc->end_vel_y += 0.22f * dt;
        ground_y = hmap_GetHeight(tc->end_pos.x, tc->end_pos.z, &hmap_reserved, NULL);
        if (ground_y < tc->end_pos.y) {
            tc->end_pos.y = ground_y;
        }
        i = 0;
        falling = true;

    update_matrices:
        /* each segment reaches to the next newer one, the newest, which only a falling cable turns,
           to the free end */
        any_air = false;
        for (; i < tc->count; i++) {
            idx = tc->head - i;
            if (idx < 0) {
                idx += TC_NUM_SEGMENTS;
            }
            if (tc_info[idx].active) {
                if (i != 0) {
                    prev = tc->head - (i - 1);
                    if (prev < 0) {
                        prev += TC_NUM_SEGMENTS;
                    }
                    dir.x = tc_info[prev].pos.x - tc_info[idx].pos.x;
                    dir.y = tc_info[prev].pos.y - tc_info[idx].pos.y;
                    dir.z = tc_info[prev].pos.z - tc_info[idx].pos.z;
                } else {
                    dir.x = tc->end_pos.x - tc_info[idx].pos.x;
                    dir.y = tc->end_pos.y - tc_info[idx].pos.y;
                    dir.z = tc->end_pos.z - tc_info[idx].pos.z;
                }
                any_air |= !tc_info[idx].grounded;
                len = hal_vec_Normalize(&dir);
                towcable_SetSegmentMatrix(tc, &tc_info[idx], &dir, len, &tc_info[idx].pos);
            }
        }
        if (!any_air && falling) {
            tc->state = TC_STATE_IDLE;
        }
        break;
    }
}

/* Sets seg->mtx to place the cable model at pos, turned so that its z axis points along dir, a
   unit vector, and scaled to the length len along z and to 0.0004 across. The x axis is the y axis
   of the world crossed with dir. tc is not used. */
void __cdecl towcable_SetSegmentMatrix(tc_cable *tc, tc_segment *seg, hal_vec3 *dir, float len,
                                       hal_vec3 *pos)
{
    hal_matrix mtx;
    hal_matrix scale_mtx;
    hal_vec3 x_axis;
    hal_vec3 y_axis;

    mtx.pos[0] = pos->x;
    mtx.pos[1] = pos->y;
    mtx.pos[2] = pos->z;
    mtx.rot[2] = dir->x;
    mtx.rot[5] = dir->y;
    mtx.rot[8] = dir->z;
    hal_vec_Cross(&x_axis, &tc_y_axis, dir);
    hal_vec_Normalize(&x_axis);
    mtx.rot[0] = x_axis.x;
    mtx.rot[3] = x_axis.y;
    mtx.rot[6] = x_axis.z;
    hal_vec_Cross(&y_axis, dir, &x_axis);
    mtx.rot[1] = y_axis.x;
    mtx.rot[4] = y_axis.y;
    mtx.rot[7] = y_axis.z;
    hal_mtx_SetScale(&scale_mtx, 0.0004f, 0.0004f, len);
    hal_mtx_Multiply(&mtx, &scale_mtx, &seg->mtx);
}

/* Sets the cable's free end to the newest segment's position plus the scaled z axis of its matrix,
   or to the origin while that segment is not active.
   note: once a segment has been stretched to the craft, its matrix reaches from there to the
   segment's position, so the free end comes out as far beyond that position as the craft is before
   it, not at the craft */
void __cdecl towcable_UpdateEndPos(tc_cable *tc)
{
    if (tc_info[tc->head].active) {
        tc->end_pos.x = tc_info[tc->head].pos.x + tc_info[tc->head].mtx.rot[2];
        tc->end_pos.y = tc_info[tc->head].pos.y + tc_info[tc->head].mtx.rot[5];
        tc->end_pos.z = tc_info[tc->head].pos.z + tc_info[tc->head].mtx.rot[8];
    } else {
        tc->end_pos.x = tc->end_pos.y = tc->end_pos.z = 0.0f;
    }
}

/* A stub that always returns false. Its caller stores the result as the cable's has_target, so a
   target given to towcable_Start is dropped on the first update. */
bool __cdecl towcable_CheckTarget(hal_vec3 *pos, hal_vec3 *target, float dt)
{
    return false;
}

/* Draws the active segments of a cable that is not idle, the newest first, into the view of the
   draw message. The farther a segment is from the camera of the first viewport, the thicker it is
   drawn, up to 15 times, so that it stays visible. */
void __cdecl towcable_Draw(DRAW_MSG *draw)
{
    tc_cable *tc = &tc_state;
    tc_segment *seg;
    hal_matrix scale_mtx;
    hal_vec3 delta;
    hal_vec3 center;
    float scale;
    int i;
    int idx;

    if (tc->state != TC_STATE_IDLE) {
        for (i = 0; i < tc->count; i++) {
            idx = tc->head - i;
            if (idx < 0) {
                idx += TC_NUM_SEGMENTS;
            }
            if (tc_info[idx].active) {
                seg = &tc_info[idx];
                delta.x = seg->pos.x - viewports[0].cam->pos.x;
                delta.y = seg->pos.y - viewports[0].cam->pos.y;
                delta.z = seg->pos.z - viewports[0].cam->pos.z;
                scale = (hal_vec_Length(&delta) - 1.2f) * 6.2f;
                if (scale < 1.0f) {
                    scale = 1.0f;
                } else if (scale > 15.0f) {
                    scale = 15.0f;
                }
                /* note: the matrix's third row; the segment's direction is the third column,
                   rot[2], rot[5] and rot[8], as towcable_UpdateEndPos reads it */
                center.x = seg->mtx.rot[6] * 0.165f + seg->pos.x;
                center.y = seg->mtx.rot[7] * 0.165f + seg->pos.y;
                center.z = seg->mtx.rot[8] * 0.165f + seg->pos.z;
                hal_mtx_SetScale(&scale_mtx, scale, scale, 1.0f);
                hal_mtx_Multiply(&seg->mtx, &scale_mtx, &seg->inst.inst.parts[0].matrix);
                object_DrawInstance(draw->view, &seg->inst.inst, &center, 0.33f);
            }
        }
    }
}

/* Lets the whole cable fall from where it is: towcable_Update then drops the segments and the free
   end to the ground. */
void __cdecl towcable_Drop(void)
{
    tc_cable *tc = &tc_state;

    tc->state = TC_STATE_FALLING;
    towcable_UpdateEndPos(tc);
    tc->end_vel_y = 0.0f;
}

/* Lets go of the cable at the craft's end: towcable_Update lays no more segments and goes on
   pulling the older ones toward the leg points, until towcable_EndCable lets the cable fall. */
void __cdecl towcable_Release(void)
{
    tc_cable *tc = &tc_state;

    tc->state = TC_STATE_RELEASED;
    towcable_UpdateEndPos(tc);
    tc->end_vel_y = 0.0f;
}

/* Lets a released cable fall when its number is cable_id; does nothing in another state or for
   another cable. */
void __cdecl towcable_EndCable(int cable_id)
{
    if (tc_state.state == TC_STATE_RELEASED && tc_state.cable_id == cable_id) {
        tc_state.state = TC_STATE_FALLING;
    }
}

/* Returns true when the cable is idle or falling, so that a new one can be started. */
bool __cdecl towcable_IsFree(void)
{
    tc_cable *tc = &tc_state;

    return tc->state == TC_STATE_IDLE || tc->state == TC_STATE_FALLING;
}

/* Follows the craft at pos round the four leg points. state holds the direction of the wrap and the
   leg last reached, both 0 at the start; points holds the leg points.
   Returns true while the leg nearest to pos is the one last reached or the next one in the wrap's
   direction, which then becomes the one last reached; the first move to a leg on either side sets
   the direction. Returns false, with nothing changed, when no leg point is within range or the
   nearest is another leg. Adds 1 to *laps when a later move goes from leg 3 to 0 forward or from 0
   to 3 backward. */
bool __cdecl towcable_CheckWrap(hal_vec3 *pos, byte *state, obj_common *points, float range,
                                byte *laps)
{
    hal_vec3 delta;
    float len;
    float nearest_dist;
    byte leg;
    byte nearest;

    nearest_dist = 1000.0f;
    for (leg = 0; leg < TC_NUM_LEGS; leg++) {
        delta.x = points[leg].pos.x - pos->x;
        delta.y = points[leg].pos.y - pos->y;
        delta.z = points[leg].pos.z - pos->z;
        len = hal_vec_Length(&delta);
        if (len < nearest_dist) {
            nearest_dist = len;
            nearest = leg;
        }
    }
    if (nearest_dist > range) {
        return false;
    }
    /* note: nearest is unset here when no leg point is nearer than 1000 and range is 1000 or more;
       the one caller passes 3.2 */
    if (nearest == state[1]) {
        return true;
    }
    switch (state[0]) {
    case TC_WRAP_NONE:
        leg = state[1] == TC_NUM_LEGS - 1 ? 0 : state[1] + 1;
        if (nearest == leg) {
            state[1] = nearest;
            state[0] = TC_WRAP_FORWARD;
            return true;
        }
        leg = state[1] == 0 ? TC_NUM_LEGS - 1 : state[1] - 1;
        if (nearest == leg) {
            state[1] = nearest;
            state[0] = TC_WRAP_BACKWARD;
            return true;
        }
        break;
    case TC_WRAP_FORWARD:
        leg = state[1] == TC_NUM_LEGS - 1 ? 0 : state[1] + 1;
        if (nearest == leg) {
            if (leg == 0) {
                (*laps)++;
            }
            state[1] = leg;
            return true;
        }
        break;
    case TC_WRAP_BACKWARD:
        leg = state[1] == 0 ? TC_NUM_LEGS - 1 : state[1] - 1;
        if (nearest == leg) {
            if (leg == TC_NUM_LEGS - 1) {
                (*laps)++;
            }
            state[1] = leg;
            return true;
        }
        break;
    }
    return false;
}

/* Releases the segments' instances and frees the ring. tc_info keeps the freed address, and the
   cable's state is left as it is. */
void __cdecl towcable_Free(void)
{
    uint i;

    for (i = 0; i < TC_NUM_SEGMENTS; i++) {
        object_FreeInstance(&tc_info[i].inst.inst);
    }
    gsys_free(tc_info);
}
