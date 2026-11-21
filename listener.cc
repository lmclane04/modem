#include <cmath>
#include <cstdint>
#include <cstdio>


constexpr int RATE = 48000;
constexpr int BAUD = 20; // bits per sec
constexpr int N = RATE / BAUD; // samples per bit
constexpr double F0 = 1000.0; // frequency for bit 0
constexpr double F1 = 2000.0; // frequency for bit 1


static double goertzel_power(const int16_t* chunk, double f) {
    double coeff = 2.0 * std::cos(2 * M_PI * f / RATE);
    double prev = 0.0;
    double prev2 = 0.0;

    for (int i = 0; i < N; i++) {
        double current = chunk[i] + coeff * prev - prev2;
        prev2 = prev;
        prev = current;
    }
    return prev * prev + prev2 * prev2 - coeff * prev * prev2;
}

int main() {
    int16_t chunk[N];
    int c = 0;
    int k = 0;
    while (fread(chunk, 2, N, stdin) == N) {
        int bit = goertzel_power(chunk, F1) > goertzel_power(chunk, F0);

        c |= bit << k;

        if (++k == 8) {
            putchar(c);
            fflush(stdout);
            c = 0;
            k = 0;
        }
    }
}