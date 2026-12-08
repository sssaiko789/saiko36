// Keymap de référence : clavier split 36 touches (3x5 + 3 pouces par côté)
//   Layer 0 _BASE : Colemak + home row mods
//   Layer 1 _NAV  : chiffres, flèches, presse-papiers
//   Layer 2 _EX   : exemples de toutes les fonctions « avancées » (voir README.md)
//
// Prérequis côté PC : disposition clavier US (QWERTY). Le Colemak est fait par le firmware.
#include QMK_KEYBOARD_H

enum layers { _BASE, _NAV, _EX };

/* ------------------------------------------------------------------ */
/* Alias de touches                                                    */
/* ------------------------------------------------------------------ */

// Home row mods (Mod-Tap) : tap = lettre, hold = modificateur
#define HM_A LGUI_T(KC_A)
#define HM_R LALT_T(KC_R)
#define HM_S LCTL_T(KC_S)
#define HM_T LSFT_T(KC_T)
#define HM_N RSFT_T(KC_N)
#define HM_E RCTL_T(KC_E)
#define HM_I LALT_T(KC_I)
#define HM_O RGUI_T(KC_O)

// Layer-Tap : tap = touche, hold = layer
#define NAV_SPC LT(_NAV, KC_SPC)
#define EX_DEL  LT(_EX, KC_DEL)

/* ------------------------------------------------------------------ */
/* Keycodes personnalisés (macros)                                     */
/* ------------------------------------------------------------------ */
enum custom_keycodes {
    M_ARROW = SAFE_RANGE,  // "->"
    M_GITST,               // "git status" + Entrée
    M_GITCM,               // git commit -m "" + curseur entre les guillemets
    M_EMAIL,               // texte fixe (adresse e-mail)
};

/* ------------------------------------------------------------------ */
/* Tap dance                                                           */
/* ------------------------------------------------------------------ */
enum tap_dances {
    TD_ESC_CAPS,  // 1 tap = Échap, 2 taps = Verr. Maj
    TD_CLIP,      // 1 tap = Copier, 2 taps = Coller, hold = Couper
    TD_BRACK,     // 1 tap = (, 2 taps = [, hold = {
};

// Tap dance « tap / double-tap / hold » avec 3 keycodes différents
typedef struct {
    uint16_t tap;
    uint16_t dtap;
    uint16_t hold;
    uint16_t registered;  // keycode actuellement enfoncé (pour le relâcher dans reset)
} td_tap_hold_t;

static void td_tap_hold_finished(tap_dance_state_t *state, void *user_data) {
    td_tap_hold_t *td = (td_tap_hold_t *)user_data;
    if (state->count == 1) {
        td->registered = state->pressed ? td->hold : td->tap;  // touche encore enfoncée = hold
    } else {
        td->registered = td->dtap;                             // 2 taps ou plus
    }
    register_code16(td->registered);
}

static void td_tap_hold_reset(tap_dance_state_t *state, void *user_data) {
    td_tap_hold_t *td = (td_tap_hold_t *)user_data;
    if (td->registered) {
        unregister_code16(td->registered);
        td->registered = 0;
    }
}

#define TD_TAP_DTAP_HOLD(tap, dtap, hold) \
    { .fn = {NULL, td_tap_hold_finished, td_tap_hold_reset}, .user_data = (void *)&((td_tap_hold_t){tap, dtap, hold, 0}) }

tap_dance_action_t tap_dance_actions[] = {
    [TD_ESC_CAPS] = ACTION_TAP_DANCE_DOUBLE(KC_ESC, KC_CAPS),        // tap dance simple (2 actions)
    [TD_CLIP]     = TD_TAP_DTAP_HOLD(C(KC_C), C(KC_V), C(KC_X)),     // tap / double-tap / hold
    [TD_BRACK]    = TD_TAP_DTAP_HOLD(KC_LPRN, KC_LBRC, KC_LCBR),
};

