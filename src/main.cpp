#include <chrono>
#include <iostream>
#include <thread>

void drive_step(int speed_percent, int duration_ms) {
    std::cout << "Motor auf " << speed_percent << "% fuer " << duration_ms << " ms";
    std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms));
}

int main() {
    std::cout << "EV3 C++ Test startet...";
    drive_step(50, 500);
    drive_step(0, 200);
    std::cout << "Fertig!";
    return 0;
}