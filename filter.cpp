#include <cmath>
#include <iostream>
#include <numbers>
#include <stdexcept>
#include <string_view>

class LowPass {
    double state = 0;
    double gain;
public:
    LowPass(double hz, double rate) {
        if (!std::isfinite(rate) || !(hz > 0 && hz < rate/2))
            throw std::invalid_argument("Cutoff must be below Nyquist and positive");
        gain = -std::expm1(-2 * std::numbers::pi * hz / rate);
    }
    double tick(double input) {
        state += gain * (input - state);
        return state;
    }
};

double response(double hz, int rate) {
    LowPass filter(1000, rate);
    double sum = 0;
    for (int i = 0; i < rate; ++i) {
        double y = filter.tick(std::sin(2 * std::numbers::pi * hz * i / rate));
        if (i >= rate / 2) sum += y * y;
    }
    return 10 * std::log10(4 * sum / rate);
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--csv") {
        LowPass f(1000, 48000);
        std::cout << "sample,impulse_response\n";
        for (int i=0; i<128; ++i) std::cout << i << ',' << f.tick(i==0) << '\n';
        return 0;
    }
    for (int rate : {44100, 48000, 96000}) {
        double low=response(100,rate), mid=response(1000,rate), high=response(8000,rate);
        std::cout << rate << " Hz: " << low << ", " << mid << ", " << high << " dB\n";
        if (!(low > -0.1 && std::abs(mid + 3.01) < 0.05 && high < -17)) return 1;
    }
    try { LowPass invalid(24000,48000); return 1; }
    catch (const std::invalid_argument&) {}
}
