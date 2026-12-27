#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <ViGEm/Client.h>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include "wupstream.h"

// Convertit les axes du GamePad (~ -1100 à +1100) vers Xbox 360 (-32768 à 32767)
static SHORT scale_axis(int val) {
    // Petite zone morte (deadzone) pour éviter le drift au repos
    if (val > -60 && val < 60) return 0;
    long scaled = (static_cast<long>(val) * 32767) / 1100;
    if (scaled > 32767) scaled = 32767;
    if (scaled < -32768) scaled = -32768;
    return static_cast<SHORT>(scaled);
}

// Callback pour renvoyer les vibrations du jeu PC vers le moteur du GamePad
static VOID CALLBACK on_rumble(
    PVIGEM_CLIENT Client,
    PVIGEM_TARGET Target,
    UCHAR LargeMotor,
    UCHAR SmallMotor,
    UCHAR LedNumber,
    LPVOID UserData)
{
    wupstream* pad = static_cast<wupstream*>(UserData);
    if (pad) {
        wupstream_rumble(pad, (LargeMotor > 40 || SmallMotor > 40) ? 1 : 0);
    }
}

int main() {
    printf("=== Passerelle Wii U GamePad -> Manette Xbox 360 ===\n");
    printf("1. Sur ton GamePad, ouvre Homebrew Menu et appuie sur [-] (Stream).\n");
    printf("2. Recherche du GamePad sur le reseau Wi-Fi (30s)...\n");

    wupstream* pad = wupstream_open(NULL, 30000, "Xbox 360 Controller");
    if (!pad) {
        printf("[Erreur] Aucun GamePad trouve en mode Stream.\n");
        return 1;
    }
    printf("[OK] GamePad connecte !\n");

    // Initialisation de ViGEmBus
    PVIGEM_CLIENT client = vigem_alloc();
    if (!client || !VIGEM_SUCCESS(vigem_connect(client))) {
        printf("[Erreur] Impossible de se connecter au pilote ViGEmBus.\n");
        wupstream_close(pad);
        return 1;
    }

    PVIGEM_TARGET target = vigem_target_x360_alloc();
    if (!VIGEM_SUCCESS(vigem_target_add(client, target))) {
        printf("[Erreur] Impossible de creer la manette Xbox 360 virtuelle.\n");
        vigem_disconnect(client);
        vigem_free(client);
        wupstream_close(pad);
        return 1;
    }

    // Active les vibrations du GamePad
    vigem_target_x360_register_notification(client, target, &on_rumble, pad);

    // Coupe le retroeclairage de l'ecran du GamePad pour economiser la batterie
    wupstream_backlight(pad, 0, 0);
    printf("[OK] Manette Xbox 360 active (ecran GamePad eteint).\n");
    printf("Appuie sur HOME -> Disconnect sur le GamePad pour quitter.\n");

    // Envoie une image noire initiale pour valider le flux
    uint8_t* black_frame = new uint8_t[WUPSTREAM_W * WUPSTREAM_H * 4]();
    wupstream_frame(pad, black_frame, WUPSTREAM_W * 4, WUPSTREAM_RGBA);

    wupstream_input_t in{};
    XUSB_REPORT report{};

    while (wupstream_input(pad, &in) == 0) {
        std::memset(&report, 0, sizeof(report));

        // Mapping des boutons (disposition Xbox : B WiiU = A Xbox, A WiiU = B Xbox, etc.)
        if (in.buttons & WUPSTREAM_B)     report.wButtons |= XUSB_GAMEPAD_A;
        if (in.buttons & WUPSTREAM_A)     report.wButtons |= XUSB_GAMEPAD_B;
        if (in.buttons & WUPSTREAM_Y)     report.wButtons |= XUSB_GAMEPAD_X;
        if (in.buttons & WUPSTREAM_X)     report.wButtons |= XUSB_GAMEPAD_Y;

        if (in.buttons & WUPSTREAM_UP)    report.wButtons |= XUSB_GAMEPAD_DPAD_UP;
        if (in.buttons & WUPSTREAM_DOWN)  report.wButtons |= XUSB_GAMEPAD_DPAD_DOWN;
        if (in.buttons & WUPSTREAM_LEFT)  report.wButtons |= XUSB_GAMEPAD_DPAD_LEFT;
        if (in.buttons & WUPSTREAM_RIGHT) report.wButtons |= XUSB_GAMEPAD_DPAD_RIGHT;

        if (in.buttons & WUPSTREAM_L)     report.wButtons |= XUSB_GAMEPAD_LEFT_SHOULDER;
        if (in.buttons & WUPSTREAM_R)     report.wButtons |= XUSB_GAMEPAD_RIGHT_SHOULDER;
        if (in.buttons & WUPSTREAM_PLUS)  report.wButtons |= XUSB_GAMEPAD_START;
        if (in.buttons & WUPSTREAM_MINUS) report.wButtons |= XUSB_GAMEPAD_BACK;
        if (in.buttons & WUPSTREAM_L3)    report.wButtons |= XUSB_GAMEPAD_LEFT_THUMB;
        if (in.buttons & WUPSTREAM_R3)    report.wButtons |= XUSB_GAMEPAD_RIGHT_THUMB;
        if (in.buttons & WUPSTREAM_TV)    report.wButtons |= XUSB_GAMEPAD_GUIDE;

        // Gachettes ZL / ZR -> Triggers analogiques Xbox
        report.bLeftTrigger  = (in.buttons & WUPSTREAM_ZL) ? 255 : 0;
        report.bRightTrigger = (in.buttons & WUPSTREAM_ZR) ? 255 : 0;

        // Sticks analogiques
        report.sThumbLX = scale_axis(in.lx);
        report.sThumbLY = scale_axis(in.ly);
        report.sThumbRX = scale_axis(in.rx);
        report.sThumbRY = scale_axis(in.ry);

        vigem_target_x360_update(client, target, report);

        // ~120 Hz de polling pour une reactivite maximale sans charger le CPU
        Sleep(8);
    }

    printf("GamePad deconnecte. Fermeture...\n");
    delete[] black_frame;
    vigem_target_x360_unregister_notification(target);
    vigem_target_remove(client, target);
    vigem_target_free(target);
    vigem_disconnect(client);
    vigem_free(client);
    wupstream_close(pad);
    return 0;
}