/* ------------------------------------------------------------------ */
/* Keymap                                                              */
/* ------------------------------------------------------------------ */
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    /* Layer 0 : Colemak + home row mods (GUI / ALT / CTRL / SHIFT)
     * ┌────┬────┬────┬────┬────┐   ┌────┬────┬────┬────┬────┐
     * │ Q  │ W  │ F  │ P  │ G  │   │ J  │ L  │ U  │ Y  │ '  │
     * │ A  │ R  │ S  │ T  │ D  │   │ H  │ N  │ E  │ I  │ O  │   (A R S T / N E I O = mods au hold)
     * │ Z  │ X  │ C  │ V  │ B  │   │ K  │ M  │ ,  │ .  │ /  │
     * └────┴────┴────┼────┼────┤   ├────┼────┼────┴────┴────┘
     *      Esc   Tab  Space(NAV)     Enter  Bksp  Del(EX)
     */
    [_BASE] = LAYOUT_split_3x5_3(
        KC_Q,  KC_W,  KC_F,  KC_P,  KC_G,      KC_J,  KC_L,  KC_U,    KC_Y,   KC_QUOT,
        HM_A,  HM_R,  HM_S,  HM_T,  KC_D,      KC_H,  HM_N,  HM_E,    HM_I,   HM_O,
        KC_Z,  KC_X,  KC_C,  KC_V,  KC_B,      KC_K,  KC_M,  KC_COMM, KC_DOT, KC_SLSH,
                      KC_ESC, KC_TAB, NAV_SPC,  KC_ENT, KC_BSPC, EX_DEL
    ),

    /* Layer 1 : navigation (maintenir Space) — flèches à droite, mods + presse-papiers à gauche */
    [_NAV] = LAYOUT_split_3x5_3(
        KC_1,    KC_2,    KC_3,    KC_4,    KC_5,        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,     XXXXXXX, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT,
        C(KC_Z), C(KC_X), C(KC_C), C(KC_V), C(KC_Y),     KC_HOME, KC_PGDN, KC_PGUP, KC_END,  KC_DEL,
                          KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS
    ),

    /* Layer 2 : EXEMPLES (maintenir la pouce droit extérieur)
     * Gauche : tap dance, one-shot, layer keys   |   Droite : macros, repeat, boot, média */
    [_EX] = LAYOUT_split_3x5_3(
        // Rangée haute  : TD simple | TD copier/coller/couper | TD parenthèses | Leader | Caps Word
        TD(TD_ESC_CAPS),   TD(TD_CLIP),       TD(TD_BRACK),     QK_LEAD,          CW_TOGG,
        // (droite)      : macros
                                                                M_ARROW, M_GITST, M_GITCM, M_EMAIL, XXXXXXX,
        // Rangée du milieu : one-shot mods | Mod-Tap multi-mods
        OSM(MOD_LGUI),     OSM(MOD_LALT),     OSM(MOD_LCTL),    OSM(MOD_LSFT),    MT(MOD_LCTL | MOD_LSFT, KC_ESC),
        // (droite)      : repeat keys + média
                                                                QK_REP, QK_AREP, KC_MPLY, KC_MPRV, KC_MNXT,
        // Rangée basse  : TT | TG | OSL | LM (layer + mod) | TO
        TT(_NAV),          TG(_NAV),          OSL(_NAV),        LM(_NAV, MOD_LSFT), TO(_BASE),
        // (droite)      : boot / reset EEPROM / média
                                                                QK_BOOT, EE_CLR, KC_MUTE, KC_VOLD, KC_VOLU,
        // Pouces
                           XXXXXXX, XXXXXXX, KC_TRNS,           KC_TRNS, KC_TRNS, KC_TRNS
    ),
};

/* ------------------------------------------------------------------ */
/* Tap-hold : réglages par touche                                      */
/* ------------------------------------------------------------------ */

