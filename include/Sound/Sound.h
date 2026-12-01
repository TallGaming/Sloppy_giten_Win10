#ifndef GITEN_SOUND_SOUND_H
#define GITEN_SOUND_SOUND_H

#include <rva.h>

#include <Ints.h>

i16 MapEffectSoundId(i16 id);

void PlaySoundEffect(i16 sound);

i16 MapSoundEffectId(i16 id);

i16 PlayMusic(i16 track, i16 loop);

i16 CurrentMusicTrack(void);

#endif
