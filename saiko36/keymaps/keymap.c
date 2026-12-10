// Prérequis côté PC : disposition clavier US (QWERTY). Le Colemak est fait par
// le firmware.
#include QMK_KEYBOARD_H

enum layers {
	_BASE,
	_HMOD,
	_NAV,
	_NUM,
	_FNC
	};


#define NUM_ESC LT(_NUM, KC_SPC)
#define NUM_BSPC  LT(_NUM, KC_BSPC)
#define NAV_L LT(_NAV, QK_LEAD)
#define HML_TAB LT(_HMOD, KC_TAB)

// Home row mods (Mod-Tap) : tap = lettre, hold = modificateur
#define HM_A LGUI_T(KC_A)
#define HM_R LALT_T(KC_R)
#define HM_S LCTL_T(KC_S)
#define HM_T LSFT_T(KC_T)
#define HM_N RSFT_T(KC_N)
#define HM_E RCTL_T(KC_E)
#define HM_I LALT_T(KC_I)
#define HM_O RGUI_T(KC_O)

// layer num
#define HM_PLS LSFT_T(S(KC_EQL))
#define HM_LPA LCTL_T(KC_LPRN)
#define HM_LBR LALT_T(KC_LBRC)
#define HM_LCB LGUI_T(KC_LCBR)

#define HM_MNS RSFT_T(KC_MINS)
#define HM_RPA RCTL_T(KC_RPRN)
#define HM_RBR RALT_T(KC_RBRC)
#define HM_RCB RGUI_T(KC_RCBR)


// doble tap (tap dance)
enum {
    TD_BSLS,
};

tap_dance_action_t tap_dance_actions[] = {
    [TD_BSLS] = ACTION_TAP_DANCE_DOUBLE(KC_BSLS, S(KC_BSLS)),
};


/* ------------------------------------------------------------------ */
/* Keymap                                                              */
/* ------------------------------------------------------------------ */
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_BASE] = LAYOUT_split_3x5_3(
        KC_Q, KC_W, KC_F, KC_P,			KC_G,												 KC_J,		KC_L, KC_U, KC_Y, KC_QUOT,
				KC_A, KC_R, KC_S, KC_T,			KC_D,												 KC_H,		KC_N, KC_E, KC_I, KC_O,
				KC_Z, KC_X, KC_C, KC_V,			KC_B,												 KC_K,		KC_M, KC_COMM, KC_DOT, KC_SLSH,
													NUM_ESC,  KC_SPC, NAV_L,			HML_TAB, KC_ENT, NUM_BSPC),

    [_HMOD] = LAYOUT_split_3x5_3(
        KC_Q, KC_W, KC_F, KC_P,			KC_G,												KC_J,		KC_L, KC_U, KC_Y, KC_QUOT,
				HM_A, HM_R, HM_S, HM_T,			KC_D,												KC_H,		HM_N, HM_E, HM_I, HM_O,
				KC_Z, KC_X, KC_C, KC_V,			KC_B,												KC_K,		KC_M, KC_COMM, KC_DOT, KC_SLSH,
													NUM_ESC,  KC_SPC, NAV_L,		 HML_TAB, KC_ENT, NUM_BSPC),


    [_NAV] = LAYOUT_split_3x5_3(
        KC_1,    KC_2,   KC_3,     KC_4,	 KC_5,							 KC_6,		 KC_7,		KC_8,		 KC_9,		KC_0,
				HM_A,    HM_R,   HM_S,     HM_T,	 KC_D,							 TG(_NAV), KC_LEFT, KC_UP,	 KC_DOWN, KC_RIGHT,
				KC_UNDO, KC_CUT, KC_COPY,  KC_PSTE, KC_B,							 KC_K,		 KC_M,		KC_COMM, KC_DOT,  KC_SLSH,
												 NUM_ESC,  KC_SPC, KC_TRNS,		HML_TAB, KC_ENT,   NUM_BSPC),

    [_NUM] = LAYOUT_split_3x5_3(
        KC_1,			KC_2,		KC_3,		 KC_4,		KC_5,												 KC_6,			 KC_7,		KC_8,		 KC_9,	 KC_0,
				HM_LCB,		HM_LBR, HM_LPA,  HM_PLS,	KC_EQL,											 S(KC_MINS), HM_MNS,	HM_RPA,  HM_RBR, HM_RCB,
				TG(_NUM), KC_GRV, TD_BSLS, KC_COLN, S(KC_8),										 S(KC_QUOT), KC_QUOT, KC_COMM, KC_DOT, KC_SLSH,
																	 KC_ESC,	KC_SPC,  NAV_L,			HML_TAB, KC_ENT, KC_DEL),
};



/* ------------------------------------------------------------------ */
/* Combos                                                              */
/* ------------------------------------------------------------------ */
enum combos {
  C_PAREN, // , + .      -> "()" puis curseur entre les parenthèses "<-"
	C_CBRK,
	C_BRAK,
};

const uint16_t PROGMEM combo_paren[] = {KC_COMM, KC_DOT, COMBO_END};
const uint16_t PROGMEM combo_cbrak[] = {KC_DOT, KC_SLSH, COMBO_END};
const uint16_t PROGMEM combo_brakt[] = {KC_COMM, KC_SLSH, COMBO_END};

combo_t key_combos[] = {
    [C_PAREN] = COMBO_ACTION(combo_paren),
    [C_CBRK] = COMBO_ACTION(combo_cbrak),
    [C_BRAK] = COMBO_ACTION(combo_brakt),
};

void process_combo_event(uint16_t combo_index, bool pressed) {
  switch (combo_index) {
  case C_PAREN:
    if (pressed) {
      SEND_STRING("()" SS_TAP(X_LEFT));
    }
    break;

  case C_CBRK:
    if (pressed) {
      SEND_STRING("{}" SS_TAP(X_LEFT));
    }
    break;

  case C_BRAK:
    if (pressed) {
      SEND_STRING("[]" SS_TAP(X_LEFT));
    }
    break;
  }
}

/* ------------------------------------------------------------------ */
/* Leader key : QK_LEAD puis une séquence                              */
/* ------------------------------------------------------------------ */
void leader_end_user(void) {
    if (leader_sequence_one_key(KC_E)) {
        SEND_STRING("prenom.nom@example.com");

    } else if (leader_sequence_two_keys(KC_G, KC_S)) {
        SEND_STRING("git status" SS_TAP(X_ENTER));

    } else if (leader_sequence_two_keys(KC_G, KC_P)) {
        SEND_STRING("git push" SS_TAP(X_ENTER));

    } else if (leader_sequence_two_keys(KC_T, KC_C)) {
        tap_code16(C(KC_B));
        tap_code(KC_C);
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
