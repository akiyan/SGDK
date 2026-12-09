/* From SGDK root:
 * cc -std=c99 -Wall -Wextra -Werror -iquote inc -iquote sample/snd/xgm-player/inc \
 *   sample/snd/xgm-player/tests/xgm2_tool_test.c \
 *   sample/snd/xgm-player/src/xgm2_tool.c -o /tmp/xgm2_tool_test && /tmp/xgm2_tool_test
 */
#include <assert.h>
#include <string.h>

#include "xgm2_tool.h"

static void assertEmpty(const XD3* info)
{
    assert(info->trackName && !*info->trackName);
    assert(info->gameName && !*info->gameName);
    assert(info->authorName && !*info->authorName);
    assert(info->date && !*info->date);
    assert(info->conversionAuthor && !*info->conversionAuthor);
    assert(info->notes && !*info->notes);
    assert(info->duration == 0);
    assert(info->loopDuration == 0);
}

int main(void)
{
    // Packed with tags, PAL, and nonzero lengths for all three data blocks.
    static const u8 header[] = { 0x10, 0x0D, 2, 1, 3, 0, 4, 0 };
    static const u8 text[] = "Song\0Game\0Artist\0" "1994\0\0Notes";
    static const u8 times[] = { 0x78, 0x56, 0x34, 0x92, 0x04, 0x03, 0x02, 0x01 };
    // Tagless, multitrack, unpacked, and .xgm file magic respectively.
    static const u8 unsupported[][2] = { { 0x10, 0x09 }, { 0x10, 0x0E }, { 0x10, 0x04 }, { 'X', 'G' } };
    enum { TAG_OFFSET = 0x100 + (0x102 + 3 + 4) * 256 };
    static u8 song[TAG_OFFSET + 4 + sizeof(text) + sizeof(times) + 1];
    u8* tag = song + TAG_OFFSET;
    XD3 info;

    memcpy(song, header, sizeof(header));
    tag[0] = sizeof(text) + sizeof(times) + 1; // includes trailing pad
    memcpy(tag + 4, text, sizeof(text));
    memcpy(tag + 4 + sizeof(text), times, sizeof(times));

    XGM2_getXD3(song, &info);
    assert(info.trackName == (const char*) tag + 4); // no copy
    assert(strcmp(info.trackName, "Song") == 0);
    assert(strcmp(info.gameName, "Game") == 0);
    assert(strcmp(info.authorName, "Artist") == 0);
    assert(strcmp(info.date, "1994") == 0);
    assert(strcmp(info.conversionAuthor, "") == 0);
    assert(strcmp(info.notes, "Notes") == 0);
    // Timings follow 29 string bytes, so the 32-bit fields are unaligned.
    assert(info.duration == 0x92345678UL);
    assert(info.loopDuration == 0x01020304UL);

    for (u16 i = 0; i < sizeof(unsupported) / sizeof(*unsupported); i++)
    {
        XGM2_getXD3(unsupported[i], &info);
        assertEmpty(&info);
    }

    // No NUL in the declared string area means no partially parsed output.
    memset(tag + 4, 1, sizeof(text) + 1);
    XGM2_getXD3(song, &info);
    assertEmpty(&info);

    return 0;
}
