// ULM layout (Stages 1-7): verifies default gUlm==1, SND/MOD/FX/SEQ (ROLL/DRUM/CLIP/KEYS/MIX),
// musical workflow (A-hold preview, Scale Fold, X2 loop doubler, bar-quantised clips), and Old-2DS render speed.
#include <time.h>
#include "syrup_host.c"
#include "harness.h"

static void SCRIPT(int fr) {
	static int len0 = 0;
	HD = 0; TOUCH = 0; gFxCore2 = 0;
	if (fr == 2) {
		gUlm = 1; gPageWant = 1;
	}
	if (fr == 6) {
		// Stage 1+2: SND + A-hold preview
		if (!ulmOn() || ulmSec() != 0) fail("ulm: SND not active on page 1");
		u32 kd = KEY_A, kh = KEY_A; int td = 0;
		ulmPreviewTick(48, 0, &kd, kh, &td);
		if (!gUlHoldPreview || gHeldN <= 0) fail("ulm: A hold preview failed");
		kd = 0; kh = 0; ulmPreviewTick(48, 0, &kd, kh, &td);
		if (gUlHoldPreview || gHeldN != 0) fail("ulm: A release preview failed");
		// Stage 3: SEQ > ROLL
		gPageWant = 7; gPatView = 0; gSeqPart = 0; gUlSeqTab = 0; gUlRollPg = 0;
	}
	if (fr == 10) {
		if (!ulmOn() || ulmSec() != 3 || ulmTab() != 0) fail("ulm: ROLL not active");
		gUlCurS = 1; gUlCurN = 64; gUlTool = 0; gUlLastLen = 2; gUlLastVel = 210;
		ulmRollApplyTool(0);
		if (gSeq[1].n != 1 || gSeq[1].note[0] != 64 || gSeq[1].len[0] != 2) fail("ulm: ROLL DRAW failed");
		gUlTool = 2; ulmRollApplyTool(0);
		if (gSeq[1].len[0] != 1 || gSeq[2].n < 1) fail("ulm: ROLL SLICE failed");
		gUlSelMask = (1ULL << 0) | (1ULL << 1);
		ulmRollSlApply(0, 3, 1.0f, 1); ulmRollSlApply(0, 4, 0.75f, 0);
		if (gStepPan[gPatCur][0] != 100 || gSeq[1].cut != 50) fail("ulm: ROLL PAN/MODX batch edit failed");
		gUlSelMask = 0; gUlRollPg = 1; len0 = gSeqLen;
		ulmTouch(UL_X0 + 10, 56, 1, 0); ulmTouch(0, 0, 0, 1);   // FOLD
		ulmTouch(UL_X0 + 98, 56, 1, 0); ulmTouch(0, 0, 0, 1);   // X2
		if (!gUlFold || gSeqLen != len0 * 2) fail("ulm: ROLL FOLD/X2 failed");
		// Stage 4: SEQ > CLIP
		gUlSeqTab = 2;
	}
	if (fr == 14) {
		if (!ulmOn() || ulmTab() != 2) fail("ulm: CLIP not active");
		ulmTouch(UL_X0 + 8 * 30 + 16, 43 + 16, 1, 0);   // Launch Scene 1
	}
	if (fr == 18) {
		if (!gSeqPlaying) fail("ulm: CLIP Scene 1 did not start transport");
		ulmTouch(UL_X0 + 15, 43 + 33 + 15, 1, 0);       // Queue SYNTH P2
		ulmTouch(UL_X0 + 3 * 30 + 15, 178 + 10, 1, 0);  // Queue DRUMS STOP
		if (gUlClipQ[0] != 1 || gUlClipQ[3] != -1) fail("ulm: CLIP queue failed");
		gSeqClock = 15; seqAdvance();
		if (gPatCur != 1 || !gPartMute[3]) fail("ulm: CLIP bar-quantised launch failed");
		transportToggle();
		// Stage 5: DRUM, KEYS, MIX
		gPageWant = 11; gUlSeqTab = 1;
	}
	if (fr == 22) {
		if (!ulmOn() || ulmTab() != 1) fail("ulm: DRUM not active");
		int was = drumCellOn(0, 3);
		ulmTouch(UL_X0 + 42 + 3 * 14 + 4, 47 + 6, 1, 0); ulmTouch(0, 0, 0, 1);
		if (drumCellOn(0, 3) == was) fail("ulm: DRUM tap failed");
		gPageWant = 6; gUlSeqTab = 3;
	}
	if (fr >= 26 && fr <= 28) {
		if (fr == 26 && (!ulmOn() || ulmSec() != 4)) fail("ulm: KEYS not active");
		TOUCH = 1; TX = UL_X0 + 16; TY = 195;
	}
	if (fr == 28) {
		if (gUlKeyNote < 48 || gHeldN <= 0) fail("ulm: KEYS touch failed");
		gMixOn = 1; gPageWant = 7; gUlSeqTab = 4;
	}
	if (fr == 32) {
		if (!ulmOn() || ulmTab() != 4) fail("ulm: MIX not active");
		ulmTouch(UL_X0 + 27, 100, 1, 0); ulmTouch(0, 0, 0, 1);
		if (gPartLvl[0] < 0.35f || gPartLvl[0] > 0.65f) fail("ulm: MIX fader failed");
		// Stage 6: MOD
		gMixOn = 0; gPageWant = 5; gUlModTab = 0;
	}
	if (fr == 36) {
		if (!ulmOn() || ulmSec() != 1) fail("ulm: MOD not active");
		gUlModTab = 2; ulmTouch(UL_X0 + 34, 90, 1, 0); ulmTouch(0, 0, 0, 1);
		if (gMod[0].amt <= 0.4f) fail("ulm: MOD MATRIX failed");
		gUlModTab = 3; ulmTouch(UL_X0 + 34, 100, 1, 0); ulmTouch(0, 0, 0, 1);
		if (gMacro[0] <= 0.5f) fail("ulm: MOD MACRO failed");
		gUlModTab = 4; ulmTouch(UL_X0 + 10, 180, 1, 0); ulmTouch(UL_X0 + 130, 80, 0, 0); ulmTouch(0, 0, 0, 1);
		if (!gMotOn[0]) fail("ulm: MOD MOTION failed");
		// Stage 7: Old-2DS render speed check across all ULM views (100 frames)
		struct timespec t0, t1;
		clock_gettime(CLOCK_MONOTONIC, &t0);
		for (int i = 0; i < 100; i++) {
			int m = i % 8;
			gMixOn = (m == 6);
			gCurPage = m == 0 ? 1 : m == 1 ? 5 : m == 2 ? 10 : m == 3 ? 7 : m == 4 ? 11 : m == 5 ? 7 : m == 6 ? 7 : 6;
			gUlSeqTab = m == 3 ? 0 : m == 4 ? 1 : m == 5 ? 2 : m == 6 ? 4 : 3;
			gUlModTab = i % 5;
			drawUlmTop();
			drawUlm();
		}
		clock_gettime(CLOCK_MONOTONIC, &t1);
		double ms = ((t1.tv_sec - t0.tv_sec) * 1000.0 + (t1.tv_nsec - t0.tv_nsec) / 1e6) / 100.0;
		printf("ulm: all 7 stages ok, avg dual-screen draw %.3f ms/frame (host)\n", ms);
		if (ms > 5.0) fail("ulm: dual-screen render too slow (%.2f ms)", ms);
	}
}

int main(void) {
	if (gUlm != 1) fail("ulm: default gUlm should be 1, got %d", gUlm);
	remove("sd/settings.bin"); remove("sd/seq.bin"); remove("sd/last.bin"); remove("sd/mydrums.bin");
	loadFont(); FRMAX = 40; app_main();
	return gFails ? 1 : 0;
}
