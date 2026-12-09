#ifndef XGM2_TOOL_H
#define XGM2_TOOL_H

#include "types.h"
#include "xd3.h"

/**
 * Read metadata from a valid, directly accessible single-song XGM2 resource
 * compiled by rescomp (packed, without the .xgm file signature).
 *
 * Text points into the resource and must not be modified. If XD3 is absent
 * or unsupported, all text fields are empty strings and durations are zero;
 * the music streams are not scanned for timing.
 *
 * Duration is the first pass through the FM stream; loopDuration is the
 * length of one additional repeat (zero if none). Both are in native music
 * frames: 50/s for PAL or 60/s for NTSC, as indicated by XGM2_isPAL().
 * They do not account for playback tempo, pauses, or driver boundary ticks.
 */
void XGM2_getXD3(const u8* xgm2, XD3* xd3);

#endif // XGM2_TOOL_H
