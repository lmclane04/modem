constexpr int RATE = 48000;
constexpr int BAUD = 20; // bits per sec
constexpr int N = RATE / BAUD; // 2400 samples per bit
constexpr double F0 = 1000.0; // frequency for bit 0
constexpr double F1 = 2000.0; // frequency for bit 1
