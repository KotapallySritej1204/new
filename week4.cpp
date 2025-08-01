#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <sstream>
#include <stdexcept>
#include <chrono>
using namespace std;
/**
* @brief Abstract base for any sensor type.
*/
class Sensor {
public:
    /// @brief Read sensor data.
    virtual double readData() = 0;
    virtual ~Sensor() = default;
};
/**
* @brief Simulates a speed sensor.
*/
class SpeedSensor : public Sensor {
public:
    double readData() override {
        static int i = 0;
        if (++i == 3) throw runtime_error("Speed sensor failed.");
        static vector<double> data = {60, 72, 0, 88, 95};
        return data[(i - 1) % data.size()];
    }
};
/**
* @brief Simulates a fuel sensor.
*/
class FuelSensor : public Sensor {
public:
    double readData() override {
        static int i = 0;
        if (++i == 3) throw runtime_error("Fuel sensor failed.");
        static vector<double> data = {45, 42, 0, 38, 35};
        return data[(i - 1) % data.size()];
    }
};
vector<string> buffer; /// Shared output buffer
mutex mtx;                  /// Mutex for thread safety
/**
* @brief Collects and formats sensor data.
*/
void collect(Sensor* sp, Sensor* fl, int n) {
    auto clamp = [](double v, double lo, double hi) {
        return max(lo, min(v, hi));
    };
    for (int i = 0; i < n; ++i) {
        ostringstream out, err;
        bool sOk = true, fOk = true;
        double s = 0, f = 0;
        try { s = clamp(sp->readData(), 0, 200); }
        catch (const exception& e) { sOk = false; err << "Speed ERROR: " << e.what(); }
        try { f = clamp(fl->readData(), 0, 100); }
        catch (const exception& e) {
            fOk = false;
            if (!sOk) err << ", ";
            err << "Fuel ERROR: " << e.what();
        }
        out << "Sample " << i + 1 << ": ";
        out << (sOk && fOk ? "Speed: " + to_string((int)s) + " km/h, Fuel: " +    to_string((int)f) + " L" : err.str());
        lock_guard<mutex> lock(mtx);
        buffer.push_back(out.str());
        this_thread::sleep_for(chrono::milliseconds(200));
    }
}
/**
* @brief Displays collected data.
*/
void display() {
    this_thread::sleep_for(chrono::milliseconds(1200));
    lock_guard<std::mutex> lock(mtx);
    for (const auto& line : buffer) cout << line <<endl;
}
/**
* @brief Entry point of the program.
*/
int main() {
    SpeedSensor s;
    FuelSensor f;
    thread t1(collect, &s, &f, 5);
    thread t2(display);
    t1.join();
    t2.join();
    return 0;
}