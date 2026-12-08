// Prérequis côté PC : disposition clavier US (QWERTY). Le Colemak est fait par
// le firmware.
#include QMK_KEYBOARD_H

enum layers {
	_BASE,
	_HMOD,
	// _LYR,
	_NAV,
	_NUM,
	_FNC
	};


#define NUM_ESC LT(_NUM, KC_SPC)
#define NUM_BSPC  LT(_EX, KC_BSPC)
#define NAV_L LT(_NAV, QK_LEAD)
#define HMOD_R LT(_HMOD, KC_TAB)

// Home row mods (Mod-Tap) : tap = lettre, hold = modificateur
#define HM_A LGUI_T(KC_A)
#define HM_R LALT_T(KC_R)
#define HM_S LCTL_T(KC_S)
#define HM_T LSFT_T(KC_T)
#define HM_N RSFT_T(KC_N)
#define HM_E RCTL_T(KC_E)
#define HM_I LALT_T(KC_I)
#define HM_O RGUI_T(KC_O)

/* ------------------------------------------------------------------ */
/* Keymap                                                              */
/* ------------------------------------------------------------------ */
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_BASE] = LAYOUT_split_3x5_3(
        KC_Q, KC_W, KC_F, KC_P,			KC_G,												KC_J,		KC_L, KC_U, KC_Y, KC_QUOT,
				KC_A, KC_R, KC_S, KC_T,			KC_D,												KC_H,		KC_N, KC_E, KC_I, KC_O,
				KC_Z, KC_X, KC_C, KC_V,			KC_B,												KC_K,		KC_M, KC_COMM, KC_DOT, KC_SLSH,
													NUM_ESC,  KC_SPC, NAV_L,			HMOD_R, KC_ENT, NUM_BSPC),

    [_HMOD] = LAYOUT_split_3x5_3(
        KC_Q, KC_W, KC_F, KC_P,			KC_G,												KC_J,		KC_L, KC_U, KC_Y, KC_QUOT,
				HM_A, HM_R, HM_S, HM_T,			KC_D,												KC_H,		HM_N, HM_E, HM_I, HM_O,
				KC_Z, KC_X, KC_C, KC_V,			KC_B,												KC_K,		KC_M, KC_COMM, KC_DOT, KC_SLSH,
													NUM_ESC,  KC_SPC, NAV_L,			HMOD_R, KC_ENT, NUM_BSPC),

    // [_LYR] = LAYOUT_split_3x5_3(
    //     KC_Q, KC_W, TG(_FNC), KC_P,		KC_G,																						KC_J,		KC_L, KC_U, KC_Y, KC_QUOT,
    //
    // OSM(MOD_LGUI), OSM(MOD_LALT), OSM(MOD_LCTL), OSM(MOD_LSFT),		KC_D,				TG(_HMOD),		OSM(MOD_LSFT), OSM(MOD_LCTL), OSM(MOD_LALT), OSM(MOD_LGUI),
    //
    // KC_Z, KC_X, KC_C, KC_V,		KC_B,																						KC_K,		KC_M, KC_COMM, KC_DOT, KC_SLSH,
    // 									NUM_ESC,  KC_SPC, NAV_L,													KC_TRNS, KC_ENT, NUM_BSPC),

    [_NAV] = LAYOUT_split_3x5_3(
        KC_1, KC_2, KC_3, KC_4, KC_5,													KC_6, KC_7, KC_8, KC_9, KC_0,
				HM_A, HM_R, HM_S, HM_T, KC_D,													KC_H, KC_LEFT, KC_UP, KC_DOWN, KC_RIGHT,
				KC_Z, KC_X, KC_C, KC_V, KC_B,													KC_K, KC_M, KC_COMM, KC_DOT, KC_SLSH,
													NUM_ESC, KC_SPC, KC_TRNS,		HMOD_R, KC_ENT, NUM_BSPC),

    [_NUM] = LAYOUT_split_3x5_3(
        KC_1, KC_2, KC_3, KC_4, KC_5,												KC_6, KC_7, KC_8, KC_9, KC_0,
				HM_A, HM_R, HM_S, HM_T, KC_D,												KC_H, HM_N, HM_E, HM_I, HM_O,
				KC_Z, KC_X, KC_C, KC_V, KC_B,												KC_K, KC_M, KC_COMM, KC_DOT, KC_BSLS,
													KC_ESC, KC_SPC, NAV_L,		HMOD_R, KC_ENT, KC_DEL),


/* ------------------------------------------------------------------ */
/* Combos                                                              */
/* ------------------------------------------------------------------ */
enum combos {
  C_PAREN, // , + .      -> "()" puis curseur entre les parenthèses
           // (COMBO_ACTION)
};

const uint16_t PROGMEM combo_paren[] = {KC_COMM, KC_DOT, COMBO_END};

combo_t key_combos[] = {
    [C_PAREN] = COMBO_ACTION(combo_paren),
};

void process_combo_event(uint16_t combo_index, bool pressed) {
  switch (combo_index) {
  case C_PAREN:
    if (pressed) {
      SEND_STRING("()" SS_TAP(X_LEFT));
    }
    break;
  }
}

/* ------------------------------------------------------------------ */
/* Key overrides                                                       */
/* ------------------------------------------------------------------ */
const key_override_t shift_bspc_del =
    ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL); // Shift+Bksp = Suppr

const key_override_t *key_overrides[] = {
    &shift_bspc_del,
    NULL, // terminateur obligatoire
};
