#include "ui.h"

void ui_clearScreen(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void ui_pause(void) {
    printf("\n%s  Tekan [ENTER] untuk melanjutkan...%s", CLR_CYAN, CLR_RESET);
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Bersihkan sisa buffer
    getchar(); // Tunggu tombol ENTER
}

void ui_printLine(char symbol) {
    printf("+");
    for (int i = 0; i < SCREEN_WIDTH - 2; i++) {
        printf("%c", symbol);
    }
    printf("+\n");
}

void ui_printCenter(const char* text, const char* color) {
    int len = (int)strlen(text);
    int innerWidth = SCREEN_WIDTH - 2;
    
    if (len >= innerWidth) {
        printf("|%s%-*.*s%s|\n", color, innerWidth, innerWidth, text, CLR_RESET);
        return;
    }

    int padLeft = (innerWidth - len) / 2;
    int padRight = innerWidth - len - padLeft;

    printf("|%s%*s%s%*s%s|\n", color, padLeft, "", text, padRight, "", CLR_RESET);
}

void ui_printHeader(const char* title, const char* subtitle) {
    ui_clearScreen();
    ui_printLine('=');
    ui_printCenter(title, CLR_CYAN);
    if (subtitle != NULL && strlen(subtitle) > 0) {
        ui_printCenter(subtitle, CLR_WHITE);
    }
    ui_printLine('=');
}

void ui_printBox(const char* title, const char* content[], int lineCount, const char* borderColor) {
    int innerWidth = SCREEN_WIDTH - 4; // Margin 1 spasi kiri & kanan di dalam kotak

    printf("%s", borderColor);
    ui_printLine('-');
    if (title != NULL && strlen(title) > 0) {
        printf("| %s%-*s%s%s |\n", CLR_BOLD, innerWidth, title, CLR_RESET, borderColor);
        ui_printLine('-');
    }
    printf("%s", CLR_RESET);

    for (int i = 0; i < lineCount; i++) {
        printf("%s|%s %-*s %s|%s\n", borderColor, CLR_RESET, innerWidth, content[i], borderColor, CLR_RESET);
    }

    printf("%s", borderColor);
    ui_printLine('-');
    printf("%s", CLR_RESET);
}

void ui_showAlert(const char* message, int alertType) {
    const char* color = CLR_WHITE;
    const char* prefix = "[INFO]";

    switch (alertType) {
        case ALERT_SUCCESS:
            color = CLR_GREEN;
            prefix = "[BERHASIL]";
            break;
        case ALERT_ERROR:
            color = CLR_RED;
            prefix = "[ERROR]";
            break;
        case ALERT_WARNING:
            color = CLR_YELLOW;
            prefix = "[PERINGATAN]";
            break;
        case ALERT_INFO:
        default:
            color = CLR_CYAN;
            prefix = "[INFO]";
            break;
    }

    char formattedMsg[SCREEN_WIDTH];
    snprintf(formattedMsg, sizeof(formattedMsg), "%s %s", prefix, message);

    printf("\n%s", color);
    ui_printLine('-');
    printf("| %-*s |\n", SCREEN_WIDTH - 4, formattedMsg);
    ui_printLine('-');
    printf("%s", CLR_RESET);
}

void ui_printTableLine(const int colWidths[], int colCount, char symbol) {
    printf("+");
    for (int i = 0; i < colCount; i++) {
        // +2 untuk padding 1 spasi kiri dan 1 spasi kanan per sel
        for (int j = 0; j < colWidths[i] + 2; j++) {
            printf("%c", symbol);
        }
        printf("+");
    }
    printf("\n");
}

void ui_printTableRow(const char* cells[], const int colWidths[], int colCount, const char* textColor) {
    printf("|");
    for (int i = 0; i < colCount; i++) {
        char safeText[128];
        ui_truncateText(cells[i], safeText, colWidths[i]);
        printf(" %s%-*s%s |", textColor, colWidths[i], safeText, CLR_RESET);
    }
    printf("\n");
}

void ui_truncateText(const char* source, char* dest, int maxWidth) {
    int len = (int)strlen(source);
    if (len <= maxWidth) {
        strcpy(dest, source);
    } else if (maxWidth > 3) {
        strncpy(dest, source, maxWidth - 3);
        dest[maxWidth - 3] = '\0';
        strcat(dest, "...");
    } else {
        strncpy(dest, source, maxWidth);
        dest[maxWidth] = '\0';
    }
}

void ui_printPrompt(const char* promptText) {
    printf("\n%s  %s > %s", CLR_BOLD, promptText, CLR_RESET);
}