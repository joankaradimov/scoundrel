#include "rs3d_decls.h"

/* hal_anim: the HAL's keyframe animation of a model's nodes, with which the walkers (AT-AT, AT-PT, AT-ST)
   and the objects of the cut scenes move. An animation set, a file animsystem.c or cutscene.c loads, has a
   track of keys for each node: pivot, scale, rotation and position. A slot of hal_anim_slots, named by a
   number from 1, ties such a set to the node matrices of one model and keeps each animation's duration,
   running flag and current keys. Its user sets the time, which only looks the keys up, and then has the
   matrices written. */

/* hal_anim_track.channels: which parts of a track have a value per key, not one for all keys */
#define PIVOT_KEYS 0x1
#define SCALE_KEYS 0x2
#define ROT_KEYS 0x4
#define POS_KEYS 0x8

/* hal_anim_state.flags */
#define ANIM_RUNNING 0x1

#define KEY_TIME_ONE 4096.0f            /* the key time of phase 1 */
#define FIXED_8_SCALE 0.00390625f       /* 1 / 256 */
#define FIXED_12_SCALE 0.000244140625f  /* 1 / 4096 */

/* A file offset kept in a pointer member, made the pointer: the set's own address is added. */
#define RELOCATE(type, set, offset) ((type)((int)(set) + (int)(offset)))

/* Clears the animation slot table. */
bool __cdecl hal_anim_Init(void)
{
    uint max_slots;
    ushort slot;

    max_slots = hal_anim_max_slots;
    for (slot = 0; slot < max_slots; slot++) {
        hal_anim_slots[slot].nodes = NULL;
        hal_anim_slots[slot].num_nodes = 0;
        hal_anim_slots[slot].animset = NULL;
        hal_anim_slots[slot].used = 0;
    }
    return true;
}

/* Takes a free animation slot for a node-matrix array and an animation set, allocating one state
   (with a key per node) per animation; returns the 1-based slot id or 0. */
int __fastcall hal_anim_NewSlot(hal_matrix **nodes, hal_animset *animset, uint num_nodes)
{
    uint index;
    uint anim;
    int slot;

    slot = 0;
    for (index = 0; index < hal_anim_max_slots; index++) {
        if (hal_anim_slots[index].used == 0) {
            slot = index + 1;
            break;
        }
    }
    if (slot != 0) {
        hal_anim_slots[slot - 1].nodes = nodes;
        hal_anim_slots[slot - 1].num_nodes = num_nodes;
        hal_anim_slots[slot - 1].animset = animset;
        hal_anim_slots[slot - 1].states = gsys_malloc(animset->num_anims * sizeof(hal_anim_state), 0);
        hal_anim_slots[slot - 1].used = 1;
        hal_anim_slots[slot - 1].owns_nodes = 0;
        for (anim = 0; anim < hal_anim_slots[slot - 1].animset->num_anims; anim++) {
            hal_anim_slots[slot - 1].states[anim].time = 0.0f;
            hal_anim_slots[slot - 1].states[anim].duration = 1.0f;
            hal_anim_slots[slot - 1].states[anim].flags = 0;
            hal_anim_slots[slot - 1].states[anim].keys = gsys_malloc(num_nodes * sizeof(hal_anim_key), 0);
            hal_anim_slots[slot - 1].states[anim].keys[0].key = 0;
            hal_anim_slots[slot - 1].states[anim].keys[0].frac = 0.0f;
        }
    }
    return slot;
}

/* Collects the matrices of a node hierarchy into a new array and takes an animation slot for it and
   the animation set; the slot owns the array. The array has an entry for each track of the set's
   first animation, so the hierarchy, root's siblings included, may have no more nodes. Returns the
   slot id, or 0 when no slot is free; the array then stays allocated. */
int __fastcall hal_anim_Attach(hal_node *root, hal_animset *animset)
{
    uint num_nodes;
    hal_matrix **nodes;
    int slot;

    num_nodes = animset->anims[0].num_tracks;
    nodes = gsys_malloc(num_nodes * sizeof(hal_matrix *), 0);
    hal_anim_node_cursor = nodes;
    hal_anim_CollectNodes(root);
    slot = hal_anim_NewSlot(nodes, animset, num_nodes);
    if (slot != 0) {
        hal_anim_slots[slot - 1].owns_nodes = 1;
    }
    return slot;
}

