// PANEL: OSC / FILT / FX show their settings as sliders over a small keyboard. A drag sets a slider (through the same path
// as the D-pad), a choice opens a list, the sub-pages switch, the small keys play
#include "syrup_host.c"
#include "harness.h"
static int done = 0; static float lv0;
#define CHIP(i) do { TOUCH = 1; TX = (i) * 320 / 8 + 20; TY = 8; } while (0)
static int fx(int i, int n) { int cx, t, b, w; pnlGeom(n, i, &cx, &t, &b, &w); return cx; }
static int fyB(int i, int n) { int cx, t, b, w; pnlGeom(n, i, &cx, &t, &b, &w); return b; }
static int fyT(int i, int n) { int cx, t, b, w; pnlGeom(n, i, &cx, &t, &b, &w); return t; }
static void SCRIPT(int fr) {
	HD = 0; TOUCH = 0;
	if (fr == 3) gPageWant = 0;   // (from PATCH: a tap on OSC while on OSC opens its list)
	if (fr == 5) CHIP(0);
	if (fr == 9) { if (!gPnl || gCurPage != 1) fail("PANEL: OSC should show the sliders (%d %d)", gPnl, gCurPage); shotBot("shots/pnl_osc.ppm"); shotTop("shots/pnl_osc_top.ppm"); lv0 = gOsc[0].level; }
	if (fr >= 10 && fr < 16) { TOUCH = 1; TX = fx(2, 12); TY = fyB(2, 12) - 2 - (fr - 10) * 2; }   // LEVEL (of 12 sliders): drag from the bottom up a bit
	if (fr == 18) { if (gOsc[0].level > 0.4f || gOsc[0].level == lv0) fail("PANEL: dragging LEVEL low should set it (%.2f)", gOsc[0].level); }
	if (fr == 20) { TOUCH = 1; TX = 8 + 308 / 3 + 40; TY = PNL_CH_Y + 6; }   // TABLE: a tap opens the list
	if (fr == 22) { if (!gLs || gLsN < 2) fail("PANEL: a tap on TABLE should open its list (%d %d)", gLs, gLsN); shotBot("shots/list_table.ppm");
		int c = lsCols(), w = 312 / c, k = (gLsCur + 1) % gLsN - gLsTop; TOUCH = 1; TX = 4 + (k % c) * w + w / 2; TY = LS_Y + (k / c) * LS_RH + 8; }
	if (fr == 19) lv0 = gOsc[0].table;
	if (fr == 24) { if (gLs || gOsc[0].table == (int)lv0) fail("PANEL: picking from the list should set TABLE (%d %d)", gLs, gOsc[0].table); }
	if (fr == 26) { TOUCH = 1; TX = 4 + 312 * 2 / 3 + 30; TY = PNL_SUB_Y + 6; }   // SUB+NOISE
	if (fr == 30) { if (gCurPage != 3) fail("PANEL: SUB+NOISE should be page 3 (%d)", gCurPage); shotBot("shots/pnl_sub.ppm"); }
	if (fr >= 32 && fr <= 35) { TOUCH = 1; TX = 100; TY = 236; }   // a small key, held
	if (fr == 34) { int any = 0; for (int i = 0; i < NVS; i++) if (gV[i].active && gV[i].stage != 4) any = 1; if (!any) fail("PANEL: the small keys should play"); }
	if (fr == 40) CHIP(1);
	if (fr == 44) { if (gCurPage != 4 || !gPnl) fail("PANEL: FILT"); shotBot("shots/pnl_filt.ppm"); shotTop("shots/pnl_filt_top.ppm"); }
	if (fr == 46) { TOUCH = 1; TX = 4 + 312 / 4 + 30; TY = PNL_SUB_Y + 6; }   // ENV 1
	if (fr >= 50 && fr < 54) { TOUCH = 1; TX = 72; TY = 91 - (fr - 50) * 15; }   // the envelope picture: the SUSTAIN point dragged to the top
	if (fr == 56) { if (gEnv1.s < 0.95f) fail("PANEL: ENV1 SUS to the top (%.2f)", gEnv1.s); shotBot("shots/pnl_env1.ppm"); }
	if (fr == 58) CHIP(4);
	if (fr == 62) { if (gCurPage != 10 || !gPnl) fail("PANEL: FX (%d)", gCurPage); shotBot("shots/pnl_fx.ppm"); shotTop("shots/pnl_fx_top.ppm"); }
	// FX: the sub-tabs are the chain - drag LOFI (first) to the end
	if (fr == 64) { u8 o[5] = {0, 1, 2, 3, 4}; fxOrderSet(o); }
	if (fr >= 66 && fr < 72) { TOUCH = 1; TX = 20 + (fr - 66) * 56; TY = PNL_SUB_Y + 6; }
	if (fr == 74) { if (gFxOrder[4] != 0 || gFxOrder[0] != 1) fail("FX CHAIN: LOFI dragged to the end (%d %d %d %d %d)", gFxOrder[0], gFxOrder[1], gFxOrder[2], gFxOrder[3], gFxOrder[4]); }
	// the keys' row: OCT+ moves the small keys up, LTCH holds
	if (fr == 76) { TOUCH = 1; TX = 2 + 45 + 10; TY = PNL_KR_Y + 6; }
	// MIX: the strips; drag CHORD's level down, its FX send to 0, solo BASS
	if (fr == 80) CHIP(7);
	if (fr == 84) { if (!gMixOn) fail("MIX: the chip should open the mixer"); }
	if (fr >= 86 && fr < 90) { TOUCH = 1; TX = 320 / 10 + 14; TY = MXV_T + 10 + (fr - 86) * 60; }   // CHORD's level: dragged down (faders move by the drag)
	if (fr == 91) { TOUCH = 1; TX = 150; TY = 30; }   // FX SEND
	if (fr >= 93 && fr < 96) { TOUCH = 1; TX = 106 + 50; TY = MXV_T + (fr - 93) * 90; }   // CHORD's send: dragged to 0
	if (fr == 97) { TOUCH = 1; TX = 40; TY = 30; }   // LEVELS
	if (fr == 99) { TOUCH = 1; TX = 2 * (320 / 10) + 24; TY = MXV_BY + 6; }   // BASS: S
	if (fr == 102) { if (gPartLvl[1] > 0.3f) fail("MIX: CHORD's level should be low (%.2f)", gPartLvl[1]); if (gPartSend[1] > 0.1f) fail("MIX: CHORD's FX send ~0 (%.2f)", gPartSend[1]); if (!gPartSolo[2]) fail("MIX: BASS solo");
		if (partGain(1) != 0 || partGain(2) <= 0) fail("MIX: with BASS soloed, CHORD is silent"); shotBot("shots/mix.ppm"); }
	if (fr == 104) { gPartSolo[2] = 0; gPartLvl[1] = 1; gPartSend[1] = 1; gMixOn = 0; gPageWant = 1; gPnl = 1; gOsc[0].oct = 0; }
	// OCTAVE: a tap at the bottom of its bar doesn't drop it; dragging up 30 px is +2
	if (fr == 108) { TOUCH = 1; TX = fx(3, 12); TY = fyB(3, 12) - 2; }
	if (fr == 111) { if (gOsc[0].oct != 0) fail("OCTAVE: a tap should not jump it (%d)", gOsc[0].oct); }
	if (fr >= 112 && fr < 120) { TOUCH = 1; TX = fx(3, 12); TY = fyB(3, 12) - 4 - (fr - 112) * 5; }   // from y0 = PNL_TB - 10 up 35 px
	if (fr == 123) { if (gOsc[0].oct < 2) fail("OCTAVE: a drag up should step it up (%d)", gOsc[0].oct); gOsc[0].oct = 0; done = 1; }
}
int main(void) { mkdir("sd", 0777); mkdir("shots", 0777); loadFont(); FRMAX = 126; app_main(); if (!done) fail("didn't run"); printf("panel: sliders, choices, sub-pages, small keys\n"); return gFails ? 1 : 0; }
