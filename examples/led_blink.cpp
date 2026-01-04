#include <iostream>
#include <memory>
#include "SimulationCore.h"
#include "Actuator.h"
#include "Logger.h"

using namespace EmbeddedSim;

int main() {
    std::cout << "=== LED Yanıp Sönme Simülasyonu ===\n\n";
    
    Logger::getInstance().setLogLevel(LogLevel::WARNING);
    
    SimulationCore sim;
    
    // Create three LEDs with different patterns
    auto led1 = std::make_shared<Actuator>("LED_Red", ActuatorType::LED);
    auto led2 = std::make_shared<Actuator>("LED_Green", ActuatorType::LED);
    auto led3 = std::make_shared<Actuator>("LED_Blue", ActuatorType::LED);
    
    sim.addComponent(led1);
    sim.addComponent(led2);
    sim.addComponent(led3);
    
    std::cout << "LED Yanıp Sönme Desenleri:\n";
    std::cout << "- Kırmızı: 500ms periyot\n";
    std::cout << "- Yeşil: 1000ms periyot\n";
    std::cout << "- Mavi: 250ms periyot\n\n";
    
    std::cout << "Zaman(ms) | Kırmızı | Yeşil | Mavi | Görsel\n";
    std::cout << "----------|---------|-------|------|------------------\n";
    
    // Simulate for 5 seconds
    for (int step = 0; step < 500; step++) {
        sim.step();
        double time = sim.getCurrentTime();
        
        // LED 1: Blink every 500ms
        if (((int)time / 500) % 2 == 0) {
            led1->turnOn();
        } else {
            led1->turnOff();
        }
        
        // LED 2: Blink every 1000ms
        if (((int)time / 1000) % 2 == 0) {
            led2->turnOn();
        } else {
            led2->turnOff();
        }
        
        // LED 3: Blink every 250ms (fast)
        if (((int)time / 250) % 2 == 0) {
            led3->turnOn();
        } else {
            led3->turnOff();
        }
        
        // Print every 100ms
        if (step % 100 == 0) {
            bool r = led1->getState() > 0.5;
            bool g = led2->getState() > 0.5;
            bool b = led3->getState() > 0.5;
            
            printf("%8.0f | %7s | %5s | %4s | ",
                   time,
                   r ? "ON " : "OFF",
                   g ? "ON " : "OFF",
                   b ? "ON " : "OFF");
            
            // Visual representation
            if (r) std::cout << "🔴 ";
            if (g) std::cout << "🟢 ";
            if (b) std::cout << "🔵 ";
            std::cout << "\n";
        }
    }
    
    std::cout << "\nSimülasyon tamamlandı.\n";
    
    // Test fault injection
    std::cout << "\n--- Hata Enjeksiyonu Testi ---\n";
    std::cout << "LED_Red'de 'stuck' hatası enjekte ediliyor...\n\n";
    
    sim.injectFault("LED_Red", "stuck");
    
    for (int step = 0; step < 100; step++) {
        sim.step();
        
        // Try to toggle (won't work due to fault)
        if (step % 50 == 0) {
            led1->toggle();
        }
        
        if (step % 25 == 0) {
            std::cout << "t=" << sim.getCurrentTime() << "ms | "
                     << "LED_Red: " << (led1->getState() > 0.5 ? "ON" : "OFF")
                     << " (hata aktif, toggle çalışmıyor)\n";
        }
    }
    
    return 0;
}
