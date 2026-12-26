#include "rs3d_decls.h"

/* particle.c: the particle emitters behind the game's smoke, fire, sparks, dust and spray. An emitter is a
   message object with a copy of its particle_desc, and may follow another object and have up to two forces;
   all emitters take their particles from one pool of 128, particle_pool, and make none while it has no free
   one. A particle is a sprite, or with PARTICLE_OBJECT an object of the description's handler. The place of
   a particle is relative to its emitter, and its sprite is drawn four times as far out as that, so that
   sprites fly at four times the description's velocity, less its drag. particle_Init loads the pool, the sprite materials
   and the color ramps for a level, a cut scene and the title's showroom. */

#ifndef MAX_PARTICLES
#define MAX_PARTICLES 128
#endif
#ifndef PARTICLE_COLORS
#define PARTICLE_COLORS 128 /* colors in the table "part_pal"; their alphas follow them, in the r of as many entries more */
#endif
#ifndef PARTICLE_RAMP_COLORS
#define PARTICLE_RAMP_COLORS 16 /* colors of one ramp in particle_colors */
#endif
#ifndef MAX_ATTACHMENTS
#define MAX_ATTACHMENTS 2
#endif
#ifndef MIN_FREE_OBJECT
#define MIN_FREE_OBJECT 4
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4
#endif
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
#ifndef MSG_GET_EMITTER
#define MSG_GET_EMITTER 0x1000
#endif

/* An index into group_ids: effects, static objects and wrecks, which GameLoop_Run sends MSG_UPDATE and
   MSG_DRAW. */
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif

/* particle_desc.flags, copied to particle.flags */
#ifndef PARTICLE_TRANSPARENT
#define PARTICLE_TRANSPARENT 0x1
#endif
#ifndef PARTICLE_FOLLOW_DIR
#define PARTICLE_FOLLOW_DIR 0x2
#endif
#ifndef PARTICLE_RANDOM_FLIP
#define PARTICLE_RANDOM_FLIP 0x8
#endif
#ifndef PARTICLE_ANIM_ONCE
#define PARTICLE_ANIM_ONCE 0x10
#endif
#ifndef PARTICLE_ANIM_LOOP
#define PARTICLE_ANIM_LOOP 0x20
#endif
#ifndef PARTICLE_OBJECT
#define PARTICLE_OBJECT 0x40
#endif
#ifndef PARTICLE_OBJECT_LARGE
#define PARTICLE_OBJECT_LARGE 0x80
#endif

#ifndef HAL_MESH_BILLBOARDS
#define HAL_MESH_BILLBOARDS 0x40000000
#endif
#ifndef SFX_SPRITE_TRANSPARENT
#define SFX_SPRITE_TRANSPARENT 0x100
#endif
#ifndef SFX_SPRITE_COLORED
#define SFX_SPRITE_COLORED 0x200
#endif
#ifndef SFX_SPRITE_QUARTER_TURN
#define SFX_SPRITE_QUARTER_TURN 0x400
#endif
#ifndef SFX_SPRITE_FLIP_U
#define SFX_SPRITE_FLIP_U 0x800
#endif
#ifndef SFX_SPRITE_FLIP_V
#define SFX_SPRITE_FLIP_V 0x1000
#endif

#define SQUARE(x) ((x) * (x))
#ifndef CARDINAL_AXIS_X
#define CARDINAL_AXIS_X 0
#endif

/* Allocates the particle pool with all its particles in the free list, and loads the sprite
   materials "part_spr" and the color table "part_pal", whose alphas it moves into the colors. */
