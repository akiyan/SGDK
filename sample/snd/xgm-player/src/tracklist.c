#include "genesis.h"

#include "tracklist.h"
#include "music.h"


const MusicTrack musicTracks[] =
{
    { xgm2_1,   "The Drum Run Rave",          Z80_DRIVER_XGM2 },
    { xgm_2,    "Singularity",                Z80_DRIVER_XGM },
    { xgm_3,    "Pump It",                    Z80_DRIVER_XGM },
    { xgm_4,    "City Lights (Act 2)",        Z80_DRIVER_XGM },
    { xgm_5,    "Casino Funk Zone",           Z80_DRIVER_XGM },
    { xgm_6,    "Actraiser - Fillmore",       Z80_DRIVER_XGM },
    { xgm_7,    "SMetroid Title",             Z80_DRIVER_XGM },
    { xgm_8,    "SMetroid Red Soil",          Z80_DRIVER_XGM },
    { xgm_9,    "SMetroid Intro",             Z80_DRIVER_XGM },
    { xgm_10,   "SMetroid Crateria Surface",  Z80_DRIVER_XGM },
    { xgm_11,   "Bonus",                      Z80_DRIVER_XGM },
    { xgm_12,   "Icecap",                     Z80_DRIVER_XGM },
    { xgm_13,   "Shinobi",                    Z80_DRIVER_XGM },
    { xgm_test, "Pantry",                     Z80_DRIVER_XGM }
};

#define TRACK_COUNT (sizeof(musicTracks) / sizeof(musicTracks[0]))
_Static_assert(TRACK_COUNT > 0 && TRACK_COUNT <= MAX_MUSIC, "Invalid playlist size");
const u16 numMusic = TRACK_COUNT;