/* Appends the matrix of a node, its children and its siblings to hal_anim_node_cursor, depth first. */
void __fastcall hal_anim_CollectNodes(hal_node *node)
{
    do {
        *hal_anim_node_cursor = &node->matrix;
        hal_anim_node_cursor++;
        if (node->child != NULL) {
            hal_anim_CollectNodes(node->child);
        }
        node = node->next;
    } while (node != NULL);
}

/* Turns the file offsets inside a freshly loaded animation set into pointers, skipping the ones that
   are zero. */
void __fastcall hal_anim_RelocateSet(hal_animset *set)
{
    uint anim;
    uint track;

    if (set->anims != NULL) {
        set->anims = RELOCATE(hal_anim_desc *, set, set->anims);
        for (anim = 0; anim < set->num_anims; anim++) {
            if (set->anims[anim].tracks == NULL) {
                continue;
            }
            set->anims[anim].tracks = RELOCATE(hal_anim_track *, set, set->anims[anim].tracks);
            for (track = 0; track < set->anims[anim].num_tracks; track++) {
                if (set->anims[anim].tracks[track].key_times != NULL) {
                    set->anims[anim].tracks[track].key_times = RELOCATE(short *, set, set->anims[anim].tracks[track].key_times);
                }
                if (set->anims[anim].tracks[track].pivot != NULL) {
                    set->anims[anim].tracks[track].pivot = RELOCATE(short *, set, set->anims[anim].tracks[track].pivot);
                }
                if (set->anims[anim].tracks[track].scale != NULL) {
                    set->anims[anim].tracks[track].scale = RELOCATE(short *, set, set->anims[anim].tracks[track].scale);
                }
                if (set->anims[anim].tracks[track].rot != NULL) {
                    set->anims[anim].tracks[track].rot = RELOCATE(short *, set, set->anims[anim].tracks[track].rot);
                }
                if (set->anims[anim].tracks[track].pos != NULL) {
                    set->anims[anim].tracks[track].pos = RELOCATE(short *, set, set->anims[anim].tracks[track].pos);
                }
            }
        }
    }
}

/* Frees an animation slot: each state's keys, the states, and the node array when the slot owns it. */
void __fastcall hal_anim_Free(int slot)
{
    uint anim;

    for (anim = 0; anim < hal_anim_slots[slot - 1].animset->num_anims; anim++) {
        gsys_free(hal_anim_slots[slot - 1].states[anim].keys);
    }
    gsys_free(hal_anim_slots[slot - 1].states);
    if (hal_anim_slots[slot - 1].owns_nodes) {
        gsys_free(hal_anim_slots[slot - 1].nodes);
    }
    hal_anim_slots[slot - 1].nodes = NULL;
    hal_anim_slots[slot - 1].num_nodes = 0;
    hal_anim_slots[slot - 1].animset = NULL;
    hal_anim_slots[slot - 1].used = 0;
}

/* Marks one animation of a slot as running and returns the handle that names it, the slot in the
   high half and the animation in the low one, or 0 when the slot is not in use. */
uint __fastcall hal_anim_Start(uint slot, uint anim)
{
    if (!hal_anim_IsValidSlot(slot)) {
        return 0;
    }
    hal_anim_slots[slot - 1].states[anim].flags |= ANIM_RUNNING;
    return (slot << 16) + anim;
}

/* True when a 1-based animation slot id is within range and its slot is in use. */
bool __fastcall hal_anim_IsValidSlot(uint slot)
{
    return slot != 0 && slot <= hal_anim_max_slots && hal_anim_slots[slot - 1].used == 1;
}

/* Clears the running flag of the animation a handle of hal_anim_Start names. */
void __fastcall hal_anim_Stop(uint handle)
{
    uint slot;
    uint anim;

    slot = handle >> 16;
    anim = handle & 0xffff;
    if (hal_anim_IsValidSlot(slot)) {
        hal_anim_slots[slot - 1].states[anim].flags = 0;
    }
}

/* Resolves one animation of a slot to its current keys: turns the phase (0 to 1) into a key time and,
   for each node track, searches the track's key times for the pair it falls between; the first key's
   index and the fraction of the way to the next one go to the animation's state, and the phase. */
