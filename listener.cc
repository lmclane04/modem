#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>
#include "modem.hh"

using namespace std;

constexpr double MIN_VOL = 1e9 * (N/2400) * (N/2400);

// store samples in a sliding window buffer
static std::vector<double> buf;
static size_t buf_start = 0;

static double goertzel_power(size_t i, double f) {
    double coeff = 2.0 * cos(2 * M_PI * f / RATE);
    double prev = 0.0;
    double prev2 = 0.0;
    for (int j = 0; j < N; j++) {
        double current = buf[i + j - buf_start] + coeff * prev - prev2;
        prev2 = prev;
        prev = current;
    }
    return prev * prev + prev2 * prev2 - coeff * prev * prev2;
}

// Check that every sample before end has been read into buf
// reading more bytes from stdin if needed.
// Returns false if stdin ends
static bool have_samples(size_t end) {
    uint8_t b[2];
    while (buf_start + buf.size() < end) {
        if (fread(b, 1, 2, stdin) != 2) return false;
        buf.push_back((int16_t)(b[0] | (b[1] << 8)));
    }
    return true;
}

// once i is more than 1s past the oldest sample, throw away samples before i
static void throw_away_old(size_t i) {
    if (i > buf_start + RATE) {
        buf.erase(buf.begin(), buf.begin() + (i - buf_start));
        buf_start = i;
    }
}

// find first window whose energy is at least 90% of strongest F0 energy in that range
// this helps us align i with the beginning of the start bit
static size_t find_start_edge(size_t i) {
    size_t step = N / 8; 

    double strongest = 0.0;
    for (size_t j = i; j <= i + N; j += step) {
        strongest = fmax(strongest, goertzel_power(j, F0));
    }
    for (size_t j = i; j <= i + N; j += step) {
        if (goertzel_power(j, F0) >= 0.9 * strongest) return j;
    }
    return i;
}

static bool bit_at(size_t i) { return goertzel_power(i, F1) > goertzel_power(i, F0); }
static bool loud(size_t i) { return goertzel_power(i, F0) + goertzel_power(i, F1) > MIN_VOL; }

int main() {
    bool idle = false;
    size_t i = 0;
    size_t step = N / 8; // granularity that we move through samples with

    while (true){
        throw_away_old(i);
        // no more samples
        if (!have_samples(i + N)) break;

        // silence
        if (!loud(i) ) {
            idle = false;
            i += step;
            continue;
        }

        // if bit == 0 and idle, we should start reading the byte
        // else we set the idle bit appropriately
        bool bit = bit_at(i);
        if (bit || !idle) {
            idle = bit;
            i += step;
            continue;
        }

        // if we've gotten here it means the message is beginning!!!
        if(!have_samples(i + 10 * N)) break; // wait for the whole byte
        size_t start = find_start_edge(i);

        int byte = 0;
        for (int k = 0; k < 8; k++) {
            if (bit_at(start + (k + 1) * N)) byte |= 1 << k;
        }
        size_t stop = start + 9 * N;
        bool stop_ok = loud(stop) && bit_at(stop);
        if (stop_ok) { // otherwise the byte is bad and we drop it
            putchar(byte);
            fflush(stdout);
        }
        idle = stop_ok; 
        i = start + 10 * N;
    }
    return 0;
}