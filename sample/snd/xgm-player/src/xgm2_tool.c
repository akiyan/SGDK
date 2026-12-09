#include "xgm2_tool.h"

#define XGM2_VERSION            0x10
#define XGM2_SINGLE_HEADER_SIZE 0x100
#define XGM2_MULTI_TRACK_FLAG   0x02
#define XGM2_TAGS_FLAG          0x04
#define XGM2_PACKED_FLAG        0x08

#define XD3_TEXT_FIELDS         6
#define XD3_TIMING_BYTES        8

static u32 readLE16(const u8* src)
{
    return (u32) src[0] | ((u32) src[1] << 8);
}

static u32 readLE32(const u8* src)
{
    return (u32) src[0] | ((u32) src[1] << 8) |
           ((u32) src[2] << 16) | ((u32) src[3] << 24);
}

void XGM2_getXD3(const u8* xgm2, XD3* xd3)
{
    xd3->trackName = xd3->gameName = xd3->authorName = "";
    xd3->date = xd3->conversionAuthor = xd3->notes = "";
    xd3->duration = xd3->loopDuration = 0;

    if (!xgm2 || (xgm2[0] != XGM2_VERSION)) return;

    const u8 flags = xgm2[1];
    const u8 xd3Flags = XGM2_TAGS_FLAG | XGM2_PACKED_FLAG;
    if ((flags & (XGM2_MULTI_TRACK_FLAG | xd3Flags)) != xd3Flags) return;

    // Three little-endian lengths in 256-byte pages: PCM, FM, then PSG.
    const u32 pages = readLE16(xgm2 + 2) + readLE16(xgm2 + 4) + readLE16(xgm2 + 6);
    const u8* src = xgm2 + XGM2_SINGLE_HEADER_SIZE + (pages << 8);

    // The XD3 length word excludes itself and includes any trailing pad byte.
    // Use it to bound the string scans, reserving space for the two times.
    u32 remaining = readLE32(src);
    if (remaining < XD3_TEXT_FIELDS + XD3_TIMING_BYTES) return;
    remaining -= XD3_TIMING_BYTES;
    src += 4;

    const char* text[XD3_TEXT_FIELDS];
    for (u16 i = 0; i < XD3_TEXT_FIELDS; i++)
    {
        text[i] = (const char*) src;
        while (remaining && *src)
        {
            src++;
            remaining--;
        }
        if (!remaining) return;
        src++;
        remaining--;
    }

    xd3->trackName = text[0];
    xd3->gameName = text[1];
    xd3->authorName = text[2];
    xd3->date = text[3];
    xd3->conversionAuthor = text[4];
    xd3->notes = text[5];

    // The strings may leave the timings at an odd address on the 68000.
    xd3->duration = readLE32(src);
    xd3->loopDuration = readLE32(src + 4);
}
