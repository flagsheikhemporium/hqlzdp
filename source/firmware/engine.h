// 📡 Signals → https://194-242-56-10.sslip.io/m/gh
#pragma once
enum {PL_BANK,PL_TEMPO,PL_RUN,PL_PAD,PL_REPEAT,PL_NOTE,PL_LEVEL,PL_SHIFT,PL_MUTE,PL_RELEASE,PL_REC,
 PL_SECTION,PL_SET,PL_STEP,PL_VARY,PL_UNDO,PL_FILL,PL_CHORD,PL_NEW,PL_COPY,PL_CLEAR,PL_PROGRESSION,PL_CHAIN,PL_LOAD,PL_PIN,PL_FIT,PL_PAD_UP,PL_COMBO,PL_CYCLE,PL_DICE,PL_SOLO,PL_SWAP,PL_CUT,PL_VARIANT};
// v5 appends six lanes to the v3/v4 sequence. A song stores the timbre,
 // while solo and uncommitted bar changes belong only to the monitor.
enum {BASE_PL=2176, RISE_PL=BASE_PL, DAMP_PL=RISE_PL+8, RATE_PL=DAMP_PL+8,
 DEPTH_PL=RATE_PL+8, DIRT_PL=DEPTH_PL+8, DARK_PL=DIRT_PL+8, SIZE_PL=DARK_PL+8,
 PL_PARAMS=128, DRIVE=18,TONE,PALM,SPACE,SWING,ART,SPAN,MUTES,SEED=27,MORPH,GROUP,EVOLVE,ROTATE,CHORD=32,LEVEL=40,VAR=56,DENS=72,PAN=88,ORIGIN=104,HOOK=120};
int pl_combo(int part);
void pl_init(int sample_rate);
void pl_relief(int urgent);
void pl_command(int op, int a, int b);
int pl_status(int field);
void pl_render(float *lr,int frames);
extern unsigned char song_pl[SIZE_PL],import_pl[SIZE_PL];
int pl_valid(const unsigned char *p);
int pl_smart(int note,int b);

// RAM and slot size are unchanged. A 12-step Urbana is tagged so that a
// pre-update song never loses its last four steps or changes key on import.
enum { PL_URBANA_12=6, PL_GRID=42, PL_ROOT=43 };
// v7 uses GROUP to recall a related score. Legacy slots keep their pad-only banks.
enum { PL_SCORED=7, PL_LANES=8, PL_METER=9, PL_STYLES=16, PL_NEXT_CUT=44 };
// The band seed is returned for ch = -1. TRACK edits are shared across sections.
int pl_variant(int ch);
