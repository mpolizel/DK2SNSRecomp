/* Recomp Achievements: lets RecompLauncher see the console's memory, so the rules of the
 * achievement list it keeps for this game can be checked every frame. The list lives on
 * recomplauncher.com: a new or corrected achievement needs no release of the game.
 * Started any other way than from RecompLauncher (no RL_SESSION), all of this does nothing.
 *
 * Addresses in the list are offsets in the 128 KB of work RAM (0x0059F2 = $7E:59F2).
 * Events: "game_started", once the game runs. */
#include "dkc2_achievements.h"
#include "common_rtl.h"
#include "rl_achievements.h"

#include <stdio.h>
#include <string.h>

#ifndef SNES_GAME_VERSION
#define SNES_GAME_VERSION "dev"
#endif

enum { STARTED_AFTER = 60 };   /* frames */
static int s_frames;

static uint32_t ReadRam(uint32_t address, uint8_t *buffer, uint32_t n, void *ud)
{
    (void)ud;
    if (address >= sizeof g_ram || n > sizeof g_ram - address) return 0;
    memcpy(buffer, g_ram + address, n);
    return n;
}

void Dkc2AchStart(void)
{
    s_frames = 0;
    rl_ach_set_info("dk2snsrecomp", SNES_GAME_VERSION);
    if (rl_ach_init("snes", ReadRam, NULL)) fprintf(stderr, "[achievements] connected to RecompLauncher\n");
}

void Dkc2AchFrame(void)
{
    if (++s_frames == STARTED_AFTER) rl_ach_event("game_started");
    rl_ach_frame();
}

void Dkc2AchStateLoaded(void)
{
    rl_ach_save_loaded();
    rl_ach_casual("save_state");
}

void Dkc2AchStop(void) { rl_ach_shutdown(); }
