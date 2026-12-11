#ifndef UI_H
#define UI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Standar lebar tampilan aplikasi PetCare (80 karakter)
#define SCREEN_WIDTH 80

// Kode Warna Terminal (ANSI Escape Codes)
#define CLR_RESET   "\033[0m"
#define CLR_BOLD    "\033[1m"
#define CLR_RED     "\033[1;31m"
#define CLR_GREEN   "\033[1;32m"
#define CLR_YELLOW  "\033[1;33m"
#define CLR_BLUE    "\033[1;34m"
#define CLR_MAGENTA "\033[1;35m"
#define CLR_CYAN    "\033[1;36m"
#define CLR_WHITE   "\033[1;37m"

// Tipe Alert / Notifikasi
#define ALERT_SUCCESS 1
#define ALERT_ERROR   2
#define ALERT_WARNING 3
#define ALERT_INFO    4

// --- FUNGSI DASAR LAYAR ---
void ui_clearScreen(void);
void ui_pause(void);
void ui_printLine(char symbol);
void ui_printCenter(const char* text, const char* color);

// --- KOMPONEN KOTAK & HEADER ---
void ui_printHeader(const char* title, const char* subtitle);
void ui_printBox(const char* title, const char* content[], int lineCount, const char* borderColor);
void ui_showAlert(const char* message, int alertType);

// --- KOMPONEN TABEL DINAMIS ---
// Mencetak garis pemisah tabel berdasarkan array lebar tiap kolom
void ui_printTableLine(const int colWidths[], int colCount, char symbol);
// Mencetak 1 baris isi tabel (untuk header maupun baris data)
void ui_printTableRow(const char* cells[], const int colWidths[], int colCount, const char* textColor);

// --- KOMPONEN BANTUAN INPUT & TEKS ---
// Memotong teks yang terlalu panjang agar tidak merusak garis tabel (menambahkan "...")
void ui_truncateText(const char* source, char* dest, int maxWidth);
// Menampilkan prompt input standar yang rapi
void ui_printPrompt(const char* promptText);

#endif // UI_H