void __cdecl particle_Init(void)
{
    int i;

    particle_pool = gsys_malloc(MAX_PARTICLES * sizeof(particle), 0);
    if (particle_pool == NULL) {
        _assert("particle_pool != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\particle.c", 72);
    }
    for (i = 0; i < MAX_PARTICLES; i++) {
        particle_pool[i].prev = (ushort)((i == 0) ? NODE_NIL : i - 1);
        particle_pool[i].next = (ushort)((i == MAX_PARTICLES - 1) ? NODE_NIL : i + 1);
    }
    particle_free = 0;
    particle_mats = hal_helper_LoadMaterialList("part_spr", NULL, NULL, 0, 0);
    particle_colors = data_LoadResource("part_pal");
    if (particle_colors == NULL) {
        _assert("particle_colors != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\particle.c", 88);
    }
    for (i = 0; i < PARTICLE_COLORS; i++) {
        particle_colors[i].a = particle_colors[PARTICLE_COLORS + i].r;
    }
}

/* Frees the particle pool, the list of sprite materials and the color table. */
void __cdecl particle_Exit(void)
{
    gsys_free(particle_pool);
    gsys_free(particle_mats);
    gsys_free(particle_colors);
}

/* Creates an emitter object from a description, which is copied. Its sprites are seen to fly at 4 * (1 - drag)
   times the description's velocity (see the note in particle_EmitterHandler). Returns the object's id. */
ushort __cdecl particle_CreateEmitter(particle_desc *desc)
{
    return message_CreateObject(particle_EmitterHandler, desc, OBJ_UMEM_OWN, 15);
}

/* Deletes an emitter object, and with it its particles. */
void __cdecl particle_DeleteEmitter(ushort id)
{
    message_DeleteObject(id);
}

/* Adds a force to an emitter, which keeps the pointer, not a copy. Does nothing for NODE_NIL, or
   when the emitter has two forces already. */
void __cdecl particle_AddAttachment(ushort emitter, particle_force *attachment)
{
    particle_emitter *vars = NULL;
    int i;

    if (emitter != NODE_NIL) {
        message_Send(emitter, MSG_GET_EMITTER, &vars);
        if (vars != NULL) {
            for (i = 0; i < MAX_ATTACHMENTS; i++) {
                if (vars->attached[i] == NULL) {
                    vars->attached[i] = attachment;
                    vars->attached[i + 1] = NULL;
                    break;
                }
            }
        }
    }
}

/* Makes an emitter move with the object target. offset, where it is not NULL, is the emitter's place
   in the target's frame; velocity_scale is the share of the target's velocity that new particles
   get, which their sprites show four times over (see the note in particle_EmitterHandler). The emitter
   ends when the target is gone. An emitter that follows an object already keeps that one and takes only
   the offset and the scale. Does nothing when either id is NODE_NIL. */
void __cdecl particle_FollowObject(ushort emitter, ushort target, hal_vec3 *offset, float velocity_scale)
{
    particle_emitter *vars = NULL;

    if (emitter != NODE_NIL && target != NODE_NIL) {
        message_Send(emitter, MSG_GET_EMITTER, &vars);
        if (vars != NULL) {
            if (vars->follow == NODE_NIL) {
                vars->follow = message_CreateWatchGroup(emitter, target);
            }
            if (offset != NULL) {
                vars->follow_offset = *offset;
            }
            vars->velocity_scale = velocity_scale;
        }
    }
}

/* Moves an emitter to pos. Does nothing for NODE_NIL. */
void __cdecl particle_SetEmitterPos(ushort emitter, hal_vec3 *pos)
{
    particle_emitter *vars = NULL;

    if (emitter != NODE_NIL) {
        message_Send(emitter, MSG_GET_EMITTER, &vars);
        if (vars != NULL) {
            vars->desc.pos = *pos;
        }
    }
}

/* Returns the emitter behind an emitter object's id, or NULL. */
particle_emitter * __cdecl particle_GetEmitter(ushort id)
{
    particle_emitter *vars = NULL;

    if (id != NODE_NIL) {
        message_Send(id, MSG_GET_EMITTER, &vars);
        if (vars != NULL) {
            return vars;
        }
    }
    return NULL;
}

