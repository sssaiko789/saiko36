// configuration
#pragma once

/* ---------------- Tap-hold (home row mods, layer-tap) ---------------- */
#define TAPPING_TERM 200     // ms avant qu'une pression devienne un « hold »
#define TAPPING_TERM_PER_KEY // -> get_tapping_term() dans keymap.c
#define PERMISSIVE_HOLD      // hold si une autre touche est pressée ET relâchée
                             // pendant le hold
#define CHORDAL_HOLD // règle « mains opposées » : évite les mods accidentels en
                     // roulement
#define FLOW_TAP_TERM                                                          \
  150 // pendant une frappe rapide, les home row mods restent des lettres
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY // -> get_hold_on_other_key_press() dans
                                        // keymap.c

/* ---------------- Autres fonctions ---------------- */
#define TAPPING_TOGGLE 2 // TT(layer) : 2 taps = verrouillage du layer

#define ONESHOT_TAP_TOGGLE 3 // 5 taps = verrouillé (comme Caps Lock)
#define ONESHOT_TIMEOUT 2000 // OSM / OSL : délai avant annulation (ms)

#define COMBO_TERM 35 // fenêtre (ms) pour presser les deux touches d'un combo
#define LEADER_TIMEOUT 500    // délai (ms) pour la séquence après Leader
#define LEADER_PER_KEY_TIMING // le délai est relancé à chaque touche de la
                              // séquence

/* ---------------- Split ---------------- */
// Par défaut : le câble USB va TOUJOURS sur la moitié GAUCHE (QMK la considère
// « gauche »). Pour pouvoir brancher l'USB des deux côtés : décommente la ligne
// suivante, puis flashe
//   qmk flash -kb split36 -km reference -bl avrdude-split-left    (moitié
//   gauche) qmk flash -kb split36 -km reference -bl avrdude-split-right (moitié
//   droite)
// #define EE_HANDS
