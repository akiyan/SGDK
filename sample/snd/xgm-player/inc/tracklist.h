#ifndef TRACKLIST_H
#define TRACKLIST_H


#define MAX_MUSIC           100

typedef struct
{
    const u8* data;
    const char* fallbackTitle;
    u16 driver;
} MusicTrack;

extern const MusicTrack musicTracks[];
extern const u16 numMusic;


#endif // TRACKLIST_H
