#include <cmath>
#include <cstdint>
#include <cstdio>
#include "modem.hh"

using namespace std;

constexpr double A = 32767 * 0.3; // amplitude

static double phase = 0.0;

static void send_bit(int bit) {
    double f = bit ? F1: F0;
    for (int i = 0; i < N; i++) {
        int16_t sample = A * sin(phase);
        fwrite(&sample, 2, 1, stdout);
        phase = fmod(phase + 2 * M_PI * f / RATE, 2 * M_PI);
    }
} 

int main() {
    send_bit(1); // starting idle bit
    send_bit(1);

    int c;
    while ((c = getchar()) != EOF) {
        send_bit(0); // start bit. 0 because listener sees a change from 1.
        for (int i = 0; i < 8; i++) send_bit((c >> i) & 1);
        send_bit(1); // stop bit
    }
    send_bit(1); // trailing idle bit
    send_bit(1);
}