/* The message handler of an emitter object. param is the particle_desc to copy for MSG_NEW, the time
   step (a float) for MSG_UPDATE, the DRAW_MSG for MSG_DRAW, and where to store the particle_emitter
   pointer for MSG_GET_EMITTER. Returns 1 always.
   MSG_UPDATE only adds up the time and the particles due; MSG_DRAW moves the emitter with the object
   it follows, creates the particles due, moves all of them and, when the emitter's sphere (cull_radius)
   is in view, links their sprites into the view. An emitter whose count or rate runs out, or whose
   followed object is gone, is dead: from the next MSG_UPDATE on it creates no more particles, and it
   deletes itself once its last one is gone. */
int __cdecl particle_EmitterHandler(message_obj *obj, ushort msg, void *param)
{
    particle_emitter *vars = obj->data;
    DRAW_MSG *draw;
    ushort target;
    obj_common *common;
    hal_matrix target_matrix;
    hal_vec3 move;
    hal_vec3 spawn_pos;
    float emitted;
    float frac;

    switch (msg) {
    case MSG_NEW:
        vars = gsys_malloc(sizeof(particle_emitter), 0);
        obj->data = vars;
        if (vars == NULL) {
            _assert("vars != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\particle.c", 220);
        }
        gsys_memcpy(&vars->desc, param, sizeof(particle_desc));
        vars->emit_accum = 0.0f;
        vars->elapsed = 0.0f;
        vars->particles = NODE_NIL;
        vars->attached[0] = NULL;
        vars->follow = NODE_NIL;
        vars->follow_offset.x = vars->follow_offset.y = vars->follow_offset.z = 0.0f;
        vars->velocity.x = vars->velocity.y = vars->velocity.z = 0.0f;
        vars->dead = 0;
        vars->part.next = vars->part.prev = vars->part.parent = vars->part.child = NULL;
        vars->part.meshes = &vars->mesh;
        vars->part.field_0x14 = 0;
        vars->mesh.next = vars->mesh.prev = vars->mesh.instance_of = NULL;
        vars->mesh.lights = NULL;
        vars->mesh.vertex_num = vars->mesh.num_normals = 0;
        vars->mesh.format = vars->desc.mesh_flags | HAL_MESH_BILLBOARDS;
        vars->mesh.list.sprite = NULL;
        hal_InitMesh(&vars->mesh);
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_DELETE:
        message_FreeGroup(vars->follow);
        if (vars->particles != NODE_NIL) {
            /* a step longer than any particle's life frees them all */
            move.x = move.y = move.z = 0.0f;
            particle_UpdateParticles(vars, 10000.0f, &move, NULL, NULL);
            if (vars->particles != NODE_NIL) {
                _assert("vars->particles == NODE_NIL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\particle.c", 260);
            }
        }
        break;

    case MSG_UPDATE: {
        float *dt = param;

        if (vars->dead) {
            vars->emit_accum = 0.0f;
            if (vars->particles == NODE_NIL) {
                message_DeleteObject(obj->id);
            }
        } else {
            vars->emit_accum += ((float)(rand() % 100) * vars->desc.rate_random / 100.0f + vars->desc.rate) * *dt;
        }
        vars->elapsed += *dt;
        break;
    }

    case MSG_DRAW:
        draw = param;
        move.x = move.y = move.z = 0.0f;
        if (vars->follow != NODE_NIL && vars->elapsed > 0.0f) {
            target = message_GetWatchedObject(vars->follow);
            if (target != NODE_NIL) {
                common = message_GetCommon(target);
                obj_common_MakeMatrix(&target_matrix, common, 1.0f);
                hal_mtx_TransformPoint(&target_matrix, &vars->follow_offset, &move);
                move.x -= vars->desc.pos.x;
                vars->desc.pos.x += move.x;
                move.y -= vars->desc.pos.y;
                vars->desc.pos.y += move.y;
                move.z -= vars->desc.pos.z;
                vars->desc.pos.z += move.z;
                vars->velocity.x = move.x / vars->elapsed * vars->velocity_scale;
                vars->velocity.y = move.y / vars->elapsed * vars->velocity_scale;
                vars->velocity.z = move.z / vars->elapsed * vars->velocity_scale;
                if ((vars->desc.flags & PARTICLE_FOLLOW_DIR) && vars->emit_accum > 1.0f) {
                    vars->desc.dir = common->dir;
                    hal_vec_Cross(&vars->desc.side, &common->dir, &common->down);
                }
            } else {
                vars->dead = 1;
            }
        }

        /* a particle's place is relative to the emitter, and its sprite is drawn at four times that
           distance (see the note below): a quarter of the movement taken back leaves the sprites
           where they were */
        move.x = -move.x / 4.0f;
        move.y = -move.y / 4.0f;
        move.z = -move.z / 4.0f;

        if (vars->emit_accum >= 1.0f) {
            for (emitted = 1.0f; vars->emit_accum >= emitted; emitted += 1.0f) {
                frac = -1.0f + emitted / vars->emit_accum;
                spawn_pos.x = move.x * frac;
                spawn_pos.y = move.y * frac;
                spawn_pos.z = move.z * frac;
                particle_AddParticle(vars, &vars->velocity, &vars->particles, &spawn_pos);
                if (vars->desc.count > 0) {
                    vars->desc.count--;
                    if (vars->desc.count == 0) {
                        vars->dead = 1;
                        break;
                    }
                }
            }
            vars->emit_accum -= emitted - 1.0f;
        }
        vars->desc.rate -= vars->desc.rate_decay * vars->elapsed;
        if (vars->desc.rate < 0.0f) {
            vars->dead = 1;
        }

        vars->mesh.list.sprite = NULL;
        particle_UpdateParticles(vars, vars->elapsed, &move, &vars->mesh.list.sprite, draw);
        vars->elapsed = 0.0f;
        if (vars->mesh.list.sprite != NULL) {
            /* note: hal_mtx_SetTranslate sets the whole matrix, so this scale is lost, and the sprites,
               whose places particle_UpdateParticles sets four times too far out, stay there */
            hal_mtx_SetScale(&vars->part.matrix, 0.25f, 0.25f, 0.25f);
            hal_mtx_SetTranslate(&vars->part.matrix, vars->desc.pos.x, vars->desc.pos.y, vars->desc.pos.z);
            if (hal_IsSphereVisible(draw->view, NULL, &vars->desc.pos, vars->desc.cull_radius, NULL)) {
                vars->part.next = draw->view->nodes;
                if (vars->part.next != NULL) {
                    vars->part.next->prev = &vars->part;
                }
                vars->part.prev = NULL;
                draw->view->nodes = &vars->part;
            }
        }
        break;

    case MSG_GET_EMITTER:
        *(particle_emitter **)param = vars;
        break;
    }
    return 1;
}

