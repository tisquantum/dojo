/* King of the Hill's changes to the game (port/src/substep.c holds the setting): online.c turns them on for a
 * hill's match, and for watching or replaying one, so that both players and everyone watching run the same game.
 * The king is always player one, the challenger player two.
 *
 *  - The challenger alone chooses the arena.
 *  - A king who has won before fights on as they ended: the same character and weapon, chosen for them on the
 *    select screen, and the same wounds (g_pcHill.kept, a PC_HILL_* word the last match's players reported).
 *  - A player the select screen waits on for PC_HILL_AFK_FIELDS without an answer gives up their place
 *    (PcHillReport's AFK bits; the server takes them off the hill).
 *
 * Off, the console's VS mode exactly. */

#ifndef PC_HILL_H
#define PC_HILL_H

typedef struct PcHill {
    int on;   /* a King of the Hill match */
    int kept; /* the king's fighter as their last match left it (PC_HILL_* fields), or 0: they choose */
} PcHill;

extern PcHill g_pcHill;

#define PC_HILL_AFK_FIELDS (30 * 60) /* thirty seconds waited on */

/* A fighter, packed in a word: what a match reports of each side and the server keeps of the king. */
#define PC_HILL_VALID          0x80000000u
#define PC_HILL_CHAR(w)        ((int)((w) & 7))            /* the select screen's character slot */
#define PC_HILL_WEAPON(w)      ((int)((w) >> 3 & 15))      /* and its weapon slot */
#define PC_HILL_LEFT_ARM_LOST  0x80u
#define PC_HILL_LEGS_LOST      0x100u
#define PC_HILL_TORSO(w)       ((int)((w) >> 9 & 7))       /* wound counts, at most 7 kept */
#define PC_HILL_THIGH(w)       ((int)((w) >> 12 & 7))
#define PC_HILL_RIGHT_ARM(w)   ((int)((w) >> 15 & 7))
#define PC_HILL_REGIONS(w)     ((int)((w) >> 18 & 0x1F))   /* the wounded-texture regions (INJURY_OVERLAY_*) */

/* PcHillReport's first word: the select screen's state. */
#define PC_HILL_AFK(side)      (1u << (side))              /* waited on too long */

/* What the game shows of a hill match, every field (netplay.c records it as it settles): [0] the select
 * screen's PC_HILL_AFK bits, [1] and [2] each side's fighter as a PC_HILL_* word. (select_scene.c) */
void PcHillReport(unsigned int out[3]);

/* The bout begins: the king's kept wounds put back on their fighter. (select_scene.c) */
void PcHillWoundKing(void);

#endif
