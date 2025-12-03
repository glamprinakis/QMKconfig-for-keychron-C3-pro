# QMK Keymap for Mac-like Experience on Windows

This keymap is designed to replicate a Mac-like experience on Windows, based on your Karabiner configuration.

## Features

1.  **Mac Modifier Positions**:
    -   **Command (Thumb/Inner)**: Mapped to `Ctrl`. This allows `Command+C`, `Command+V` to work as `Ctrl+C`, `Ctrl+V` (Copy/Paste) on Windows.
    -   **Option (Middle)**: Mapped to `Alt`.
    -   **Control (Corner)**: Mapped to `Win` (Gui).

2.  **Home Row Mods**:
    -   `A` / `;`: Win (Gui)
    -   `S` / `L`: Alt
    -   `D` / `K`: Ctrl (Command behavior)
    -   `F` / `J`: Shift

3.  **Hyper Key**:
    -   `Caps Lock` acts as a Layer Toggle for the Navigation Layer.
    -   `Caps Lock` + `H/J/K/L` -> Arrow Keys (Left, Down, Up, Right).

4.  **Mac Shortcuts**:
    -   `Command + Q` (Physical Inner + Q) -> `Alt + F4` (Close Window).
    -   Since "Command" is mapped to `Ctrl`, this is implemented as an override for `Ctrl + Q`.

## Installation

1.  Locate your keyboard's folder in the QMK firmware repository (e.g., `qmk_firmware/keyboards/<keyboard_model>/keymaps/`).
2.  Create a new folder named `mac_windows` (or your username).
3.  Copy `keymap.c`, `config.h`, and `rules.mk` into that folder.
4.  Compile and flash your keyboard:
    ```bash
    qmk compile -kb <keyboard_model> -km mac_windows
    ```

## Customization

-   **Keyboard Layout**: The `keymap.c` uses a generic 60% layout. You may need to adjust the `LAYOUT` macro to match your specific keyboard's matrix.
-   **Home Row Mods**: You can adjust the `TAPPING_TERM` in `config.h` if the modifiers trigger too easily or too slowly.
