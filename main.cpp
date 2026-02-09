#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <sys/utsname.h>
#endif

auto get_os_name() -> std::string {
    #ifdef _WIN32
        return "Windows";
    #elif __APPLE__
        return "macOS";
    #elif __linux__
        return "Linux";
    #else
        return "Unknown OS";
    #endif
}

auto get_cpu_cores() -> unsigned {
    return std::thread::hardware_concurrency();
}

auto get_host_name() -> std::string {
    char hostname[256];

    if (gethostname(hostname, sizeof(hostname)) == 0) {
        return std::string(hostname);
    }
    
    return "Unknown";
}

int main() {
    std::cout << "=== System Information Dashboard ===\n";
    std::cout << "OS: " << get_os_name() << '\n';
    std::cout << "Hostname: " << get_host_name() << '\n';
    std::cout << "CPU Cores: " << get_cpu_cores() << '\n';
    std::cout << "Active Threads: " << std::thread::hardware_concurrency() << '\n';
    
    // Simulate Load
    auto start = std::chrono::high_resolution_clock::now();
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    std::cout << "Sleep accuracy: " << duration << " ms\n";
    
    return EXIT_SUCCESS;
}