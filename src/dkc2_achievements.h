/* Recomp Achievements (RecompLauncher). See dkc2_achievements.c. */
#ifndef DKC2_ACHIEVEMENTS_H
#define DKC2_ACHIEVEMENTS_H
void Dkc2AchStart(void);        /* the game itself starts (not the menu, not the setup) */
void Dkc2AchFrame(void);        /* after every game frame */
void Dkc2AchStateLoaded(void);  /* a save state or rewind changed the game's memory */
void Dkc2AchStop(void);
#endif