/* Takes a particle from the free list and starts it as the emitter's description says: at pos
   (relative to the emitter) or at a random place on the disc of the description's radius around it,
   with the description's velocity, spread at random, plus vel. A particle with PARTICLE_OBJECT gets
   an object of the description's handler, the others a sprite. The particle goes to the head of
   list, unless list is NULL. Returns its index in the pool, or NODE_NIL when no particle is free or,
   for one with an object, when next_free_obj is below MIN_FREE_OBJECT. */
ushort __cdecl particle_AddParticle(particle_emitter *emitter, hal_vec3 *vel, ushort *list, hal_vec3 *pos)
{
    ushort slot = particle_free;
    particle *p;
    hal_vec3 dir;
    hal_quat quat_dir;
    hal_quat quat_side;
    hal_quat quat;

    if (slot == NODE_NIL) {
        return NODE_NIL;
    }
    if ((emitter->desc.flags & PARTICLE_OBJECT) && next_free_obj < MIN_FREE_OBJECT) {
        return NODE_NIL;
    }

    p = &particle_pool[slot];
    particle_free = p->next;
    if (particle_free != NODE_NIL) {
        particle_pool[particle_free].prev = NODE_NIL;
    }
    if (list != NULL) {
        p->next = *list;
        if (p->next != NODE_NIL) {
            particle_pool[p->next].prev = slot;
        }
        p->prev = NODE_NIL;
        *list = slot;
    }
    p->flags = emitter->desc.flags;

    if (emitter->desc.radius != 0.0f) {
        float dist;

        hal_vec_Cross(&dir, &emitter->desc.dir, &emitter->desc.side);
        hal_quat_SetAxisAngleNormalized(&quat_dir, &dir, (float)(rand() % 360));
        hal_quat_RotateVector(&quat_dir, &emitter->desc.dir, &dir);
        dist = (float)(rand() % 100) * emitter->desc.radius / 100.0f;
        p->pos.x = dist * dir.x + pos->x;
        p->pos.y = dist * dir.y + pos->y;
        p->pos.z = dist * dir.z + pos->z;
    } else {
        p->pos = *pos;
    }

    /* the velocity, turned by up to half of each spread about the two axes */
    if (emitter->desc.spread_dir != 0) {
        hal_quat_SetAxisAngle(&quat_dir, &emitter->desc.dir,
                              (float)((short)((ushort)rand() % emitter->desc.spread_dir) - emitter->desc.spread_dir / 2));
    } else {
        hal_quat_SetCardinalAxisAngle(&quat_dir, CARDINAL_AXIS_X, 0.0f);
    }
    if (emitter->desc.spread_side != 0) {
        hal_quat_SetAxisAngle(&quat_side, &emitter->desc.side,
                              (float)((short)((ushort)rand() % emitter->desc.spread_side) - emitter->desc.spread_side / 2));
    } else {
        hal_quat_SetCardinalAxisAngle(&quat_side, CARDINAL_AXIS_X, 0.0f);
    }
    hal_quat_Multiply(&quat_dir, &quat_side, &quat);
    if (emitter->desc.speed_random != 0.0f) {
        float speed = (float)(rand() % 100) * emitter->desc.speed_random / 100.0f + 1.0f
                      - emitter->desc.speed_random / 2.0f;

        hal_quat_RotateVector(&quat, &emitter->desc.velocity, &dir);
        p->vel.x = dir.x * speed;
        p->vel.y = dir.y * speed;
        p->vel.z = dir.z * speed;
    } else {
        hal_quat_RotateVector(&quat, &emitter->desc.velocity, &p->vel);
    }
    /* note: the test covers x alone; y and z are read through a NULL vel too (the only caller passes
       one that is not NULL) */
    if (vel != NULL) {
        p->vel.x += vel->x;
    }
    p->vel.y += vel->y;
    p->vel.z += vel->z;

    p->life = (float)(rand() % 100) * emitter->desc.life_random / 100.0f + emitter->desc.life;

    if (emitter->desc.flags & PARTICLE_OBJECT) {
        /* such a particle has its object where the others have their animation */
        particle_object *object = &p->vars.object;
        particle_msg msg;

        object->life = p->life;
        msg.emitter = emitter;
        msg.particle = p;
        msg.dt = 0.0f;
        msg.draw = NULL;
        object->id = message_CreateObject(emitter->desc.handler, &msg,
                                          (emitter->desc.flags & PARTICLE_OBJECT_LARGE) ? OBJ_UMEM_LARGE : OBJ_UMEM_SMALL, 15);
        object->watch = message_CreateWatchGroup(NODE_NIL, object->id);
    } else {
        p->sprite.flags = 0;
        if (emitter->desc.flags & PARTICLE_RANDOM_FLIP) {
            p->sprite.flags |= rand() & (SFX_SPRITE_QUARTER_TURN | SFX_SPRITE_FLIP_U | SFX_SPRITE_FLIP_V);
        }

        /* frames and colors are counted in 1/256 */
        p->frames = emitter->desc.frames;
        if (emitter->desc.num_frames > 1) {
            p->vars.anim.frame_end = emitter->desc.num_frames << 8;
            p->vars.anim.frame_rate = (ushort)((emitter->desc.flags & (PARTICLE_ANIM_ONCE | PARTICLE_ANIM_LOOP))
                                         ? (float)emitter->desc.frame_rate
                                         : (float)p->vars.anim.frame_end / p->life);
        } else {
            p->vars.anim.frame_end = 1 << 8;
            p->vars.anim.frame_rate = 0;
        }
        p->vars.anim.frame_pos = 0;
        p->sprite.material = p->frames[0];

        p->colors = emitter->desc.colors;
        if (emitter->desc.num_colors > 0) {
            p->vars.anim.color_end = emitter->desc.num_colors << 8;
            p->vars.anim.color_rate = (ushort)((float)p->vars.anim.color_end / p->life);
            p->sprite.flags |= SFX_SPRITE_COLORED;
            p->sprite.rgba = p->colors[0];
        } else {
            p->vars.anim.color_end = 1 << 8;
            p->vars.anim.color_rate = 0;
        }
        p->vars.anim.color_pos = 0;

        p->sprite.width = p->sprite.height = (float)emitter->desc.start_size / 256.0f;
        if (emitter->desc.end_size != 0 && emitter->desc.end_size != emitter->desc.start_size) {
            p->size_rate = (short)((float)(emitter->desc.end_size - emitter->desc.start_size) / p->life);
        } else {
            p->size_rate = 0;
        }
        if (emitter->desc.flags & PARTICLE_TRANSPARENT) {
            p->sprite.flags |= SFX_SPRITE_TRANSPARENT;
        }
    }
    return slot;
}

