#include <stdio.h>
#include <string.h>

// Windows-spezifischer Header, falls die ältere CMD genutzt wird
#ifdef _WIN32
#include <windows.h>
void enable_ansi() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#else
void enable_ansi() {}
#endif

int main() {
    enable_ansi(); // Aktiviert ANSI-Codes unter Windows

    const char *text = "Das ist ein weicher Farbverlauf direkt in der C-Konsole!";
    int len = strlen(text);

    // Startfarbe (Blau: R=0, G=150, B=255)
    int r1 = 0, g1 = 150, b1 = 255;
    // Endfarbe (Pink/Rot: R=255, G=50, B=100)
    int r2 = 255, g2 = 50, b2 = 100;

    for (int i = 0; i < len; i++) {
        // Berechnet den Fortschritt (0.0 bis 1.0)
        float ratio = (float)i / (len - 1);

        // Lineare Interpolation der RGB-Werte
        int r = r1 + (int)((r2 - r1) * ratio);
        int g = g1 + (int)((g2 - g1) * ratio);
        int b = b1 + (int)((b2 - b1) * ratio);

        // ANSI True-Color-Sequenz: \x1b[38;2;<R>;<G>;<B>m
        printf("\x1b[38;2;%d;%d;%dm%c", r, g, b, text[i]);
    }

    // Farbe am Ende wieder auf Standard zurücksetzen
    printf("\x1b[0m\n");

    return 0;
}