void __fastcall hal_anim_UpdateKeys(uint slot, uint anim, float phase)
{
    short time;
    hal_anim_desc *desc;
    hal_anim_track *track;
    uint node;
    short *key_times;
    int lo;
    int hi;
    int mid;
    int key;

    time = (short)(int)(phase * KEY_TIME_ONE);
    desc = &hal_anim_slots[slot - 1].animset->anims[anim];
    for (node = 0; node < desc->num_tracks; node++) {
        track = &desc->tracks[node];
        if (track->num_keys == 0) {
            hal_anim_slots[slot - 1].states[anim].keys[node].key = 0;
            hal_anim_slots[slot - 1].states[anim].keys[node].frac = 0.0f;
            continue;
        }

        /* a binary search; lo, hi and mid count the keys from 1 */
        /* note: a time before the first key gives the key -1, and in a track of one key a time after it
           has the search read key_times[1], behind the last key, and take key 1 where that is no later */
        key_times = track->key_times;
        lo = 1;
        hi = track->num_keys;
        mid = (hi + 1) >> 1;
        while (time != key_times[mid - 1]) {
            if (time < key_times[mid - 1]) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
            if (lo >= hi) {
                mid = lo;
                if (key_times[lo - 1] > time) {
                    mid = lo - 1;
                }
                break;
            }
            mid = (hi + lo) >> 1;
        }

        key = mid - 1;
        hal_anim_slots[slot - 1].states[anim].keys[node].key = key;
        if (key == track->num_keys - 1) {
            hal_anim_slots[slot - 1].states[anim].keys[node].frac = 0.0f;
        } else {
            hal_anim_slots[slot - 1].states[anim].keys[node].frac =
                (float)(time - track->key_times[key]) / (float)(track->key_times[key + 1] - track->key_times[key]);
        }
    }
    hal_anim_slots[slot - 1].states[anim].time = phase;
}

/* Resolves every animation of a slot to the given time, clamped to zero and to the animation's own
   duration. */
void __fastcall hal_anim_SetTime(uint slot, float time)
{
    uint anim;
    float clamped;

    if (hal_anim_IsValidSlot(slot)) {
        for (anim = 0; anim < hal_anim_slots[slot - 1].animset->num_anims; anim++) {
            clamped = time < 0.0f ? 0.0f
                      : time > hal_anim_slots[slot - 1].states[anim].duration
                          ? hal_anim_slots[slot - 1].states[anim].duration
                          : time;
            hal_anim_UpdateKeys(slot, anim, clamped / hal_anim_slots[slot - 1].states[anim].duration);
        }
    }
}

/* Sets the duration of every animation of a slot. */
void __fastcall hal_anim_SetDuration(uint slot, float duration)
{
    uint anim;

    if (hal_anim_IsValidSlot(slot)) {
        for (anim = 0; anim < hal_anim_slots[slot - 1].animset->num_anims; anim++) {
            hal_anim_slots[slot - 1].states[anim].duration = duration;
        }
    }
}

/* Writes each animated node's matrix from the keys hal_anim_UpdateKeys resolved: for every running
   animation of the slot and every node track of it, interpolates the pivot, scale, rotation and
   position between the current key and the next (one without a value per key is taken as it is),
   scales the rotation's columns, and sets the matrix's position so that the node is scaled and
   rotated about the pivot and then moved by the track's position. */
