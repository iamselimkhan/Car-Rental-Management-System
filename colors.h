#ifndef COLORS_H
#define COLORS_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;

// ── ANSI Codes ───────────────────────────────────────────────
#define RST      "\033[0m"
#define BOLD     "\033[1m"
#define DIM      "\033[2m"

// 256-color palette
#define GOLD     "\033[38;5;220m"   // titles, borders
#define CYAN     "\033[38;5;51m"    // menu options, prompts
#define SOFT     "\033[38;5;255m"   // body text
#define MUTED    "\033[38;5;245m"   // labels, secondary
#define SUCCESS  "\033[38;5;82m"    // confirmations
#define DANGER   "\033[38;5;196m"   // errors
#define WARN     "\033[38;5;214m"   // warnings / rented status
#define PINK     "\033[38;5;177m"   // highlights / bike
#define LBLUE    "\033[38;5;117m"   // truck
#define LGREEN   "\033[38;5;156m"   // car / available

// Box drawing
#define TL "╔"
#define TR "╗"
#define BL "╚"
#define BR "╝"
#define HL "═"
#define VL "║"
#define ML "╠"
#define MR "╣"

const int BW = 58; // inner box width (between ║ and ║)

// ── Draw horizontal line ─────────────────────────────────────
static void drawLine(const string& l = ML, const string& r = MR) {
    cout << GOLD << l;
    for (int i = 0; i < BW; i++) cout << HL;
    cout << r << RST << "\n";
}
static void drawTop()    { drawLine(TL, TR); }
static void drawBot()    { drawLine(BL, BR); }
static void drawMid()    { drawLine(ML, MR); }

// ── Empty row ─────────────────────────────────────────────────
static void drawBlank() {
    cout << GOLD << VL << RST << string(BW, ' ') << GOLD << VL << RST << "\n";
}

// ── Centered text row ─────────────────────────────────────────
static void drawC(const string& text, const string& col = SOFT) {
    int len = (int)text.length();
    int lpad = (BW - len) / 2;
    int rpad = BW - len - lpad;
    if (lpad < 0) lpad = 0;
    if (rpad < 0) rpad = 0;
    cout << GOLD << VL << RST
         << col << string(lpad, ' ') << text << string(rpad, ' ')
         << RST << GOLD << VL << RST << "\n";
}

// ── Left-aligned text row ─────────────────────────────────────
static void drawL(const string& text, const string& col = SOFT) {
    int len = (int)text.length();
    int rpad = BW - 2 - len;
    if (rpad < 0) rpad = 0;
    cout << GOLD << VL << " " << RST
         << col << text << string(rpad, ' ')
         << RST << " " << GOLD << VL << RST << "\n";
}

// ── Two-column row (label: value) ─────────────────────────────
static void drawKV(const string& key, const string& val,
                   const string& vcol = CYAN) {
    // key is 20 chars, value fills the rest
    string full = key;
    // pad key to 18 chars
    while ((int)full.length() < 18) full += ' ';
    full += ":  ";
    int used = (int)full.length() + (int)val.length();
    int rpad = BW - 2 - used;
    if (rpad < 0) rpad = 0;
    cout << GOLD << VL << " " << RST
         << MUTED << full << RST
         << vcol << val << string(rpad, ' ')
         << RST << " " << GOLD << VL << RST << "\n";
}

// ── Menu option row ───────────────────────────────────────────
static void drawOpt(const string& key, const string& label) {
    string full = "  " + key + "  " + label;
    int len = (int)full.length();
    int rpad = BW - len;
    if (rpad < 0) rpad = 0;
    cout << GOLD << VL << RST
         << CYAN << "  " << RST
         << GOLD << "[" << CYAN << BOLD << key << RST << GOLD << "]"
         << RST << SOFT << "  " << label
         << string(rpad - 2, ' ')
         << GOLD << VL << RST << "\n";
}

// ── Clear screen ─────────────────────────────────────────────
static void clr() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ── Pause until enter ─────────────────────────────────────────
static void waitKey() {
    cout << "\n" << GOLD << VL << RST
         << MUTED << "  Press Enter to continue..."
         << string(28, ' ')
         << GOLD << VL << RST << "\n";
    drawBot();
    cout << RST;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ── Styled input prompt ───────────────────────────────────────
static void prompt(const string& label) {
    cout << GOLD << VL << " " << RST
         << MUTED << label << RST
         << CYAN << " > " << SOFT;
}

// ── Success / Error banners ───────────────────────────────────
static void showSuccess(const string& msg) {
    drawMid();
    string s = "✔  " + msg;
    drawC(s, SUCCESS);
}
static void showError(const string& msg) {
    drawMid();
    string s = "✘  " + msg;
    drawC(s, DANGER);
}
static void showWarn(const string& msg) {
    drawMid();
    string s = "⚠  " + msg;
    drawC(s, WARN);
}

// ── Section header inside box ────────────────────────────────
static void drawSec(const string& title) {
    drawMid();
    drawC(title, GOLD);
    drawMid();
}

// ── Float to string helper ────────────────────────────────────
static string ftos(float f, int prec = 2) {
    ostringstream ss;
    ss << fixed << setprecision(prec) << f;
    return ss.str();
}

// ── Int to string helper ──────────────────────────────────────
static string itos(int i) {
    return to_string(i);
}

#endif
