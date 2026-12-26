#include "rs3d_decls.h"

/* shield.c: energy shields, the free-standing ones of a level and those attached to another object, as the
   World Devastator has them, and the ripples of color that run over them. A ripple has a direction, two
   colors and an alpha that rises and falls; at each draw the ripples in use are added up into the vertex
   colors of the shield's mesh. A hit starts one on the side that was struck. Shots take nothing off a
   shield; a free-standing one collapses when a game flag or counter that its level record names says so. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* messages an object handler gets */
#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5
#endif

/* indexes into group_ids: the enemy's buildings and gun turrets, and every shield, which GameLoop_Run
   sends MSG_UPDATE and MSG_DRAW and the player's weapons can lock on to; and what shots, blasts and
   lines of sight are tested against */
#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8
#endif
#ifndef HAL_MESH_DYNAMIC
#define HAL_MESH_DYNAMIC 0x20
#endif
#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22 /* an index into hal_dither_modes; 0 takes the mode of the game */
#endif
#ifndef EFFECT_MESH_FORMAT
/* hal_mesh.format of an effect's mesh: entry 4 of hal_dither_modes, and 4 in the field 0xe000000 */
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif

/* a face's first word, and the fields of its second: offsets and the size, in words */
#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef HAL_FACE_VERTEX_COLORS
#define HAL_FACE_VERTEX_COLORS 0x10
#endif
#ifndef HAL_FACE_MODE_COLORS
#define HAL_FACE_MODE_COLORS 0x3f000
#endif
#ifndef HAL_FACE_MODE_VERTICES
#define HAL_FACE_MODE_VERTICES 0xfc0000
#endif
#ifndef HAL_FACE_MODE_SIZE
#define HAL_FACE_MODE_SIZE 0x3f000000
#endif

#ifndef MAX_RIPPLES
#define MAX_RIPPLES 4
#endif

/* shield_ripple.flags; without the last two, a vertex is weighed by how far out it lies along the
   ripple's direction */
#ifndef RIPPLE_ACTIVE
#define RIPPLE_ACTIVE 0x1
#endif
#ifndef RIPPLE_BY_HEADING
#define RIPPLE_BY_HEADING 0x2
#endif
#ifndef RIPPLE_BY_HEIGHT
#define RIPPLE_BY_HEIGHT 0x4
#endif

/* SHIELD_OBJECT_VARS.state */
#ifndef SHIELD_STANDING
#define SHIELD_STANDING 0
#endif
#ifndef SHIELD_TRIGGERED
#define SHIELD_TRIGGERED 1
#endif
#ifndef SHIELD_COLLAPSING
#define SHIELD_COLLAPSING 2
#endif
#ifndef SHIELD_FADING
#define SHIELD_FADING 3
#endif

/* indexes into shield_col, whose colours go in pairs: a ripple's outer and inner colour */
#ifndef SHIELD_COL_IDLE
#define SHIELD_COL_IDLE 0
#endif
#ifndef SHIELD_COL_BAND
#define SHIELD_COL_BAND 6
#endif
#ifndef SHIELD_COL_HIT_RED
#define SHIELD_COL_HIT_RED 12
#endif
#ifndef SHIELD_COL_HIT_GREEN
#define SHIELD_COL_HIT_GREEN 14
#endif

#ifndef CLAMP_COLOR
#define CLAMP_COLOR(c) ((c) < 0.0f ? 0.0f : ((c) > 255.0f ? 255.0f : (c)))
#endif
#ifndef FX_IMPACT
#define FX_IMPACT 12 /* of a shot; elsewhere also of a craft on the ground */
#endif

/* Object handler of a free-standing energy shield. MSG_NEW takes the shield's level record as data.
   While it stands, a band of colour runs up and down over it, an idle ripple starts every one to two
   seconds if one is free, and a hit, but for one of weapon 7, starts one on the side it struck; a
   shield whose record belongs on the map grid (OnMapGrid) deletes itself after more than 20 updates in
   a row out of range. A shield deleted while it stands puts its record on the grid, which has the
   shield created again when the view comes near. Once the record's flag has its value or its counter
   has reached its count, the shield collapses and then deletes itself. MSG_DAMAGE deletes the shot it
   names, in every state. Always returns 1. */
