#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

constexpr int RATE = 48000;
constexpr double F0 = 1000.0; // frequency for bit 0
constexpr double F1 = 2000.0; // frequency for bit 1

static double phase = 0.0;

static void send_bit(int bit) {
    for (int i = 0; i < RATE; i++) {
        double f = bit ? F1: F0;
        int16_t sample = std::sin(32767 * 0.3 * 2 * M_PI * f * i / RATE);
        fwrite(&sample, 2, 1, stdout);
    }
} 

int main() {
    int c;
    while ((c = getchar()) != EOF) {
        for (int i = 0; i < 8; i++) {
            send_bit((c >> i) & 1);
        }
    }
}