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
/* Keycodes personnalisés (macros)                                     */
/* ------------------------------------------------------------------ */
enum custom_keycodes {
    M_EMAIL1,               // texte fixe (adresse e-mail)
    M_EMAIL2,
    M_EMAIL3,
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

    [_FNC] = LAYOUT_split_3x5_3(
        KC_F1, KC_F2, KC_F3, KC_F4,	KC_F5,				       	    KC_F6, KC_F7, KC_F8, KC_F9,	KC_F10,
				KC_F11, KC_F12, KC_BRID, KC_BRIU, KC_F13,							 KC_CAPS, KC_VOLU, KC_VOLD, KC_INS,   KC_O,
				KC_Z, KC_X, KC_CALC, KC_V,		 KC_B,									KC_K, KC_MUTE, M_EMAIL1, M_EMAIL2, M_EMAIL3,
													NUM_ESC, KC_SPC, NAV_L,			HML_TAB, KC_ENT, NUM_BSPC),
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

// Touches pour lesquelles la séquence se termine tout de suite
static const uint16_t instant_keys[] = {
		KC_N, KC_E, KC_I, KC_O,
    KC_F,
    KC_A, KC_R, KC_S, KC_T,
    KC_ENT,
};

static const uint16_t neio_keys[]   = { KC_N,    KC_E,    KC_I,  KC_O    };
static const uint16_t neio_arrows[] = { KC_LEFT, KC_DOWN, KC_UP, KC_RGHT };

static const uint16_t arst_keys[]   = { KC_A, KC_R, KC_S, KC_T };
static const uint16_t arst_mods[] = { KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT };

bool leader_add_user(uint16_t keycode) {
    // for (uint8_t i = 0; i < ARRAY_SIZE(instant_keys); i++) {
    //     if (leader_sequence_one_key(instant_keys[i])) {
    //         return true;
    //     }
    // }
    // return false;
		return true;
}

void leader_end_user(void) {
    if (leader_sequence_one_key(KC_ENT)) {
        layer_move(_BASE);
        return;
    }

    if (leader_sequence_one_key(KC_F)) {
        layer_on(_FNC);
        return;
    }

    for (uint8_t i = 0; i < ARRAY_SIZE(neio_keys); i++) {
        if (leader_sequence_one_key(neio_keys[i])) {
            tap_code(neio_arrows[i]);  // seulement la flèche correspondante
            layer_on(_NAV);
            return;
        }
    }

    for (uint8_t i = 0; i < ARRAY_SIZE(arst_keys); i++) {
        if (leader_sequence_one_key(arst_keys[i])) {
						add_oneshot_mods(MOD_BIT(arst_mods[i]));
            return;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Macros personnalisées                                               */
/* ------------------------------------------------------------------ */
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return true;
    }
    switch (keycode) {
        case M_EMAIL1:
            SEND_STRING("amalou.juju@gmail.com");
            return false;
        case M_EMAIL2:
            SEND_STRING("amalou.jugurtha@gmail.com");
            return false;
        case M_EMAIL3:
            SEND_STRING("amalou.jugurtha@outlook.com");
            return false;
    }
    return true;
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
