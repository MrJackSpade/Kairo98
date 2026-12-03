// Kairo98#139: the ymfm bridge gives FM and SSG the levels np2's own generators give them
// (opngen and psggen, which Neko Project II and its forks play through), so FM stands against SSG
// as it does there and both stand against the rest of the mix (PCM86, rhythm WAVs, beep) as before.
//
// One FM channel: algorithm 7, operator 1 alone at full output, about 440 Hz. One SSG channel:
// tone A alone at full volume, about 440 Hz. Both at the default volume (64), on the YM2608 and the
// YM2203. FM is compared by its peak, SSG by its swing about its middle: ymfm's SSG never goes
// below zero, psggen's swings either side of it. Each must be within 0.1 dB of np2's.
//
// Build on the PC from Kairo98's root, with llvm-mingw (S is np21w's folder, Y ymfm's sources):
//   S=third_party/np21w; Y=third_party/ymfm/src; H=kairo98/src/main/cpp/android_host
//   I="-I$H -I$S -I$S/sdl2 -I$S/common -I$S/sound -I$Y"
//   for f in opngenc opngeng psggenc psggeng; do clang -c -O2 -fsigned-char -DNP2_SDL2 $I $S/sound/$f.c; done
//   clang++ -std=c++17 -O2 -fsigned-char $I tools/ymfm_balance_test.cpp $H/ymfm_bridge.cpp \
//     $Y/ymfm_opn.cpp $Y/ymfm_adpcm.cpp $Y/ymfm_ssg.cpp opngen*.o psggen*.o -o ymfm_balance_test
// Prints each level and exits 1 when one is off.

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>

extern "C" {
#include "compiler.h"
#include "opngen.h"
#include "psggen.h"
}
#include "ymfm_bridge.h"

// The generators bring the sound stream up to date before a register change; nothing streams here.
extern "C" void sound_sync(void) {}

namespace {

const UINT kRate = 44100;
const UINT kFrames = kRate;     // one second
const UINT kSkip = kRate / 10;  // past the attack
const UINT kVolume = 64;        // np2's default FM and SSG volume

const uint8_t kFmRegs[][2] = {
    {0x30, 0x01}, {0x34, 0x01}, {0x38, 0x01}, {0x3c, 0x01},  // DT 0, MUL 1
    {0x40, 0x00}, {0x44, 0x7f}, {0x48, 0x7f}, {0x4c, 0x7f},  // operator 1 at full output, the rest silent
    {0x50, 0x1f}, {0x54, 0x1f}, {0x58, 0x1f}, {0x5c, 0x1f},  // AR 31
    {0x60, 0x00}, {0x64, 0x00}, {0x68, 0x00}, {0x6c, 0x00},  // D1R 0
    {0x70, 0x00}, {0x74, 0x00}, {0x78, 0x00}, {0x7c, 0x00},  // D2R 0
    {0x80, 0x0f}, {0x84, 0x0f}, {0x88, 0x0f}, {0x8c, 0x0f},  // SL 0, RR 15
    {0xa4, 0x24}, {0xa0, 0x10},                              // block 4, F-number 0x410
    {0xb0, 0x07},                                            // algorithm 7, no feedback
};
const uint8_t kSsgRegs[][2] = {
    {0x00, 0x1b}, {0x01, 0x01},  // tone A period 0x11b
    {0x07, 0x3e},                // tone A alone
    {0x08, 0x0f},                // full volume
};

// The left channel's peak and its swing about its middle, past the attack.
struct Level { double peak, swing; };

Level level(const std::vector<int32_t> &pcm) {
    double low = pcm[kSkip * 2], high = low, peak = 0;
    for (UINT i = kSkip; i < kFrames; ++i) {
        const double sample = pcm[i * 2];
        if (sample < low) low = sample;
        if (sample > high) high = sample;
        if (std::fabs(sample) > peak) peak = std::fabs(sample);
    }
    return {peak, (high - low) / 2};
}

Level np2_fm(bool stereo) {
    _OPNGEN gen;
    opngen_reset(&gen);
    opngen_setcfg(&gen, stereo ? 6 : 3, (stereo ? OPN_STEREO : OPN_MONORAL) | 0x07);
    for (auto &r : kFmRegs) opngen_setreg(&gen, 0, r[0], r[1]);
    if (stereo) opngen_setreg(&gen, 0, 0xb4, 0xc0);
    opngen_keyon(&gen, 0, 0xf0);
    std::vector<int32_t> pcm(kFrames * 2, 0);
    opngen_getpcm(&gen, pcm.data(), kFrames);
    return level(pcm);
}

Level np2_ssg() {
    _PSGGEN psg;
    psggen_reset(&psg);
    for (auto &r : kSsgRegs) psggen_setreg(&psg, r[0], r[1]);
    std::vector<int32_t> pcm(kFrames * 2, 0);
    psggen_getpcm(&psg, pcm.data(), kFrames);
    return level(pcm);
}

Level ymfm(bool ym2608, bool fm) {
    static uint8_t ram[256 * 1024];
    void *chip = kairo_ymfm_create();
    kairo_ymfm_reset(chip, ym2608, kRate, ram, sizeof(ram), nullptr);
    kairo_ymfm_set_volume(chip, kVolume, kVolume);
    if (fm) {
        for (auto &r : kFmRegs) kairo_ymfm_write(chip, 0, r[0], r[1]);
        if (ym2608) kairo_ymfm_write(chip, 0, 0xb4, 0xc0);
        kairo_ymfm_write(chip, 0, 0x28, 0xf0);
    } else {
        for (auto &r : kSsgRegs) kairo_ymfm_write(chip, 0, r[0], r[1]);
    }
    std::vector<int32_t> pcm(kFrames * 2, 0);
    kairo_ymfm_mix(chip, pcm.data(), kFrames);
    kairo_ymfm_drain_all();
    kairo_ymfm_destroy(chip);
    return level(pcm);
}

int failures = 0;

void check(const char *what, double ymfm, double np2) {
    const double db = 20 * std::log10(ymfm / np2);
    const bool ok = std::fabs(db) <= 0.1;
    std::printf("%s %s: ymfm %.0f, np2 %.0f (%+.2f dB)\n", ok ? "PASS" : "FAIL", what, ymfm, np2, db);
    if (!ok) ++failures;
}

} // namespace

int main() {
    opngen_initialize(kRate);
    opngen_setvol(kVolume);
    psggen_initialize(kRate);
    psggen_setvol(kVolume);
    const double ssg = np2_ssg().swing;
    check("YM2608 FM peak", ymfm(true, true).peak, np2_fm(true).peak);
    check("YM2608 SSG swing", ymfm(true, false).swing, ssg);
    check("YM2203 FM peak", ymfm(false, true).peak, np2_fm(false).peak);
    check("YM2203 SSG swing", ymfm(false, false).swing, ssg);
    return failures ? 1 : 0;
}