void __fastcall hal_anim_UpdateMatrices(uint slot)
{
    uint anim;
    uint track_index;
    hal_anim_track *track;
    hal_anim_key *cur;
    hal_matrix *node;
    int key;
    int next_key;
    float t;
    float inv_t;
    short *from;
    short *to;
    hal_vec3 pivot;
    hal_vec3 scale;
    hal_vec3 pos;
    hal_quat from_rot;
    hal_quat to_rot;
    hal_quat lerped_rot;
    hal_matrix rotation;

    if (!hal_anim_IsValidSlot(slot)) {
        return;
    }
    for (anim = 0; anim < hal_anim_slots[slot - 1].animset->num_anims; anim++) {
        if (hal_anim_slots[slot - 1].states[anim].flags != ANIM_RUNNING) {
            continue;
        }
        for (track_index = 0; track_index < hal_anim_slots[slot - 1].animset->anims[anim].num_tracks; track_index++) {
            track = &hal_anim_slots[slot - 1].animset->anims[anim].tracks[track_index];
            cur = &hal_anim_slots[slot - 1].states[anim].keys[track_index];
            node = hal_anim_slots[slot - 1].nodes[track_index];
            key = cur->key;
            next_key = key;
            if (key != track->num_keys - 1) {
                next_key = key + 1;
            }
            t = cur->frac;
            inv_t = 1.0f - t;

            if (track->channels & PIVOT_KEYS) {
                from = track->pivot + key * 3;
                to = track->pivot + next_key * 3;
                pivot.x = ((float)from[0] * inv_t + (float)to[0] * t) * FIXED_8_SCALE;
                pivot.y = ((float)from[1] * inv_t + (float)to[1] * t) * FIXED_8_SCALE;
                pivot.z = ((float)from[2] * inv_t + (float)to[2] * t) * FIXED_8_SCALE;
            } else {
                pivot.x = (float)track->pivot[0] * FIXED_8_SCALE;
                pivot.y = (float)track->pivot[1] * FIXED_8_SCALE;
                pivot.z = (float)track->pivot[2] * FIXED_8_SCALE;
            }

            if (track->channels & SCALE_KEYS) {
                from = track->scale + key * 3;
                to = track->scale + next_key * 3;
                scale.x = ((float)from[0] * inv_t + (float)to[0] * t) * FIXED_12_SCALE;
                scale.y = ((float)from[1] * inv_t + (float)to[1] * t) * FIXED_12_SCALE;
                scale.z = ((float)from[2] * inv_t + (float)to[2] * t) * FIXED_12_SCALE;
            } else {
                scale.x = (float)track->scale[0] * FIXED_12_SCALE;
                scale.y = (float)track->scale[1] * FIXED_12_SCALE;
                scale.z = (float)track->scale[2] * FIXED_12_SCALE;
            }

            if (track->channels & ROT_KEYS) {
                from_rot.x = (float)track->rot[key * 4] * FIXED_12_SCALE;
                from_rot.y = (float)track->rot[key * 4 + 1] * FIXED_12_SCALE;
                from_rot.z = (float)track->rot[key * 4 + 2] * FIXED_12_SCALE;
                from_rot.w = (float)track->rot[key * 4 + 3] * FIXED_12_SCALE;
                to_rot.x = (float)track->rot[next_key * 4] * FIXED_12_SCALE;
                to_rot.y = (float)track->rot[next_key * 4 + 1] * FIXED_12_SCALE;
                to_rot.z = (float)track->rot[next_key * 4 + 2] * FIXED_12_SCALE;
                to_rot.w = (float)track->rot[next_key * 4 + 3] * FIXED_12_SCALE;
                hal_quat_Slerp(&from_rot, &to_rot, t, &lerped_rot);
                hal_mtx_SetRotateQuat(&lerped_rot, &rotation);
            } else {
                from_rot.x = (float)track->rot[0] * FIXED_12_SCALE;
                from_rot.y = (float)track->rot[1] * FIXED_12_SCALE;
                from_rot.z = (float)track->rot[2] * FIXED_12_SCALE;
                from_rot.w = (float)track->rot[3] * FIXED_12_SCALE;
                hal_mtx_SetRotateQuat(&from_rot, &rotation);
            }

            if (track->channels & POS_KEYS) {
                from = track->pos + key * 3;
                to = track->pos + next_key * 3;
                pos.x = ((float)from[0] * inv_t + (float)to[0] * t) * FIXED_8_SCALE;
                pos.y = ((float)from[1] * inv_t + (float)to[1] * t) * FIXED_8_SCALE;
                pos.z = ((float)from[2] * inv_t + (float)to[2] * t) * FIXED_8_SCALE;
            } else {
                pos.x = (float)track->pos[0] * FIXED_8_SCALE;
                pos.y = (float)track->pos[1] * FIXED_8_SCALE;
                pos.z = (float)track->pos[2] * FIXED_8_SCALE;
            }

            node->rot[0] = rotation.rot[0] * scale.x;
            node->rot[1] = rotation.rot[1] * scale.y;
            node->rot[2] = rotation.rot[2] * scale.z;
            node->pos[0] = pos.x + pivot.x - node->rot[0] * pivot.x - node->rot[1] * pivot.y -
                           node->rot[2] * pivot.z;
            node->rot[3] = rotation.rot[3] * scale.x;
            node->rot[4] = rotation.rot[4] * scale.y;
            node->rot[5] = rotation.rot[5] * scale.z;
            node->pos[1] = pos.y + pivot.y - node->rot[3] * pivot.x - node->rot[4] * pivot.y -
                           node->rot[5] * pivot.z;
            node->rot[6] = rotation.rot[6] * scale.x;
            node->rot[7] = rotation.rot[7] * scale.y;
            node->rot[8] = rotation.rot[8] * scale.z;
            node->pos[2] = pos.z + pivot.z - node->rot[6] * pivot.x - node->rot[7] * pivot.y -
                           node->rot[8] * pivot.z;
        }
    }
}
