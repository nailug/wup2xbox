# wup2xbox

Use your **Wii U GamePad** (running [wup-homebrew](https://github.com/)) as a standalone wireless **Xbox 360 controller** on Windows over Wi-Fi — **no Wii U console and no Sunshine required**.

*(Lire la documentation en français plus bas)*

---

## Features

- **Direct Wi-Fi connection** using `libwupstream` (GamePad Stream mode).
- **Full Xbox 360 controller emulation** via [ViGEmBus](https://github.com/nefarius/ViGEmBus) (sticks with deadzone calibration, D-pad, analog ZL/ZR triggers, L3/R3, Start/Back/Guide).
- **Xbox button layout mapping** (`B` → `A`, `A` → `B`, `Y` → `X`, `X` → `Y`).
- **Force feedback / Rumble support** forwarded directly to the GamePad motor.
- **Battery-saving mode**: automatically turns off the GamePad screen backlight while connected.

## Requirements

1. **Wii U GamePad** with [wup-homebrew](https://github.com/ravensclawx/wup-homebrew) installed.
2. **Windows 10 / 11 (x64)** with the **[ViGEmBus driver](https://github.com/nefarius/ViGEmBus)** installed.
3. Both your PC and your GamePad connected to the **same Wi-Fi network**.

## How to Use

1. Download `wup2xbox.exe` from the **[Releases](../../releases)** page.
2. Turn on your Wii U GamePad and press **`-` (Minus)** on the Homebrew Menu main screen to enter **Stream** mode.
3. Run `wup2xbox.exe` on your PC.
4. Once connected, the GamePad backlight turns off to save battery and Windows detects a new **Controller (XBOX 360 For Windows)**.
5. To disconnect, press **HOME → Disconnect** on the GamePad or close the `wup2xbox.exe` console window.

## Building from Source (MSYS2 / MinGW-w64)

1. Install [MSYS2](https://msys2.org) and open the **MSYS2 MINGW64** terminal:
   ```bash
   pacman -S --needed base-devel mingw-w64-x86_64-toolchain mingw-w64-x86_64-nasm git patch
   ```
2. Clone [ravensclawx/wup-homebrew](https://github.com/ravensclawx/wup-homebrew), go into `libwupstream/`, and build `libwupstream.a`:
   ```bash
   ./build.sh
   ```
3. Clone [nefarius/ViGEmClient](https://github.com/nefarius/ViGEmClient) and copy `include/ViGEm/`, `src/ViGEmClient.cpp`, `src/Internal.h`, and `src/UniUtil.h` alongside `wup2xbox.cpp` and `wupstream.h`.
4. Compile the standalone binary:
   ```bash
   g++ -O2 -static wup2xbox.cpp ViGEmClient.cpp build/libwupstream.a -I. -lws2_32 -lwinmm -lsetupapi -o wup2xbox.exe
   ```

---

# Documentation (Français)

Utilisez votre **Wii U GamePad** (équipé de [wup-homebrew](https://github.com/ravensclawx/wup-homebrew)) comme une **manette Xbox 360** sans fil sur Windows via Wi-Fi — **sans allumer la console Wii U et sans installer Sunshine**.

## Fonctionnalités

- **Connexion Wi-Fi directe** via `libwupstream` (mode Stream du GamePad).
- **Émulation complète d'une manette Xbox 360** via [ViGEmBus](https://github.com/nefarius/ViGEmBus) (sticks calibrés avec zone morte, croix directionnelle, gâchettes analogiques ZL/ZR, L3/R3, Start/Back/Guide).
- **Mapping des boutons au format Xbox** (`B` → `A`, `A` → `B`, `Y` → `X`, `X` → `Y`).
- **Gestion des vibrations** transmises au moteur du GamePad.
- **Économie de batterie** : éteint automatiquement le rétroéclairage de l'écran du GamePad pendant la session.

## Prérequis

1. Un **Wii U GamePad** équipé de [wup-homebrew](https://github.com/ravensclawx/wup-homebrew).
2. **Windows 10 / 11 (64 bits)** avec le pilote **[ViGEmBus](https://github.com/nefarius/ViGEmBus)** installé.
3. Le PC et le GamePad connectés sur le **même réseau Wi-Fi**.

## Utilisation

1. Téléchargez `wup2xbox.exe` depuis l'onglet **[Releases](../../releases)**.
2. Allumez le Wii U GamePad et appuyez sur **`-` (Minus)** depuis l'écran d'accueil du Homebrew Menu pour passer en mode **Stream**.
3. Lancez `wup2xbox.exe` sur votre PC.
4. Une fois connecté, l'écran du GamePad s'éteint pour économiser la batterie et Windows détecte une manette **Controller (XBOX 360 For Windows)**.
5. Pour quitter, appuyez sur **HOME → Disconnect** sur le GamePad ou fermez la fenêtre de `wup2xbox.exe`.

## Credits & License

- Built on **[libwupstream](https://github.com/ravensclawx/wup-homebrew)** by *ravensclawx* and **[ViGEmClient](https://github.com/nefarius/ViGEmClient)** by *nefarius*.
- Licensed under **GPL-2.0** (in accordance with `x264` bundled inside `libwupstream`).
