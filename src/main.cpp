#include <iostream>
#include <vector>
#include <iomanip>
#include <chrono>
#include "Entities.hpp"
#include "ThreatEvaluator.hpp"
#include "WeaponAssigner.hpp"
#include "ScenarioGenerator.hpp"

int main() {
    // Sınırlı mühimmatlı katmanlı hava savunma bataryaları (Toplam 18 önleme füzesi)
    std::vector<DefenseBattery> batteries = {
        {1, "SIPER-B1 (Uzun)",   150.0, 15.0, 0.92, 5, 9.0},
        {2, "HISAR-O+ (Orta)",    45.0,  5.0, 0.88, 6, 5.0},
        {3, "KORKUT-35 (Yakin)",   4.5,  0.2, 0.78, 7, 1.0}
    };

    // 50 hedefli yoğun saldırı senaryosu üret
    const int TARGET_COUNT = 50;
    std::vector<AirTarget> targets = ScenarioGenerator::generateSaturationAttack(TARGET_COUNT, 42);

    // Gerçek zamanlı TEWA döngüsü zaman ölçümü
    auto startTime = std::chrono::high_resolution_clock::now();

    for (auto& target : targets) {
        ThreatEvaluator::evaluateThreat(target);
    }
    std::vector<EngagementPlan> plans = WeaponAssigner::assignWeapons(targets, batteries);

    auto endTime = std::chrono::high_resolution_clock::now();
    auto durationUs = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();

    // İstatistik özeti ve ilk 15 en kritik hedefin tablosu
    int engagedCount = 0;
    int leakedCount = 0;

    std::cout << "====================================================================================\n";
    std::cout << "       AEGIS-TEWA | YOGUN SALDIRI (SATURATION ATTACK - 50 HEDEF) SIMULASYONU        \n";
    std::cout << "====================================================================================\n";
    std::cout << std::left 
              << std::setw(14) << "HEDEF KODU"
              << std::setw(12) << "MESAFE"
              << std::setw(14) << "TEHDIT SKORU"
              << std::setw(20) << "ATANAN BATARYA"
              << "DURUM\n";
    std::cout << "------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < plans.size(); ++i) {
        if (plans[i].assigned) engagedCount++;
        else leakedCount++;

        // Ekranı boğmamak için en kritik ilk 15 hedefi ve mühimmat bitiş anını göster
        if (i < 15 || !plans[i].assigned) {
            std::cout << std::left << std::fixed << std::setprecision(1)
                      << std::setw(14) << plans[i].targetCallsign
                      << std::setw(12) << (std::to_string(static_cast<int>(plans[i].distanceKm)) + " km")
                      << std::setw(14) << plans[i].targetThreatScore
                      << std::setw(20) << plans[i].batteryName
                      << plans[i].statusNote << "\n";
        }
    }

    std::cout << "------------------------------------------------------------------------------------\n";
    std::cout << "Toplam Dusman Tehdit Sayisi : " << plans.size() << " (Dost/Sivil hedefler filtrelendi)\n";
    std::cout << "Angaje Olunan (Kilitlenen)  : " << engagedCount << " hedef\n";
    std::cout << "Atama Basarisiz (Sizan)     : " << leakedCount << " hedef (Muhimmat tukenmesi / menzil disi)\n";
    std::cout << "TEWA Karar Suresi (50 Hedef): " << durationUs << " mikrosaniye (" 
              << (durationUs / 1000.0) << " ms)\n";
    std::cout << "====================================================================================\n";

    return 0;
}