/* Ages the emitter's particles by dt and frees those whose life is over or whose object is gone,
   deleting an object that is left. The emitter's forces change the velocity of the others, which then
   move by it, less the share the emitter's drag takes, and by move. A particle with an object sends it MSG_DRAW
   with a particle_msg; the others step their animation, color and size, and go to the head of the
   sprite list *draw_list, unless draw_list is NULL. draw is only passed on in the particle_msg. */
void __cdecl particle_UpdateParticles(particle_emitter *emitter, float dt, hal_vec3 *move, sfx_sprite **draw_list,
                                      DRAW_MSG *draw)
{
    float drag = emitter->desc.drag;
    particle_force **forces = emitter->attached;
    float x, y, z; /* the sum of the forces' accelerations, then the change of the velocity, then the way */
    float base_x, base_y, base_z;
    ushort num_positional;
    ushort index;
    ushort next;
    ushort i;

    x = y = z = 0.0f;
    num_positional = 0;
    for (i = 0; forces[i] != NULL; i++) {
        if (!forces[i]->positional) {
            x += forces[i]->accel.x;
            y += forces[i]->accel.y;
            z += forces[i]->accel.z;
        } else {
            num_positional++;
        }
    }
    base_x = x * dt;
    base_y = y * dt;
    base_z = z * dt;
    if (num_positional == 0) {
        forces = NULL;
    }

    for (index = emitter->particles; index != NODE_NIL; index = next) {
        particle *p = &particle_pool[index];

        next = p->next;
        p->life -= dt;
        if (p->life < 0.0f
            || ((p->flags & PARTICLE_OBJECT)
                && message_GetWatchedObject(p->vars.object.watch) == NODE_NIL)) {
            if (p->flags & PARTICLE_OBJECT) {
                particle_object *object = &p->vars.object;

                if (message_GetWatchedObject(object->watch) != NODE_NIL) {
                    message_DeleteObject(object->id);
                }
                message_FreeGroup(object->watch);
            }
            if (p->prev != NODE_NIL) {
                particle_pool[p->prev].next = next;
                if (next != NODE_NIL) {
                    particle_pool[next].prev = p->prev;
                }
            } else {
                emitter->particles = next;
                if (next != NODE_NIL) {
                    particle_pool[next].prev = NODE_NIL;
                }
            }
            p->next = particle_free;
            if (particle_free != NODE_NIL) {
                particle_pool[particle_free].prev = index;
            }
            p->prev = NODE_NIL;
            particle_free = index;
            continue;
        }

        x = base_x;
        y = base_y;
        z = base_z;
        if (forces != NULL) {
            for (i = 0; forces[i] != NULL; i++) {
                if (forces[i]->positional) {
                    float dist_sq = SQUARE(p->pos.x + emitter->desc.pos.x - forces[i]->pos.x)
                                    + SQUARE(p->pos.y + emitter->desc.pos.y - forces[i]->pos.y)
                                    + SQUARE(p->pos.z + emitter->desc.pos.z - forces[i]->pos.z);

                    if (dist_sq < forces[i]->radius_sq) {
                        float dist = (float)sqrt(dist_sq);
                        float falloff = (1.0f - dist_sq / forces[i]->radius_sq) * dt;
                        float pull = forces[i]->pull * falloff / dist;

                        if (pull != 0.0f) {
                            x += (forces[i]->pos.x - p->pos.x - emitter->desc.pos.x) * pull;
                            y += (forces[i]->pos.y - p->pos.y - emitter->desc.pos.y) * pull;
                            z += (forces[i]->pos.z - p->pos.z - emitter->desc.pos.z) * pull;
                        }
                        x += forces[i]->accel.x * falloff;
                        y += forces[i]->accel.y * falloff;
                        z += forces[i]->accel.z * falloff;
                    }
                }
            }
        }

        p->vel.x += x;
        x = p->vel.x * dt;
        p->vel.y += y;
        y = p->vel.y * dt;
        p->vel.z += z;
        z = p->vel.z * dt;
        if (drag != 0.0f) {
            x -= x * drag;
            y -= y * drag;
            z -= z * drag;
        }
        p->pos.x = x + move->x + p->pos.x;
        p->pos.y = y + move->y + p->pos.y;
        p->pos.z = z + move->z + p->pos.z;

        if (p->flags & PARTICLE_OBJECT) {
            particle_object *object = &p->vars.object;

            if (message_GetWatchedObject(object->watch) != NODE_NIL) {
                particle_msg msg;

                msg.emitter = emitter;
                msg.particle = p;
                msg.dt = dt;
                msg.draw = draw;
                message_Send(object->id, MSG_DRAW, &msg);
            }
        } else {
            ushort old;

            p->sprite.pos[0] = (short)(p->pos.x * 256.0f * 4.0f);
            p->sprite.pos[1] = (short)(p->pos.y * 256.0f * 4.0f);
            p->sprite.pos[2] = (short)(p->pos.z * 256.0f * 4.0f);

            old = p->vars.anim.frame_pos & 0xff00;
            /* the original adds the time's part and drops the fraction in each frame; so for the color */
            p->vars.anim.frame_pos = (ushort)(p->vars.anim.frame_pos + frame_time_Whole(p->vars.anim.frame_rate, dt));
            if ((p->vars.anim.frame_pos & 0xff00) != old) {
                if (p->vars.anim.frame_pos >= p->vars.anim.frame_end) {
                    if (p->flags & PARTICLE_ANIM_ONCE) {
                        p->vars.anim.frame_pos = p->vars.anim.frame_end - (1 << 8);
                        p->vars.anim.frame_rate = 0;
                    } else {
                        p->vars.anim.frame_pos -= p->vars.anim.frame_end;
                    }
                }
                p->sprite.material = p->frames[p->vars.anim.frame_pos >> 8];
            }

            old = p->vars.anim.color_pos & 0xff00;
            p->vars.anim.color_pos = (ushort)(p->vars.anim.color_pos + frame_time_Whole(p->vars.anim.color_rate, dt));
            if ((p->vars.anim.color_pos & 0xff00) != old) {
                p->sprite.rgba = p->colors[p->vars.anim.color_pos >> 8];
            }

            p->sprite.width += (float)p->size_rate / 256.0f * dt;
            if (p->sprite.width < 0.0001f) {
                p->sprite.width = 0.0001f;
            }
            p->sprite.height = p->sprite.width;

            if (draw_list != NULL) {
                p->sprite.next = *draw_list;
                if (p->sprite.next != NULL) {
                    p->sprite.next->prev = &p->sprite;
                }
                p->sprite.prev = NULL;
                *draw_list = &p->sprite;
            }
        }
    }
}

