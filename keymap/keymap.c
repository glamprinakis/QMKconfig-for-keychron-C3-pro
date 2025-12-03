#include QMK_KEYBOARD_H
#include "c3_pro.h" // Required for KC_OSSW

// Define layers
enum layers {
    _MAC_BASE, // Layer 0: Mac-like on Windows (Custom)
    _MAC_FN,   // Layer 1: Navigation/Fn for Mac mode
    _WIN_BASE, // Layer 2: Standard Windows (Default C3 Pro behavior)
    _WIN_FN,   // Layer 3: Fn for Windows mode
};

// --- Modifier Setup for Mac-like Layer ---
// Home Row Mods
// Left Hand
#define HRM_A MT(MOD_LGUI, KC_A) // Mapped to Win/GUI (Physical Control position)
#define HRM_S MT(MOD_LALT, KC_S) // Mapped to Alt (Physical Option position)
#define HRM_D MT(MOD_LCTL, KC_D) // Mapped to Ctrl (Physical Command position)
#define HRM_F MT(MOD_LSFT, KC_F)

// Right Hand
#define HRM_J MT(MOD_RSFT, KC_J)
#define HRM_K MT(MOD_RCTL, KC_K) // Mapped to Ctrl
#define HRM_L MT(MOD_RALT, KC_L) // Mapped to Alt
#define HRM_SCLN MT(MOD_RGUI, KC_SCLN) // Mapped to Win/GUI

// Variables for Double-Tap Shift
static uint16_t rsft_timer = 0;
static bool is_alt_tab_active = false; // Track Alt-Tab state

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // 1. Handle Alt-Tab State Release
    // If we are in Alt-Tab mode, and the user releases the Ctrl key (which was acting as Cmd),
    // we need to release the Alt key to close the switcher.
    if (!record->event.pressed && is_alt_tab_active) {
        // Check if the released key is one of the Ctrl keys
        if (keycode == KC_LCTL || keycode == KC_RCTL || keycode == HRM_D || keycode == HRM_K) {
            unregister_code(KC_LALT);
            is_alt_tab_active = false;
        }
    }

    switch (keycode) {
        // 2. Cmd+Tab -> Alt+Tab Logic
        case KC_TAB:
            if (get_mods() & MOD_MASK_CTRL) { // If Ctrl (Cmd) is held
                if (record->event.pressed) {
                    if (!is_alt_tab_active) {
                        is_alt_tab_active = true;
                        // Release Ctrl so the OS doesn't see Ctrl+Alt+Tab
                        unregister_mods(MOD_MASK_CTRL); 
                        register_code(KC_LALT); // Hold Alt
                    }
                    register_code(KC_TAB); // Press Tab
                } else {
                    unregister_code(KC_TAB); // Release Tab
                    // Do NOT release Alt here. It stays held until Ctrl is released.
                }
                return false; // Skip default Ctrl+Tab
            }
            break;

        // 3. Double-Tap Right Shift -> Caps Lock
        case KC_RSFT:
            if (record->event.pressed) {
                if (timer_elapsed(rsft_timer) < TAPPING_TERM) {
                    tap_code(KC_CAPS);
                    rsft_timer = 0; // Reset timer so triple tap doesn't trigger again immediately
                    return false; // Don't register the second shift press
                }
                rsft_timer = timer_read();
            }
            return true;
    }
    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // LAYER 0: Mac-like on Windows (Your Custom Layout)
    [_MAC_BASE] = LAYOUT_tkl_ansi(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,           KC_PSCR, KC_SCRL, KC_PAUS,
        KC_NUBS, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC, KC_INS,  KC_HOME, KC_PGUP,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, KC_DEL,  KC_END,  KC_PGDN,
        LT(_MAC_FN, KC_ESC),HRM_A,HRM_S,   HRM_D,   HRM_F,   KC_G,    KC_H,    HRM_J,   HRM_K,   HRM_L,   HRM_SCLN,KC_QUOT,          KC_ENT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,                   KC_RSFT,          KC_UP,
        KC_LGUI, KC_LCTL, KC_LALT,                   KC_SPC,                             KC_RALT, KC_RCTL, KC_APP,  KC_RGUI,          KC_LEFT, KC_DOWN, KC_RGHT
    ),

    // LAYER 1: Navigation / Function for Mac-like mode
    // Mappings based on Karabiner:
    // Caps Lock (Hold) -> Layer Active
    // I -> Up
    // J -> Left
    // K -> Down
    // L -> Right
    // H -> Escape
    // D -> Home (Cmd+Left)
    // F -> End (Cmd+Right)
    // ; -> Alt (Option)
    [_MAC_FN] = LAYOUT_tkl_ansi(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        KC_OSSW, _______, _______, _______, _______, _______, _______, _______, KC_UP,   _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, KC_HOME, KC_END,  _______, KC_ESC,  KC_LEFT, KC_DOWN, KC_RGHT, KC_LALT, _______,          _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,                   _______,          _______,
        _______, _______, _______,                   _______,                            _______, _______, _______, _______,          _______, _______, _______
    ),

    // LAYER 2: Standard Windows Layout (Reset to Normal)
    [_WIN_BASE] = LAYOUT_tkl_ansi(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,           KC_PSCR, KC_SCRL, KC_PAUS,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC, KC_INS,  KC_HOME, KC_PGUP,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, KC_DEL,  KC_END,  KC_PGDN,
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,          KC_ENT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,                   KC_RSFT,          KC_UP,
        KC_LCTL, KC_LGUI, KC_LALT,                   KC_SPC,                             KC_RALT, MO(_WIN_FN), KC_APP, KC_RCTL,     KC_LEFT, KC_DOWN, KC_RGHT
    ),

    // LAYER 3: Function Layer for Windows Mode
    [_WIN_FN] = LAYOUT_tkl_ansi(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        KC_OSSW, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,                   _______,          _______,
        _______, _______, _______,                   _______,                            _______, _______, _______, _______,          _______, _______, _______
    )
};

