#ifndef XD3_H
#define XD3_H

typedef struct
{
    const char *trackName;
    const char *gameName;
    const char *authorName;
    const char *date;
    const char *conversionAuthor;
    const char *notes;
    u32 duration;
    u32 loopDuration;
} XD3;


s32 XD3_getDuration(const XD3* xd3, s16 loopCnt);


#endif // XD3_H
