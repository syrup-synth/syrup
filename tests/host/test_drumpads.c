// DRUM PADS (the PADS page's other face): kit pads (top = loud), 16 LEVELS (velocity / tune), REC onto the grid,
// NOTE REPEAT while held, and PERFORM: STUTTER keeps the drums on one slice, SLOW bends the tempo, MARK / REVERT, DJ FILTER
#include "syrup_host.c"
#include "harness.h"
static int done = 0, h0, h1, idx0, idxSame, bpm0; static u8 keep[3][DSTEP];
static void padXY(int p, int top, int* x, int* y) { int H = 240 - DPP_Y - 2; *x = 2 + (p % 5) * 63 + 30; *y = DPP_Y + (p / 5) * (H / 2) + (top ? 6 : H / 2 - 10); }
static void levXY(int k, int* x, int* y) { int H = 240 - DPP_Y - 2; *x = 2 + (k % 4) * 79 + 38; *y = DPP_Y + (3 - k / 4) * (H / 4) + H / 8; }
static void perfXY(int k, int* x, int* y) { int H = 240 - DPP_Y - 2, rh = H / 3; *x = 2 + (k % 4) * 79 + 38; *y = DPP_Y + (k / 4) * rh + rh / 2; }
static void SCRIPT(int fr) {
	HD = 0; TOUCH = 0; int x, y;
	if (fr == 4) { TOUCH = 1; TX = 260; TY = 10; }   // the PADS tab
	if (fr == 8) { myDrumLoad(); memset(gMyDrum, 0, sizeof(gMyDrum)); memset(gDrumX, 0, sizeof(gDrumX)); gKickPat = MINE_IDX[0]; gSnarePat = MINE_IDX[1]; gHatPat = MINE_IDX[2]; gDrums = 1; drumsChanged(); }
	if (fr == 11) shotBot("shots/pads_chords.ppm");
	if (fr == 12) { TOUCH = 1; TX = 270; TY = STRUM_Y + 8; }   // DRUM PADS
	if (fr == 16) { if (!gPadDrum) fail("DRUM PADS: the button should switch the page"); shotBot("shots/drum_pads.ppm"); h0 = gDrumHitN[1]; }
	if (fr == 18) { padXY(1, 1, &x, &y); TOUCH = 1; TX = x; TY = y; }   // SNARE, near the top
	if (fr == 22) { if (gDrumHitN[1] <= h0) fail("DRUM PADS: a tap on SNARE should play it"); TOUCH = 1; TX = 80; TY = DPT_Y + 6; }   // LEVELS: VEL
	if (fr == 25) { if (gPadLev != 1 || gPadLevDrum != 1) fail("16 LEVELS should be on, for the SNARE (%d %d)", gPadLev, gPadLevDrum); shotBot("shots/drum_pads_lev.ppm"); TOUCH = 1; TX = 80; TY = DPT_Y + 6; }   // LEVELS: TUNE
	if (fr == 28) { gLiveRec = 1; if (!gSeqPlaying) transportToggle(); }
	if (fr == 40) { levXY(15, &x, &y); TOUCH = 1; TX = x; TY = y; }   // the top right: +7
	if (fr == 44) { int any = -99; for (int i = 0; i < 16; i++) if (gMyDrum[1][i]) any = gDrTn[1][i]; printf("drumpads: recorded snare tune %d\n", any); if (any != 7) fail("16 LEVELS TUNE + REC: the snare hit should be recorded at +7 (%d)", any);
		TOUCH = 1; TX = 80; TY = DPT_Y + 6; gLiveRec = 0; }   // LEVELS off
	if (fr == 46) { TOUCH = 1; TX = 160; TY = DPT_Y + 6; }   // REPEAT 1/8
	if (fr == 48) { TOUCH = 1; TX = 160; TY = DPT_Y + 6; }   // 1/16
	if (fr == 50) { if (gNrRate != 2) fail("REPEAT should be 1/16 (%d)", gNrRate); h0 = gDrumHitN[0]; }
	if (fr >= 52 && fr < 112) { padXY(0, 1, &x, &y); TOUCH = 1; TX = x; TY = y; }   // hold the KICK 1 s
	if (fr == 114) { int n = gDrumHitN[0] - h0; printf("drumpads: NOTE REPEAT 1/16 at %d BPM, 1 s: %d kicks\n", gBPM, n); if (n < gBPM * 4 / 60 - 2 || n > gBPM * 4 / 60 + 3) fail("NOTE REPEAT: about %d kicks expected (%d)", gBPM * 4 / 60, n);
		TOUCH = 1; TX = 160; TY = DPT_Y + 6; }   // REPEAT 1/32
	if (fr == 116) { TOUCH = 1; TX = 160; TY = DPT_Y + 6; }   // OFF
	if (fr == 118) { TOUCH = 1; TX = 230; TY = DPT_Y + 6; }   // PERFORM
	if (fr == 121) { if (!gPadPerf) fail("PERFORM should open"); shotBot("shots/drum_pads_perf.ppm"); for (int i = 0; i < 16; i++) gMyDrum[2][i] = 200; gDrumSaveDue = 1; }
	if (fr >= 124 && fr < 170) { perfXY(2, &x, &y); TOUCH = 1; TX = x; TY = y; }   // STUT 1/16, held
	if (fr == 130) { idx0 = gDrIdx[2]; h1 = gDrumHitN[2]; idxSame = 1; }
	if (fr > 130 && fr < 170 && gDrIdx[2] != idx0) idxSame = 0;
	if (fr == 170) { int n = gDrumHitN[2] - h1; printf("drumpads: STUTTER 1/16: hat on step %d %s, %d hits\n", idx0, idxSame ? "the whole time" : "moved", n); if (!idxSame || n < 3) fail("STUTTER: the hats should repeat one step (%d, %d hits)", idxSame, n); }
	if (fr == 174) { if (gStut) fail("STUTTER should stop when let go"); bpm0 = gBPM; }
	if (fr >= 176 && fr < 236) { perfXY(5, &x, &y); TOUCH = 1; TX = x; TY = y; }   // SLOW, 1 s
	if (fr == 235) { printf("drumpads: SLOW %d > %d BPM\n", bpm0, gBPM); if (gBPM >= bpm0) fail("SLOW should bend the tempo down"); }
	if (fr == 240) { if (gBPM != bpm0) fail("SLOW: let go, the tempo comes back (%d %d)", gBPM, bpm0); perfXY(7, &x, &y); TOUCH = 1; TX = x; TY = y; }   // MARK
	if (fr == 243) { memcpy(keep, gMyDrum, sizeof(keep)); memset(gMyDrum[2], 0, DSTEP); perfXY(8, &x, &y); TOUCH = 1; TX = x; TY = y; }   // change it, REVERT
	if (fr == 246) { if (memcmp(keep, gMyDrum, sizeof(keep))) fail("REVERT should bring the marked beat back"); }
	if (fr >= 248 && fr < 252) { int H = 240 - DPP_Y - 2; TOUCH = 1; TX = 120 - (fr - 248) * 10; TY = DPP_Y + 2 * (H / 3) + 20; }   // DJ FILTER to the left
	if (fr == 254) { printf("drumpads: DJ FILTER %.2f\n", gDjFilt); if (gDjFilt >= -0.3f) fail("DJ FILTER: dragged left should go low-pass (%.2f)", gDjFilt); shotBot("shots/drum_pads_perf2.ppm"); gDjFilt = 0; transportToggle(); done = 1; }
}
int main(void) { mkdir("sd", 0777); mkdir("shots", 0777); loadFont(); FRMAX = 258; app_main(); if (!done) fail("didn't run"); printf("drumpads: PADS, LEVELS, REC, REPEAT, STUTTER, SLOW, MARK, DJ\n"); return gFails ? 1 : 0; }
