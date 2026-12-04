#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;

// Suche tacho-motor
std::string find_motor_path(const std::string& port_name) {
    const std::string base = "/sys/class/tacho-motor";
    if (!fs::exists(base)) {
        return {};
    }

    for ( const auto& entry : fs::directory_iterator(base)) {
        std::ifstream address_file(entry.path() / "address");
        std::string address;
        if (std::getline(address_file, address) && address.find(port_name) != std::string::npos) {
            return entry.path().string();
        }
    }
    return {};
}

// Schreibt einen Wert in eine sysfs-Eigenschaft des Motors (z. B. "duty_cycle_sp", "command")
bool write_attr(const std::string& motor_path, const std::string& attr, const std::string& value) {
    std::ofstream file(motor_path + "/" + attr);
    if (!file.is_open()) {
        return false;
    }
    file << value;
    return file.good();
}

// Faehrt die angegebenen Ports fuer duration_ms mit duty_percent (-100 bis 100) nach vorne
void drive_forward(const std::vector<std::string>& ports, int duty_percent, int duration_ms) {
    if (duty_percent < -100) duty_percent = -100;
    if (duty_percent > 100) duty_percent = 100;

    std::vector<std::string> motors;
    for (const auto& port : ports) {
        std::string path = find_motor_path(port);
        if (path.empty()) {
            std::cerr << "Hinweis: Kein Motor an " << port << " gefunden (normal ohne EV3-Brick).\n";
        }
        else {
            motors.push_back(path);
        }
    }

    if (motors.empty()) {
        std::cout << "Simulations-Modus: Wuerde " << duty_percent
                << "% vorwaerts fuer " << duration_ms << " ms fahren.\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms));
        return;
    }

    for (const auto& m : motors) {
        write_attr(m, "stop_action", "brake");
        write_attr(m, "duty_cycle_sp", std::to_string(duty_percent));
        write_attr(m, "command", "run-direct");
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms));

    for (const auto& m : motors) {
        write_attr(m, "command", "stop");
    }
}

int main() {
    std::cout << "EV3 Vorwaerts-Test startet...\n";
    drive_forward({"outB", "outC"}, 50, 1000);
    std::cout << "Fertig!\n";
    return 0;
}