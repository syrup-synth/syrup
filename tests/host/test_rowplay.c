// DRUM ROWS, from Butter: paint hits with a velocity ramp (drag up = rising), each row's PLAY ORDER and SWING, DICE,
// SIDECHAIN KEYS (which rows duck the synth under PUMP RATE KICK), PUMP REL, and the one-knob DJ FILTER
#include "syrup_host.c"
#include "harness.h"
static int done = 0, a0, b0; static double gLow0; static u8 gSnap[3][DSTEP];
static double goe(int a, int b, double hz) {   // a tone's level in OUT (Goertzel, left channel)
	if (b > ON) b = ON; double w = 2 * M_PI * hz / 32728, c = 2 * cos(w), s1 = 0, s2 = 0; int n = b - a; if (n <= 0) return 0;
	for (int i = a; i < b; i++) { double s0 = OUT[2 * i] + c * s1 - s2; s2 = s1; s1 = s0; }
	return sqrt(s1 * s1 + s2 * s2 - c * s1 * s2) / n;
}
static void SCRIPT(int fr) {
	HD = 0; TOUCH = 0;
	float cw = (320 - DG_LX - 2) / 16.0f;
	if (fr == 5) gPageWant = 11;
	if (fr == 10) { myDrumLoad(); memset(gMyDrum, 0, sizeof(gMyDrum)); memset(gDrumX, 0, sizeof(gDrumX)); gKickPat = MINE_IDX[0]; gSnarePat = MINE_IDX[1]; gHatPat = MINE_IDX[2]; gDrums = 1; drumsChanged(); }
	// PAINT: press the HAT's empty step 1, then drag right and upward: the hits rise
	if (fr >= 14 && fr <= 22) { int k = fr - 14; TOUCH = 1; TX = DG_LX + (int)(k * cw) + 4; TY = DG_TOP + 2 * DG_RH + 8 - k * 6; }
	if (fr == 25) { u8* v = gMyDrum[2]; printf("rowplay: painted"); for (int i = 0; i < 9; i++) printf(" %d", v[i]); printf("\n");
		int on = 0; for (int i = 0; i < 9; i++) on += v[i] > 0; if (on < 8) fail("PAINT: a drag along the row should put hits on (%d)", on);
		if (!(v[8] > v[1] + 60) || v[8] < 200) fail("PAINT: dragging upward should ramp the velocity up (%d -> %d)", v[1], v[8]);
		if (gDrFill) fail("PAINT: leaving the grid upward shouldn't press FILL"); gDrFill = 0; }
	// PLAY ORDER
	if (fr == 27) { int c, e[6];
		gDrDir[5] = 1; e[0] = drumDirIdx(5, 0, 16, &c); e[1] = drumDirIdx(5, 1, 16, &c);
		gDrDir[5] = 2; e[2] = drumDirIdx(5, 15, 16, &c); e[3] = drumDirIdx(5, 16, 16, &c);
		gDrDir[5] = 4; e[4] = drumDirIdx(5, 2, 16, &c); e[5] = drumDirIdx(5, 3, 16, &c); gDrDir[5] = 0;
		printf("rowplay: REV %d %d  PING %d %d  STUT %d %d\n", e[0], e[1], e[2], e[3], e[4], e[5]);
		if (e[0] != 15 || e[1] != 14 || e[2] != 15 || e[3] != 14 || e[4] != 1 || e[5] != 1) fail("PLAY ORDER: the steps are wrong"); }
	// the SOUND editor's new row: ORDR list, SWG, DICE, SC
	if (fr == 29 || fr == 30) { TOUCH = 1; TX = 290; TY = DG_Y + 5; }   // EDIT
	if (fr == 33 || fr == 34) { TOUCH = 1; TX = 10; TY = DG_TOP + 1 * DG_RH + 4; }   // SNARE's name: its SOUND
	if (fr == 37) { if (gDgEd != 2 || gDgEdR != 1) fail("SOUND editor should open on the SNARE (%d %d)", gDgEd, gDgEdR); shotBot("shots/drum_sound_order.ppm"); TOUCH = 1; TX = 90; TY = DR_Y + 46; }
	if (fr == 39) { if (!gLs || gLsN != NDDIR) fail("ORDR: a tap should open the PLAY ORDER list (%d %d)", gLs, gLsN); int c = lsCols(), w = 312 / c; TOUCH = 1; TX = 4 + 1 * w + w / 2; TY = LS_Y + 8; }   // REVERSE
	if (fr == 41) { if (gLs || gDrDir[1] != 1) fail("ORDR: picking REVERSE should set it (%d %d)", gLs, gDrDir[1]); TOUCH = 1; TX = 210; TY = DR_Y + 46; }
	if (fr == 43) { if (gDrSwg[1] != 1) fail("SWG: a tap should step the row's swing (%d)", gDrSwg[1]); TOUCH = 1; TX = 300; TY = DR_Y + 46; }
	if (fr == 45) { if (!(gScKey & 2)) fail("SC: a tap should make the SNARE a sidechain key (%x)", gScKey); gMyDrum[1][4] = gMyDrum[1][12] = 200; TOUCH = 1; TX = 260; TY = DR_Y + 46; }
	if (fr == 47) { int n = 0; for (int i = 0; i < 16; i++) n += gMyDrum[1][i] > 0; if (n != 2) fail("DICE: as many hits as the row had (%d)", n); shotBot("shots/drum_sound_order2.ppm");
		gDgEd = 0; gDgEditMode = 0; myDrumSave(); }
	if (fr == 48) { u8 d = gDrDir[1], w = gDrSwg[1]; u16 k = gScKey; gDrDir[1] = 0; gDrSwg[1] = 0; gScKey = 1; gMyDrumLoaded = 0; myDrumLoad();
		if (gDrDir[1] != d || gDrSwg[1] != w || gScKey != k) fail("the drums file should keep PLAY ORDER / SWING / SC (%d %d %x)", gDrDir[1], gDrSwg[1], gScKey); else printf("rowplay: saved and loaded back\n"); }
	// SIDECHAIN KEYS: the snare ducks, the kick doesn't any more
	if (fr == 50) { gScKey = 2; gKickT = 1u << 29; drumHit(0, 0.9f); a0 = gKickT == 0; drumHit(1, 0.9f); b0 = gKickT == 0;
		if (a0 || !b0) fail("SC KEYS: only the keyed rows should restart the pump (kick %d snare %d)", a0, b0); gScKey = 1; }
	// DJ FILTER: a held chord, then the knob hard left: the top goes
	if (fr == 52) { int st, ix; if (findPreset("SAW PAD", &st, &ix) || findPreset("SUPERSAW", &st, &ix)) presetLoad(st, ix); gDrums = 0; drumsChanged(); midiPush(0x90, 60, 110); midiPush(0x90, 67, 110); a0 = ON; }
	if (fr == 80) { double h = goe(a0 + SEC(0.2), ON, 3923.6), l = goe(a0 + SEC(0.2), ON, 261.6); printf("rowplay: DJ off: 262 Hz %.1f, 3.9 kHz %.2f\n", l, h); gDjFilt = -0.8f; b0 = ON;
		a0 = (int)(h * 1000); gLow0 = l; }
	if (fr == 110) { double h = goe(b0 + SEC(0.2), ON, 3923.6); printf("rowplay: DJ -0.8: 3.9 kHz %.2f\n", h); if (h * 1000 > a0 * 0.3) fail("DJ FILTER left should cut the top (%.2f vs %.2f)", h, a0 / 1000.0);
		gDjFilt = 0.8f; b0 = ON; }
	if (fr == 140) { double l = goe(b0 + SEC(0.2), ON, 261.6); printf("rowplay: DJ +0.8: 262 Hz %.1f\n", l); if (l > gLow0 * 0.6) fail("DJ FILTER right should cut the bottom (%.1f vs %.1f)", l, gLow0);   // (parts on the sound chip skip the FX chain, as with PUMP)
		gDjFilt = 0; midiPush(0x80, 60, 0); midiPush(0x80, 67, 0);
		for (int i = 0; i < 2 * ON; i++) if (OUT[i] != OUT[i]) { fail("NaN"); break; }
		gShakeAct = 1; gDgSel = 1; memset(gMyDrum[1], 0, DSTEP); gDrums = 1; drumsChanged(); gLiveRec = 1; if (!gSeqPlaying) transportToggle(); }
	// SHAKE: HIT + REC puts the picked row's hit in while it records; MUTATE changes the beat
	if (fr >= 150 && fr <= 153) TILTX = (fr & 1) ? 1 : -1;
	if (fr == 154) TILTX = 0;
	if (fr == 160) { int n = 0; for (int i = 0; i < 16; i++) n += gMyDrum[1][i] > 0; printf("rowplay: SHAKE recorded %d snare hit(s)\n", n); if (n < 1) fail("SHAKE: a shake while recording should put a snare hit in");
		transportToggle(); gLiveRec = 0; gShakeAct = 2; gDrMutAmt = 1; memcpy(gSnap, gMyDrum, sizeof(gSnap)); }
	if (fr >= 166 && fr <= 169) TILTX = (fr & 1) ? 1 : -1;
	if (fr == 170) TILTX = 0;
	if (fr == 176) { int d = memcmp(gSnap, gMyDrum, sizeof(gSnap)); printf("rowplay: SHAKE MUTATE %s\n", d ? "changed the beat" : "did nothing"); if (!d) fail("SHAKE MUTATE: a shake should mutate the beat"); gShakeAct = 0; done = 1; }
}
int main(void) { mkdir("sd", 0777); mkdir("shots", 0777); loadFont(); FRMAX = 180; app_main(); if (!done) fail("didn't run"); printf("rowplay: PAINT, PLAY ORDER, SWING, DICE, SC KEYS, DJ FILTER\n"); return gFails ? 1 : 0; }