/* Fills an emitter description with defaults, its place and axes from common. With common NULL the
   axes are z and x, and pos is left as it is. handler and frame_rate are never set. The third
   parameter is not read. */
void __cdecl particle_InitDesc(particle_desc *desc, obj_common *common, int unused)
{
    if (common != NULL) {
        desc->pos = common->pos;
        desc->dir = common->dir;
        hal_vec_Cross(&desc->side, &common->dir, &common->down);
    } else {
        desc->dir.x = 0.0f;
        desc->dir.y = 0.0f;
        desc->dir.z = 1.0f;
        desc->side.x = 1.0f;
        desc->side.y = 0.0f;
        desc->side.z = 0.0f;
    }
    desc->velocity.x = desc->velocity.y = desc->velocity.z = 0.0f;
    desc->speed_random = 0.0f;
    desc->radius = 0.0f;
    desc->spread_dir = desc->spread_side = 0;
    desc->rate = 10.0f;
    desc->rate_random = 0.0f;
    desc->rate_decay = 0.0f;
    desc->life = 2.0f;
    desc->life_random = 0.0f;
    desc->drag = 0.0f;
    desc->field_0x58 = 1.0f;
    desc->field_0x5c = 0.7f;
    desc->frames = particle_mats;
    desc->colors = NULL;
    desc->num_frames = 0;
    desc->num_colors = 0;
    desc->start_size = 12;
    desc->end_size = 0;
    desc->count = 0;
    desc->flags = PARTICLE_TRANSPARENT;
    desc->mesh_flags = 0;
    desc->cull_radius = 5.0f;
}