// Key Override for Ctrl+Q -> Alt+F4
const key_override_t ctrl_q_override = ko_make_basic(MOD_MASK_CTRL, KC_Q, LALT(KC_F4));

// 1. App Switcher: Cmd(Ctrl) + Tab -> Alt + Tab (Handled in process_record_user)
// const key_override_t cmd_tab_override = ko_make_basic(MOD_MASK_CTRL, KC_TAB, LALT(KC_TAB));

// 2. Spotlight: Cmd(Ctrl) + Space -> Win + S (Search)
const key_override_t cmd_space_override = ko_make_basic(MOD_MASK_CTRL, KC_SPC, LGUI(KC_S));

// 3. Jump Words: Option(Alt) + Left/Right -> Ctrl + Left/Right
const key_override_t opt_left_override = ko_make_basic(MOD_MASK_ALT, KC_LEFT, LCTL(KC_LEFT));
const key_override_t opt_right_override = ko_make_basic(MOD_MASK_ALT, KC_RGHT, LCTL(KC_RGHT));

// 4. Line Start/End: Cmd(Ctrl) + Left/Right -> Home/End
const key_override_t cmd_left_override = ko_make_basic(MOD_MASK_CTRL, KC_LEFT, KC_HOME);
const key_override_t cmd_right_override = ko_make_basic(MOD_MASK_CTRL, KC_RGHT, KC_END);

// 5. Screenshots: Cmd(Ctrl) + Shift + 3/4 -> Win + Shift + S
const key_override_t cmd_shift_3_override = ko_make_basic(MOD_MASK_CTRL | MOD_MASK_SHIFT, KC_3, LGUI(LSFT(KC_S)));
const key_override_t cmd_shift_4_override = ko_make_basic(MOD_MASK_CTRL | MOD_MASK_SHIFT, KC_4, LGUI(LSFT(KC_S)));

// 6. Force Quit: Cmd(Ctrl) + Option(Alt) + Esc -> Ctrl + Shift + Esc
const key_override_t force_quit_override = ko_make_basic(MOD_MASK_CTRL | MOD_MASK_ALT, KC_ESC, LCTL(LSFT(KC_ESC)));

// Standard QMK definition for key_overrides
const key_override_t *key_overrides[] = {
    &ctrl_q_override,
    // &cmd_tab_override, // Handled manually
    &cmd_space_override,
    &opt_left_override,
    &opt_right_override,
    &cmd_left_override,
    &cmd_right_override,
    &cmd_shift_3_override,
    &cmd_shift_4_override,
    &force_quit_override,
    NULL
};