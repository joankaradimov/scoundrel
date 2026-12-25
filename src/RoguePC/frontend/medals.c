#include "rs3d_decls.h"

/* medals.c: decides which medal a played level earns. The resource "medal_info" gives for each level and
   medal the most time and the least kills, accuracy, friendlies saved and bonus; a medal is won when all
   five are met, but for the first bonus level, whose count of friendlies saved is the medal itself. The
   tally after a level uses it, for the medal, for the list of what the next one asks for, and for the
   player's rank, which follows from the medals of all levels. */

#ifndef MAX_LEVELS
#define MAX_LEVELS 19
#endif
/* the first of the three bonus levels */
#ifndef LEVEL_BRONZE_BONUS
#define LEVEL_BRONZE_BONUS 16
#endif

#ifndef MEDAL_BRONZE
#define MEDAL_BRONZE 1
#endif
#ifndef MEDAL_GOLD
#define MEDAL_GOLD 3
#endif

/* Loads the table of raw medal requirements, the medal_info resource. */
void __cdecl medals_LoadRequirements(void)
{
    RawRequirements = data_LoadResource("medal_info");
    if (RawRequirements == NULL) {
        _assert("RawRequirements", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\medals.c", 53);
    }
}

/* Unpacks the raw requirements of a level's medal, MEDAL_BRONZE to MEDAL_GOLD, into the static
   Requirements, the time turned from minutes into seconds, and returns it: the next call writes over it. */
medal_requirements * __cdecl medals_GetRequirements(uchar level, uchar medal_type)
{
    medal_raw_requirements *raw;

    if (medal_type < 1 || medal_type > 3) {
        _assert("medal_type >= 1 && medal_type <= 3",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\medals.c", 65);
    }
    if (level >= MAX_LEVELS) {
        _assert("level < MAX_LEVELS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\medals.c", 66);
    }

    raw = &RawRequirements[level * 3 + medal_type - 1];
    Requirements.MaxTime = (int)(raw->MaxTime * 60.0f);
    Requirements.MinKills = raw->MinKills;
    Requirements.MinAccuracy = (byte)raw->MinAccuracy;
    Requirements.MinFriendliesSaved = (byte)raw->MinFriendliesSaved;
    Requirements.MinBonus = (byte)raw->MinBonus;
    return &Requirements;
}

/* Returns the percentage of shots that hit, at most 100, or 0 when no shot was fired. */
byte __cdecl medals_GetAccuracy(level_stats *stats)
{
    byte accuracy;

    if (stats->ShotsFired != 0) {
        /* note: the percentage is cut to a byte before the test against 100 */
        accuracy = (byte)(stats->ShotsHit * 100 / stats->ShotsFired);
        if (accuracy > 100) {
            accuracy = 100;
        }
    }
    else {
        accuracy = 0;
    }
    return accuracy;
}

/* Returns the best medal, MEDAL_GOLD down to MEDAL_BRONZE, whose five requirements the stats all meet,
   or 0; for LEVEL_BRONZE_BONUS the stats' friendlies saved as they are, which the caller takes for the
   medal. */
uchar __cdecl medals_GetMedal(uchar level, level_stats *stats)
{
    int medal;
    medal_requirements *req;
    byte met;

    if (level == LEVEL_BRONZE_BONUS) {
        return stats->FriendliesSaved;
    }
    for (medal = MEDAL_GOLD; medal >= MEDAL_BRONZE; medal--) {
        req = medals_GetRequirements(level, (uchar)medal);
        met = medals_CheckRequirements(req, stats);
        if (met == 0x1f) {
            break;
        }
    }
    return (uchar)medal;
}

/* Returns a mask of the requirements the stats meet: 1 time, 2 kills, 4 accuracy, 8 friendlies
   saved, 0x10 bonus. */
byte __cdecl medals_CheckRequirements(medal_requirements *req, level_stats *stats)
{
    uint accuracy;
    byte met;

    accuracy = medals_GetAccuracy(stats);
    met = 0x1f;
    if (stats->Time > req->MaxTime) {
        met &= 0xfe;
    }
    if (stats->Kills < req->MinKills) {
        met &= 0xfd;
    }
    if (accuracy < req->MinAccuracy) {
        met &= 0xfb;
    }
    if (stats->FriendliesSaved < req->MinFriendliesSaved) {
        met &= 0xf7;
    }
    if (stats->Bonus < req->MinBonus) {
        met &= 0xef;
    }
    return met;
}

/* Returns the player's rank, 0 to 15: a quarter of the points of all levels' medals, which count 1,
   2 and 4. */
uchar __cdecl medals_GetRank(uchar *level_medals)
{
    byte points;
    byte level;

    points = 0;
    for (level = 0; level < MAX_LEVELS; level++) {
        if (level_medals[level] != 0) {
            points += 1 << (level_medals[level] - 1);
        }
    }
    points >>= 2;
    if (points >= 16) {
        points = 15;
    }
    return points;
}
