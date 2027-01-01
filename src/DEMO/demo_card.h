/**
 * An actor playing card, moved and timed. Written by Claude.
 */
#ifndef DEMO_CARD_H
#define DEMO_CARD_H

/**
 * the king of hearts, an actor, slides over grey: left and right, up and down, then diagonally, a few trips of each
 * each path is run twice: free, as fast as it will go, then synced with the beam
 * afterwards prints the time a frame took on each, and appends the same to CARDTIME.TXT
 * + the paths are those of CGALIB's test_hi_blit_drag, which moves a card without actors: the difference between the
 *   two in the free runs is what the actors cost
 * run from bin/, needs ..\img\CARDPACK.PBM
 * waits for ENTER before changing mode; nothing stops it early, and it takes a minute or two
 */
void demo_card();

#endif