/* Unused. Creates an emitter at the object obj and makes it follow the player's craft. Does
   nothing when obj has no object, or its object no placement. */
void __cdecl particle_CreateFollowEmitter(ushort obj)
{
    obj_common *common = message_GetCommon(obj);

    if (common != NULL) {
        particle_desc desc;
        ushort emitter;

        particle_InitDesc(&desc, common, 0);
        desc.frames = particle_mats;
        desc.num_frames = 6;
        desc.colors = particle_colors;
        desc.num_colors = PARTICLE_RAMP_COLORS;
        desc.start_size = 25;
        desc.end_size = 256;
        desc.field_0x58 = 1.0f;
        desc.flags |= PARTICLE_FOLLOW_DIR;
        desc.velocity.y = -1.0f;
        desc.spread_dir = 360;
        emitter = particle_CreateEmitter(&desc);

        /* note: the force is filled and never added to the emitter */
        particle_follow_attachment.positional = 1;
        particle_follow_attachment.pos.x = 113.0f;
        particle_follow_attachment.pos.y = 0.0f;
        particle_follow_attachment.pos.z = 115.0f;
        particle_follow_attachment.accel.x = 0.0f;
        particle_follow_attachment.accel.y = 0.0f;
        particle_follow_attachment.accel.z = 0.0f;
        particle_follow_attachment.radius_sq = 128.0f;
        particle_follow_attachment.pull = 1.0f;
        particle_FollowObject(emitter, players[0].craft.obj_id, NULL, 0.0f);
    }
}
