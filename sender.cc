#include <cmath>
#include <cstdint>
#include <cstdio>

int main() {
    const int RATE = 48000; // samples per second
    const double FREQ = 2000.0;

    // play one second of sound
    for (int i = 0; i < RATE; i++) {
        int16_t sample = std::sin(32767 * 0.3 * 2 * M_PI * FREQ * i / RATE);
        fwrite(&sample, 2, 1, stdout);
    }
}