#ifndef _UOSNES_AVCODEC_H
#define _UOSNES_AVCODEC_H

#define AVCENC_SUCCESS     1
#define AVCENC_FAILED      2
#define AVCENC_FMT_CHANGED 3

bool8 movie_open (const char *filename);
int movie_encode (uint8 *p, int width, int height, int pitch);
void movie_close ();

#endif /* _UOSNES_AVCODEC_H */
