#ifndef TRACK_H
#define TRACK_H

#include "globals.h"

inline void loadTrack()
{
    trackSize = track1Size;
    track = new Pick[trackSize];
    for (int i = 0; i < trackSize; i++) {
        track[i] = track1[i];
    }
}

inline void unloadTrack()
{
    delete[] track;
}

inline bool isValidStroke(unsigned int key, long long ms)
{
    for (int i = 0; i < trackSize; i++) {
        if (track[i].type == key) {
            if (abs(ms - track[i].timestamp) < reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                return true;
            }
        }
    }
    return false;
}

inline void missKey(){
     stop(key1Sound);
     stop(key2Sound);
     stop(key3Sound);
     stop(key4Sound);
     play(keyMissSound);
     combo = 0;
     misses++;
}

inline void registerKeyPress(unsigned int key)
{
    if (isValidStroke(key, dtmsSince(startTime))) {
        switch (key) {
        case KEY_ONE:
            play(key1Sound);
            break;
            case KEY_TWO:
            play(key2Sound);
            break; 
            case KEY_THREE:
            play(key3Sound);
            break;
            case KEY_FOUR:
            play(key4Sound);
            break;
        }
        score = 0, combo = 0, maxCombo = 0, misses = 0;
        score++;
        combo++;
        maxCombo = std::max(maxCombo, combo );
    } else {
        missKey();
    }
}

inline void checkForLateKeys()
{
    const long long ms = dtmsSince(startTime);
    for (int i = 0; i < trackSize; i++) {
        if (track[i].type != KEY_NULL && ms > track[i].timestamp) {
            if (ms - track[i].timestamp > reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                missKey();
            }
        }
    }
}

#endif // TRACK_H