int __cdecl shield_Handler(message_obj *obj, ushort msg, void *data)
{
    SHIELD_OBJECT_VARS *shield = obj->data;
    shield_ripple *ripple;
    l3d_shield *record;
    int i;

    switch (msg) {
    case MSG_NEW:
        record = data;
        shield = gsys_malloc(sizeof(SHIELD_OBJECT_VARS), 0);
        obj->data = shield;
        if (shield == NULL) {
            _assert("shield != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shield.c", 338);
        }
        obj->common = &shield->common;
        shield->l3dParam = record;
        shield->common.pos.x = record->position.x;
        shield->common.pos.y = record->position.y;
        shield->common.pos.z = record->position.z;
        shield->common.down.x = 0.0f;
        shield->common.down.y = 1.0f;
        shield->common.down.z = 0.0f;
        shield->common.dir.x = 0.0f;
        shield->common.dir.y = 0.0f;
        shield->common.dir.z = 1.0f;
        shield->common.vel.z = 0.0f;
        shield->common.vel.y = 0.0f;
        shield->common.vel.x = 0.0f;
        shield->OutOfRangeCount = 0;
        shield->state = SHIELD_STANDING;
        shield->inst = object_CreateInstance("shield");
        obj->inst = shield->inst;
        if (shield->inst == NULL) {
            _assert("shield->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shield.c", 357);
        }
        shield_InitFX(&shield->fx, shield->inst);
        shield->inst->obj->collide_shapes = NULL;
        shield->inst->obj->bound_radius2 = 1.0f;
        shield->inst->obj->bound_center.z = 0.0f;
        shield->inst->obj->bound_center.y = 0.0f;
        shield->inst->obj->bound_center.x = 0.0f;

        /* the band that runs up and down over the shield as long as it stands: its height is dir[1], and
           dir turns about z */
        ripple = shield_GetFreeRipple(&shield->fx);
        shield_InitRipple(ripple, &shield_col[SHIELD_COL_BAND], 1);
        ripple->min_dot = 40000.0f;
        ripple->dir[0] = 256;
        ripple->dir[2] = 0;
        ripple->dir[1] = 0;
        ripple->rot_z = 180.0f;
        ripple->rot_y = 0.0f;
        ripple->rot_x = 0.0f;
        ripple->flags |= RIPPLE_BY_HEIGHT;
        ripple->phase_rate = 0.0f;
        ripple->phase = 0.5f;

        shield->timer = 0.0f;
        shield->scale.x = 1.0f / shield->inst->obj->scale * record->scaling.x;
        shield->radius = shield->inst->obj->radius * shield->l3dParam->scaling.x;
        obj_common_MakeMatrix(&shield->inst->parts[0].matrix, &shield->common, shield->scale.x);
        message_JoinGroup(group_ids[GROUP_ENEMY_BUILDINGS], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        break;

    case MSG_DELETE:
        shield_FreeFX(&shield->fx);
        shield->l3dParam->ID = NODE_NIL;
        if (shield->state == SHIELD_STANDING) {
            l3d_AddMapNode(shield->l3dParam, &shield->l3dParam->position);
        }
        object_FreeInstance(shield->inst);
        break;

    case MSG_UPDATE: {
        float dt = *(float *)data;

        if (shield->state == SHIELD_STANDING) {
            if (shield->l3dParam->OnMapGrid != 0) {
                if (l3d_IsObjectInRange(&shield->common)) {
                    shield->OutOfRangeCount = 0;
                } else {
                    shield->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
                    if (shield->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                        message_DeleteObject(obj->id);
                        return 1;
                    }
                }
            }

            record = shield->l3dParam;
            if (record->CollapseFlag != 0 && game_flags[record->CollapseFlag] == record->CollapseFlagValue) {
                shield->state = SHIELD_TRIGGERED;
            }
            if (record->CollapseCounter != 0 && game_counters[record->CollapseCounter] >= record->CollapseCount) {
                shield->state = SHIELD_TRIGGERED;
            }

            shield->timer -= dt;
            if (shield->timer < 0.0f) {
                ripple = shield_GetFreeRipple(&shield->fx);
                if (ripple != NULL) {
                    shield_InitRipple(ripple, &shield_col[SHIELD_COL_IDLE], 3);
                    ripple->min_dot = 40000.0f;
                    ripple->rot_y = (float)(180 - rand() % 360);
                    if (fabs(ripple->rot_y) < 90.0) {
                        ripple->rot_y += ripple->rot_y < 0.0f ? -90.0f : 90.0f;
                    }
                    ripple->flags |= RIPPLE_BY_HEADING;
                    shield->timer = (float)(rand() & 0xff) * 1.0f / 255.0f + 1.0f;
                }
            }
        } else if (shield->state == SHIELD_TRIGGERED) {
            /* let the standing band run out, and start the one that grows over the shield from the top */
            for (i = 0; i < MAX_RIPPLES; i++) {
                if (shield->fx.ripple[i].flags != 0 && shield->fx.ripple[i].phase_rate == 0.0f) {
                    shield->fx.ripple[i].phase_rate = 1.0f;
                }
            }
            ripple = shield_GetFreeRipple(&shield->fx);
            if (ripple != NULL) {
                shield_InitRipple(ripple, &shield_col[SHIELD_COL_BAND], 1);
                ripple->dir[2] = 0;
                ripple->dir[0] = 0;
                ripple->dir[1] = -256;
                ripple->amplitude = 255.0f;
                ripple->flags |= RIPPLE_BY_HEIGHT;
                ripple->min_dot = 50000.0f;
                ripple->phase = 0.5f;
                ripple->phase_rate = 0.0f;
                shield->timer = 1.0f;
                shield->state = SHIELD_COLLAPSING;
            }
        } else if (shield->state == SHIELD_COLLAPSING) {
            /* the band grows from the y = -256 end as the timer runs from 1 to -1 */
            for (i = 0; i < MAX_RIPPLES; i++) {
                if (shield->fx.ripple[i].flags != 0 && shield->fx.ripple[i].dir[1] == -256) {
                    shield->fx.ripple[i].min_dot = shield->timer * 50000.0f;
                    break;
                }
            }
            shield->timer -= dt;
            if (shield->timer < -1.0f) {
                /* note: without a test that the loop found the band; it is there in this state */
                shield->fx.ripple[i].phase_rate = 0.5f;
                shield->state = SHIELD_FADING;
            }
        } else {
            for (i = 0; i < MAX_RIPPLES; i++) {
                if (shield->fx.ripple[i].flags != 0) {
                    break;
                }
            }
            if (i >= MAX_RIPPLES) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        shield_UpdateRipples(&shield->fx, dt);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        if (object_IsInstanceVisible(draw->view, shield->inst, &shield->common.pos, shield->radius)) {
            shield_ApplyRipples(&shield->fx);
            shield->inst->parts[0].next = draw->view->nodes;
            if (shield->inst->parts[0].next != NULL) {
                shield->inst->parts[0].next->prev = &shield->inst->parts[0];
            }
            shield->inst->parts[0].prev = NULL;
            draw->view->nodes = &shield->inst->parts[0];
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *damage = data;

        switch (damage->Weapon) {
        case 7:
            break;
        default:
            if (damage->Hit != NULL) {
                uchar *hit_col;

                i = SHIELD_COL_HIT_RED;
                switch (damage->Weapon) {
                case 0:
                case 1:
                case 3:
                case 5:
                case 6:
                    hit_col = shield_hit_col_red;
                    break;
                case 2:
                case 4:
                    hit_col = shield_hit_col_green;
                    i = SHIELD_COL_HIT_GREEN;
                    break;
                default:
                    hit_col = NULL;
                    break;
                }
                explosions_CreateColoredIonExplosion(&damage->Hit->pos, 0.2f, 1.4f, hit_col);
                sndAddEmitter(NULL, &shield->common.pos.x, &shield->common.vel.x, 16.0f, 0.8f, 0, FX_IMPACT, MAX_VOLUME, 80);
                if (shield->state == SHIELD_STANDING) {
                    ripple = shield_GetFreeRipple(&shield->fx);
                    if (ripple != NULL) {
                        hal_matrix inv_mtx;
                        hal_vec3 hit_dir;

                        hal_mtx_Invert(&inv_mtx, &shield->inst->parts[0].matrix);
                        hal_mtx_TransformVector(&inv_mtx, &damage->Hit->normal, &hit_dir);
                        hal_vec_Normalize(&hit_dir);
                        shield_InitRipple(ripple, &shield_col[i], 1);
                        ripple->min_dot = shield_hit_min_dot;
                        ripple->dir[0] = (short)(hit_dir.x * -256.0f);
                        ripple->dir[1] = (short)(hit_dir.y * -256.0f);
                        ripple->dir[2] = (short)(hit_dir.z * -256.0f);
                    }
                }
            }
            break;
        }
        if (damage->ShotID != NODE_NIL) {
            message_DeleteObject(damage->ShotID);
        }
        break;
    }
    }
    return 1;
}

/* Sets fx up for the instance inst: lists, for each vertex of its first part's mesh, the colour words
   of the face corners that use it (each vertex's list ends with a NULL), and clears the ripples. The
   mesh is the model's, which its instances share; only the quads of its first group that have a
   colour for each corner are listed. shield_FreeFX frees the list. */
void __cdecl shield_InitFX(shield_fx *fx, object_inst *inst)
{
    hal_mesh *mesh = inst->parts[0].meshes->instance_of;
    hal_prim_group *group;
    uint **ilist;
    uint *face;
    uint vert;
    int i;
    int corner;

    fx->mesh = mesh;
    group = inst->parts[0].meshes->instance_of->list.face;
    ilist = gsys_malloc((mesh->vertex_num + group->face_num * 4) * sizeof(uint *), 0);
    fx->ilist = ilist;
    if (ilist == NULL) {
        _assert("ilist != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shield.c", 113);
    }

    for (vert = 0; vert < mesh->vertex_num; vert++) {
        i = group->face_num;
        for (face = group->faces; i > 0; i--) {
            if ((face[0] & HAL_FACE_QUAD) != 0 && (face[0] & HAL_FACE_VERTEX_COLORS) != 0) {
                ushort *vert_idx = (ushort *)&face[(face[1] & HAL_FACE_MODE_VERTICES) >> 18];

                for (corner = 0; corner < 4; corner++) {
                    if (vert_idx[corner] == vert) {
                        *ilist = &face[((face[1] & HAL_FACE_MODE_COLORS) >> 12) + corner];
                        ilist++;
                    }
                }
            }
            face += (face[1] & HAL_FACE_MODE_SIZE) >> 24;
        }
        *ilist = NULL;
        ilist++;
    }

    for (i = 0; i < MAX_RIPPLES; i++) {
        fx->ripple[i].flags = 0;
    }
    mesh->format |= HAL_MESH_CACHE | HAL_MESH_NO_FOG | EFFECT_MESH_FORMAT;
}

/* Colours the vertices of the shield's mesh from the ripples in use: a ripple adds to each
   vertex whose weight is over its min_dot a colour between its first (at min_dot) and its second (at
   a weight of 65536). The sum, held to 0 to 255, goes into every face corner that fx->ilist lists for
   the vertex (0 where no ripple reaches). The mesh is marked dynamic, so that it is compiled again
   with the new colours. */
void __cdecl shield_ApplyRipples(shield_fx *fx)
{
    hal_vec3s *vert = fx->mesh->vertices;
    uint **ilist = fx->ilist;
    int verts_left;

    for (verts_left = fx->mesh->vertex_num; verts_left > 0; verts_left--, vert++, ilist++) {
        float r;
        float g;
        float b;
        float a;
        shield_ripple *ripple;
        uint color;
        int i;

        r = g = b = a = 0.0f;
        for (i = 0, ripple = fx->ripple; i < MAX_RIPPLES; i++, ripple++) {
            float weight;

            if (ripple->flags == 0) {
                continue;
            }
            if ((ripple->flags & RIPPLE_BY_HEADING) != 0) {
                weight = (float)sqrt(vert->x * vert->x + vert->z * vert->z);
                if (weight > 0.0f) {
                    weight = (float)(ripple->dir[0] * vert->x + ripple->dir[2] * vert->z) * 256.0f / weight;
                }
            } else if ((ripple->flags & RIPPLE_BY_HEIGHT) != 0) {
                weight = vert->y < ripple->dir[1] ? (256.0f - (float)(ripple->dir[1] - vert->y)) * 256.0f
                                                  : (256.0f - (float)(vert->y - ripple->dir[1])) * 256.0f;
            } else {
                weight = (float)(ripple->dir[0] * vert->x + ripple->dir[1] * vert->y + ripple->dir[2] * vert->z);
            }
            weight -= ripple->min_dot;
            if (weight <= 0.0f) {
                continue;
            }
            weight /= 65536.0f - ripple->min_dot;
            r += (float)ripple->rgb[0] + ripple->drgb[0] * weight;
            g += (float)ripple->rgb[1] + ripple->drgb[1] * weight;
            b += (float)ripple->rgb[2] + ripple->drgb[2] * weight;
            a += (float)ripple->alpha + ripple->dalpha * weight;
        }

        r = CLAMP_COLOR(r);
        g = CLAMP_COLOR(g);
        b = CLAMP_COLOR(b);
        a = CLAMP_COLOR(a);
        color = (int)a << 24 | (int)b << 16 | (int)g << 8 | (int)r;
        while (*ilist != NULL) {
            **ilist = color;
            ilist++;
        }
    }
    fx->mesh->format |= HAL_MESH_DYNAMIC;
    fx->mesh->format &= ~0x180;
}

/* Advances the ripples in use by dt seconds. One whose phase reaches 1 ends; the others turn their
   direction by their rates (degrees a second), brought back to length 256, and get the alpha
   amplitude * sin(phase * pi). */
void __cdecl shield_UpdateRipples(shield_fx *fx, float dt)
{
    shield_ripple *ripple;
    int i;

    for (i = 0, ripple = fx->ripple; i < MAX_RIPPLES; i++, ripple++) {
        if (ripple->flags == 0) {
            continue;
        }
        ripple->phase += ripple->phase_rate * dt;
        if (ripple->phase < 1.0f) {
            hal_matrix rot_mtx;
            hal_vec3 dir;
            hal_vec3 rotated;
            float scale;

            hal_mtx_SetRotateX(&rot_mtx, ripple->rot_x * dt);
            if (ripple->rot_y != 0.0f) {
                hal_mtx_RotateY(&rot_mtx, ripple->rot_y * dt);
            }
            if (ripple->rot_z != 0.0f) {
                hal_mtx_RotateZ(&rot_mtx, ripple->rot_z * dt);
            }
            dir.x = (float)ripple->dir[0];
            dir.y = (float)ripple->dir[1];
            dir.z = (float)ripple->dir[2];
            hal_mtx_TransformVector(&rot_mtx, &dir, &rotated);
            scale = (float)(sqrt(rotated.x * rotated.x + rotated.y * rotated.y + rotated.z * rotated.z) / 256.0);
            if (scale > 0.0f) {
                ripple->dir[0] = (short)(rotated.x / scale);
                ripple->dir[1] = (short)(rotated.y / scale);
                ripple->dir[2] = (short)(rotated.z / scale);
            }
            ripple->dalpha = (float)(sin(ripple->phase * 3.1415927f) * ripple->amplitude);
        } else {
            ripple->flags = 0;
        }
    }
}

/* Frees the list of colour words that shield_InitFX made. */
void __cdecl shield_FreeFX(shield_fx *fx)
{
    gsys_free(fx->ilist);
}

/* Returns the first ripple that is not in use, or NULL. It stays free until shield_InitRipple. */
shield_ripple *__cdecl shield_GetFreeRipple(shield_fx *fx)
{
    int i;

    for (i = 0; i < MAX_RIPPLES; i++) {
        if (fx->ripple[i].flags == 0) {
            return &fx->ripple[i];
        }
    }
    return NULL;
}

/* Starts a ripple in one of the num_colors pairs of colours at colors, picked at random: the first
   colour of the pair at its edge, the second at its middle. It lasts a second and does not
   turn, and shield_UpdateRipples takes its alpha up to 128 and back; the caller changes what it wants
   otherwise. */
void __cdecl shield_InitRipple(shield_ripple *r, hal_rgba *colors, int num_colors)
{
    hal_matrix rot;

    hal_mtx_SetRotateY(&rot, (float)rand());
    colors += rand() % num_colors * 2;
    /* note: all three go into dir[0]; dir[1] and dir[2] keep what the last ripple here left */
    r->dir[0] = (short)(rot.rot[0] * 256.0f);
    r->dir[0] = (short)(rot.rot[3] * 256.0f);
    r->dir[0] = (short)(rot.rot[6] * 256.0f);
    r->rgb[0] = colors[0].r;
    r->rgb[1] = colors[0].g;
    r->rgb[2] = colors[0].b;
    r->alpha = 0;
    r->drgb[0] = (float)(colors[1].r - colors[0].r);
    r->drgb[1] = (float)(colors[1].g - colors[0].g);
    r->drgb[2] = (float)(colors[1].b - colors[0].b);
    r->dalpha = 255.0f;
    r->min_dot = 0.0f;
    r->flags = RIPPLE_ACTIVE;
    r->rot_x = 0.0f;
    r->rot_y = 0.0f;
    r->rot_z = 0.0f;
    r->phase = 0.0f;
    r->phase_rate = 1.0f;
    r->amplitude = 128.0f;
}

/* Object handler of a shield that follows another object. MSG_NEW takes a SHIELD_NEW_MSG as data: the
   shield's place in the world, its size, the object to follow and the model. The parent has to exist
   then and at every update. The shield is drawn only while a ripple runs, and only hits start one.
   MSG_DAMAGE deletes the shot it names. Always returns 1. */
int __cdecl shield_AttachedHandler(message_obj *obj, ushort msg, void *data)
{
    SHIELD_OBJECT_VARS *shield = obj->data;

    switch (msg) {
    case MSG_NEW: {
        SHIELD_NEW_MSG *new_msg = data;
        obj_common *parent_common;
        hal_matrix parent_mtx;
        hal_matrix inv_parent_mtx;
        obj_common rel_common;
        hal_vec3 rel_pos;
        float scale;

        shield = gsys_malloc(sizeof(SHIELD_OBJECT_VARS), 0);
        obj->data = shield;
        if (shield == NULL) {
            _assert("shield != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shield.c", 652);
        }
        obj->common = &shield->common;
        shield->common = new_msg->common;
        shield->state = SHIELD_STANDING;
        shield->inst = object_CreateInstance(new_msg->model_name);
        obj->inst = shield->inst;
        if (shield->inst == NULL) {
            _assert("shield->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shield.c", 660);
        }
        shield_InitFX(&shield->fx, shield->inst);
        shield->inst->obj->collide_shapes = NULL;

        scale = 1.0f / shield->inst->obj->scale;
        shield->scale.x = scale * new_msg->scale.x;
        shield->scale.y = scale * new_msg->scale.y;
        shield->scale.z = scale * new_msg->scale.z;
        /* the largest of the three */
        scale = shield->scale.x;
        if (shield->scale.y > scale) {
            scale = shield->scale.y;
        }
        if (shield->scale.z > scale) {
            scale = shield->scale.z;
        }
        shield->radius = shield->inst->obj->radius * scale;
        message_JoinGroup(group_ids[GROUP_ENEMY_BUILDINGS], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);

        /* the shield's place in the parent's own space */
        shield->parent = new_msg->parent;
        parent_common = message_GetCommon(new_msg->parent);
        obj_common_MakeMatrix(&parent_mtx, parent_common, 1.0f);
        parent_mtx.pos[0] = parent_mtx.pos[1] = parent_mtx.pos[2] = 0.0f;
        hal_mtx_Invert(&inv_parent_mtx, &parent_mtx);
        rel_pos.x = shield->common.pos.x - parent_common->pos.x;
        rel_pos.y = shield->common.pos.y - parent_common->pos.y;
        rel_pos.z = shield->common.pos.z - parent_common->pos.z;
        hal_mtx_TransformPoint(&inv_parent_mtx, &rel_pos, &rel_common.pos);
        hal_mtx_TransformPoint(&inv_parent_mtx, &shield->common.dir, &rel_common.dir);
        hal_mtx_TransformPoint(&inv_parent_mtx, &shield->common.down, &rel_common.down);
        obj_common_MakeMatrix(&shield->rel_mtx, &rel_common, 1.0f);
        break;
    }

    case MSG_DELETE:
        shield_FreeFX(&shield->fx);
        object_FreeInstance(shield->inst);
        break;

    case MSG_UPDATE: {
        float dt = *(float *)data;
        obj_common *parent_common = message_GetCommon(shield->parent);
        hal_matrix parent_mtx;
        hal_matrix world_mtx;

        obj_common_MakeMatrix(&parent_mtx, parent_common, 1.0f);
        hal_mtx_Multiply(&parent_mtx, &shield->rel_mtx, &world_mtx);
        obj_common_SetFromMatrix(&shield->common, &world_mtx);
        shield->common.vel = parent_common->vel;
        shield_UpdateRipples(&shield->fx, dt);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw = data;
        int i;

        for (i = 0; i < MAX_RIPPLES; i++) {
            if (shield->fx.ripple[i].flags != 0) {
                break;
            }
        }
        if (i >= MAX_RIPPLES) {
            break;
        }
        if (object_IsInstanceVisible(draw->view, shield->inst, &shield->common.pos, shield->radius)) {
            obj_common_MakeMatrixPerAxis(&shield->inst->parts[0].matrix, &shield->common, &shield->scale);
            shield_ApplyRipples(&shield->fx);
            shield->inst->parts[0].next = draw->view->nodes;
            if (shield->inst->parts[0].next != NULL) {
                shield->inst->parts[0].next->prev = &shield->inst->parts[0];
            }
            shield->inst->parts[0].prev = NULL;
            draw->view->nodes = &shield->inst->parts[0];
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *damage = data;

        switch (damage->Weapon) {
        case 7:
            break;
        default: {
            int col_index = SHIELD_COL_HIT_RED;

            if (damage->Hit != NULL) {
                shield_ripple *ripple;
                uchar *hit_col;

                switch (damage->Weapon) {
                case 0:
                case 1:
                case 3:
                case 5:
                case 6:
                    hit_col = shield_hit_col_red;
                    break;
                case 2:
                case 4:
                    hit_col = shield_hit_col_green;
                    col_index = SHIELD_COL_HIT_GREEN;
                    break;
                default:
                    hit_col = NULL;
                    break;
                }
                explosions_CreateColoredIonExplosion(&damage->Hit->pos, 0.2f, 1.4f, hit_col);
                sndAddEmitter(NULL, &shield->common.pos.x, &shield->common.vel.x, 16.0f, 0.8f, 0, FX_IMPACT, MAX_VOLUME, 80);
                ripple = shield_GetFreeRipple(&shield->fx);
                if (ripple != NULL) {
                    hal_matrix inv_mtx;
                    hal_vec3 hit_dir;

                    hal_mtx_Invert(&inv_mtx, &shield->inst->parts[0].matrix);
                    hal_mtx_TransformVector(&inv_mtx, &damage->Hit->normal, &hit_dir);
                    hal_vec_Normalize(&hit_dir);
                    shield_InitRipple(ripple, &shield_col[col_index], 1);
                    ripple->min_dot = shield_hit_min_dot;
                    ripple->dir[0] = (short)(hit_dir.x * -256.0f);
                    ripple->dir[1] = (short)(hit_dir.y * -256.0f);
                    ripple->dir[2] = (short)(hit_dir.z * -256.0f);
                }
            }
            break;
        }
        }
        if (damage->ShotID != NODE_NIL) {
            message_DeleteObject(damage->ShotID);
        }
        break;
    }
    }
    return 1;
}

/* Loads the colours of the ripples (resource shield_PAL). Called while a level's objects load. */
void __cdecl shield_LoadPalette(void)
{
    shield_col = data_LoadResource("shield_PAL");
    if (shield_col == NULL) {
        _assert("shield_col != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shield.c", 856);
    }
}
