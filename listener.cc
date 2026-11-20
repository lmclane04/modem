#include <cmath>
#include <cstdint>
#include <cstdio>

int main() {
    const int RATE = 48000;
    const double FREQ = 2000.0;
    const int N = RATE / 10; // num samples

    int16_t chunk[N];

    // goertzel power algorithm
    while (fread(chunk, 2, N, stdin) == N) {
        double coeff = 2.0 * std::cos(2 * M_PI * FREQ / RATE);
        double prev = 0.0;
        double prev2 = 0.0;

        for (int i = 0; i < N; i++) {
            double current = chunk[i] + coeff * prev - prev2;
            prev2 = prev;
            prev = current;
        }
        double power = prev * prev + prev2 * prev2 - coeff * prev * prev2;

        if (power > 1e8) printf("%g\n", power);
    }
}