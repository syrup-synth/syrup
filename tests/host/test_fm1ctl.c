// SYRUP LINK, two-way: an FM-1's knobs turn what's on screen (banks of four), its buttons play / record / step the view,
// MY KNOBS hold settings you assign from any page, and the state Syrup sends back says it all
#include "syrup_host.c"
#include "harness.h"
static int done = 0; static float c0, w0;
static int stS(const u8* b, int* i, char* o) { int L = b[(*i)++]; memcpy(o, b + *i, L); o[L] = 0; *i += L; return L; }
static void dumpState(char kn[4][24], char kv[4][24], int* nk, int* fl, int* bank, int* banks, char* title, char* sub, char* patch, char* pick) {
	const u8* b = gLkSt[gLkStI]; char ch[24]; int i = 5; *fl = b[i++]; *bank = b[i++]; *banks = b[i++]; i += 2; *nk = b[i++];
	stS(b, &i, title); stS(b, &i, sub); stS(b, &i, patch); stS(b, &i, ch); stS(b, &i, pick);
	for (int k = 0; k < *nk; k++) { stS(b, &i, kn[k]); stS(b, &i, kv[k]); i += 2; }
}
static void SCRIPT(int fr) {
	HD = 0; TOUCH = 0;
	char kn[4][24], kv[4][24], ti[24], su[24], pa[24], pk[24]; int nk, fl, bk, bks;
	if (fr == 3) { gPageWant = 4; }   // FILT+ENV (list view in CLASSIC)
	if (fr == 6) { lkOpIn(1, 1, 0); }
	if (fr == 9) { if (memcmp(gLkSt[gLkStI], "SYST", 4)) { fail("LINK: no state built"); return; }
		dumpState(kn, kv, &nk, &fl, &bk, &bks, ti, su, pa, pk);
		printf("fm1ctl: %s / %s  patch %s  bank %d/%d  picks %s\n", ti, su, pa, bk + 1, bks, pk);
		for (int k = 0; k < nk; k++) printf("   K%d %-12s %s\n", k + 1, kn[k], kv[k]);
		if (nk != 4) fail("LINK: four knobs expected (%d)", nk);
		c0 = *(int*)pnlFind("FILTER", 4)->p; }
	if (fr == 10) lkOpIn(2, 0, 3);   // K1 three steps up
	if (fr == 16) { float c1 = *(int*)pnlFind("FILTER", 4)->p; printf("fm1ctl: K1 (FILTER, a choice) %.0f > %.0f\n", c0, c1); if (c1 == c0) fail("LINK: K1 should step FILTER"); }
	if (fr == 17) lkOpIn(3, 0, 1);   // next bank
	if (fr == 20) { dumpState(kn, kv, &nk, &fl, &bk, &bks, ti, su, pa, pk); if (bk != 1) fail("LINK: BANK + should go to bank 2 (%d)", bk); else printf("fm1ctl: bank 2 starts at %s\n", kn[0]);
		for (int i = 0; i < bks - bk; i++) lkOpIn(3, 0, 1); }   // past the last bank: FILT's next sub-page (ENV 1)
	if (fr == 23 && 0) {}
	if (fr == 23) { dumpState(kn, kv, &nk, &fl, &bk, &bks, ti, su, pa, pk); printf("fm1ctl: banks on past FILTER: %s / %s, K1 %s\n", ti, su, kn[0]);
		if (strcmp(su, "ENV 1")) fail("LINK: BANK past FILTER's last should reach ENV 1 (%s)", su); gPnlSub[1] = 0; }
	if (fr == 24) lkOpIn(6, 0, 0);   // PLAY
	if (fr == 26) { if (!gSeqPlaying) fail("LINK: PLAY should start the sequencer"); lkOpIn(6, 0, 0); }
	if (fr == 28) { if (gSeqPlaying) fail("LINK: PLAY again should stop it"); lkOpIn(4, 0, 1); }   // VIEW + (as R)
	if (fr == 31) { if (gCurPage == 4) fail("LINK: VIEW + should move on from FILT+ENV (%d)", gCurPage); else printf("fm1ctl: VIEW + went to page %d\n", gCurPage); }
	// MY KNOBS: pick FILT+ENV's first setting, assign it to K1, then turn it from another page
	if (fr == 32) { gPageWant = 4; }
	if (fr == 34) { lkOpIn(12, 0, 1); lkOpIn(11, 0, 0); }   // MY KNOBS on, K1 = what's picked
	if (fr == 37) { dumpState(kn, kv, &nk, &fl, &bk, &bks, ti, su, pa, pk); printf("fm1ctl: %s, K1 = %s (%s)\n", ti, kn[0], kv[0]);
		if (!(fl & 8) || strcmp(kn[0], PAGES[4][0].name)) fail("LINK: MY KNOBS K1 should be %s (%s, flags %d)", PAGES[4][0].name, kn[0], fl);
		gPageWant = 1; c0 = *(int*)PAGES[4][0].p; }
	if (fr == 40) lkOpIn(2, 0, 1);
	if (fr == 45) { float c1 = *(int*)PAGES[4][0].p; printf("fm1ctl: MY KNOBS K1 from OSC A: %s %.0f > %.0f\n", PAGES[4][0].name, c0, c1); if (c1 == c0) fail("LINK: MY KNOBS K1 should turn %s from OSC A (%.0f > %.0f)", PAGES[4][0].name, c0, c1);
		FILE* f = fopen("sd/linkknobs.txt", "r"); if (!f) fail("LINK: MY KNOBS should be saved"); else fclose(f);
		lkOpIn(12, 0, 0); gMixOn = 1; w0 = gPartLvl[0]; }
	if (fr == 48) { lkOpIn(2, 0, -5); }
	if (fr == 56) { dumpState(kn, kv, &nk, &fl, &bk, &bks, ti, su, pa, pk); printf("fm1ctl: %s  K1 %s %s (%.2f > %.2f)\n", ti, kn[0], kv[0], w0, gPartLvl[0]);
		if (strcmp(ti, "MIX") || gPartLvl[0] >= w0) fail("LINK: on MIX K1 should pull SYN down (%s %.2f)", ti, gPartLvl[0]);
		gMixOn = 0; done = 1; }
}
int main(void) { mkdir("sd", 0777); remove("sd/linkknobs.txt"); loadFont(); FRMAX = 60; app_main(); if (!done) fail("LINK: didn't finish"); printf("fm1ctl: knobs, banks, buttons, MY KNOBS, mixer\n"); return gFails ? 1 : 0; }