// Durée du tapping term par touche (TAPPING_TERM_PER_KEY)
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case HM_A:
        case HM_O:
            return TAPPING_TERM + 50;  // auriculaires : plus lents
        case NAV_SPC:
            return TAPPING_TERM - 40;  // pouce : hold plus rapide
        default:
            return TAPPING_TERM;
    }
}

// Hold immédiat dès qu'une autre touche est pressée (HOLD_ON_OTHER_KEY_PRESS_PER_KEY)
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case EX_DEL:
            return true;   // le layer EX s'active tout de suite
        default:
            return false;
    }
}

// Chordal Hold : règle « mains opposées » sauf pour les layer-taps (CHORDAL_HOLD)
bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record,
                      uint16_t other_keycode, keyrecord_t *other_record) {
    // Les layers doivent rester accessibles avec des touches de la même main (ex. chiffres de NAV)
    if (IS_QK_LAYER_TAP(tap_hold_keycode)) {
        return true;
    }
    return get_chordal_hold_default(tap_hold_record, other_record);
}

/* ------------------------------------------------------------------ */
/* Combos                                                              */
/* ------------------------------------------------------------------ */
enum combos {
    C_ESC,     // W + F      -> Échap
    C_UNDO,    // Z + X      -> Ctrl+Z
    C_CAPSW,   // V + B      -> Caps Word
    C_PAREN,   // , + .      -> "()" puis curseur entre les parenthèses (COMBO_ACTION)
};

const uint16_t PROGMEM combo_esc[]   = {KC_W, KC_F, COMBO_END};
const uint16_t PROGMEM combo_undo[]  = {KC_Z, KC_X, COMBO_END};
const uint16_t PROGMEM combo_capsw[] = {KC_V, KC_B, COMBO_END};
const uint16_t PROGMEM combo_paren[] = {KC_COMM, KC_DOT, COMBO_END};

combo_t key_combos[] = {
    [C_ESC]   = COMBO(combo_esc, KC_ESC),
    [C_UNDO]  = COMBO(combo_undo, C(KC_Z)),
    [C_CAPSW] = COMBO(combo_capsw, CW_TOGG),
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
const key_override_t shift_bspc_del  = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);   // Shift+Bksp = Suppr
const key_override_t shift_comm_scln = ko_make_basic(MOD_MASK_SHIFT, KC_COMM, KC_SCLN);  // Shift+,    = ;
const key_override_t shift_dot_coln  = ko_make_basic(MOD_MASK_SHIFT, KC_DOT,  KC_COLN);  // Shift+.    = :

const key_override_t *key_overrides[] = {
    &shift_bspc_del,
    &shift_comm_scln,
    &shift_dot_coln,
    NULL,  // terminateur obligatoire
};

/* ------------------------------------------------------------------ */
/* Leader key : QK_LEAD puis une séquence                              */
/* ------------------------------------------------------------------ */
void leader_end_user(void) {
    if (leader_sequence_one_key(KC_E)) {
        // Leader, e        -> adresse e-mail
        SEND_STRING("prenom.nom@example.com");
    } else if (leader_sequence_two_keys(KC_G, KC_S)) {
        // Leader, g, s     -> git status
        SEND_STRING("git status" SS_TAP(X_ENTER));
    } else if (leader_sequence_two_keys(KC_G, KC_P)) {
        // Leader, g, p     -> git push
        SEND_STRING("git push" SS_TAP(X_ENTER));
    } else if (leader_sequence_two_keys(KC_T, KC_C)) {
        // Leader, t, c     -> tmux : Ctrl+B puis c (nouvelle fenêtre)
        tap_code16(C(KC_B));
        tap_code(KC_C);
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
        case M_ARROW:
            SEND_STRING("->");
            return false;
        case M_GITST:
            SEND_STRING("git status" SS_TAP(X_ENTER));
            return false;
        case M_GITCM:
            SEND_STRING("git commit -m \"\"" SS_TAP(X_LEFT));
            return false;
        case M_EMAIL:
            SEND_STRING("prenom.nom@example.com");
            return false;
    }
    return true;
}
