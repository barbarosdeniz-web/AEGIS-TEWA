#include <iostream>
#include <vector>
#include <iomanip>
#include <chrono>
#include "Entities.hpp"
#include "ThreatEvaluator.hpp"
#include "WeaponAssigner.hpp"

int main() {
    // 1. Savunma Bataryalarının Tanımlanması (Katmanlı Hava Savunma Mimarisi)
    std::vector<DefenseBattery> batteries = {
        {1, "SIPER-B1 (Uzun)",   150.0, 15.0, 0.92, 2, 9.0}, // Yüksek menzil, yüksek maliyet, 2 mühimmat
        {2, "HISAR-O+ (Orta)",    45.0,  5.0, 0.88, 3, 5.0}, // Orta menzil, dengeli maliyet, 3 mühimmat
        {3, "KORKUT-35 (Yakin)",   4.5,  0.2, 0.78, 4, 1.0}  // Yakın koruma, düşük maliyet, 4 mühimmat
    };

    // 2. Radara Giren Hava Hedefleri Senaryosu
    // Merkez (0,0) korunan kritik üstür. Hız vektörleri km/saniye cinsindendir.
    std::vector<AirTarget> targets = {
        // Doğrudan üsse dalan yüksek hızlı balistik füze (En kritik tehdit)
        {101, "TRG-BAL-01", IFFStatus::HOSTILE, TargetType::BALLISTIC_MISSILE, 85.0, 60.0, -1.20, -0.85},
        
        // Alçaktan yaklaşan seyir füzesi
        {102, "TRG-CRS-02", IFFStatus::HOSTILE, TargetType::CRUISE_MISSILE,    32.0, -18.0, -0.28, 0.15},
        
        // Yakın hava savunma menziline sızmış kamikaze İHA
        {103, "TRG-UAV-03", IFFStatus::HOSTILE, TargetType::UAV,                3.2,   2.1, -0.05, -0.03},
        
        // Üssün çok uzağından paralel geçip giden savaş uçağı (CPA yüksek -> düşük tehdit)
        {104, "TRG-JET-04", IFFStatus::HOSTILE, TargetType::FIGHTER_JET,       90.0, 110.0, -0.45,  0.00},
        
        // Dost devriye uçağı (IFF: FRIEND -> Tehdit skoru 0 olmalı, ateş edilmemeli)
        {105, "TRG-FRD-05", IFFStatus::FRIEND,  TargetType::FIGHTER_JET,       25.0,  20.0, -0.20, -0.15},
        
        // Uzak menzildeki ikinci bir İHA (Mühimmat/maliyet optimizasyonu testi)
        {106, "TRG-UAV-06", IFFStatus::HOSTILE, TargetType::UAV,               40.0,  10.0, -0.06, -0.01}
    };

    std::cout << "====================================================================================\n";
    std::cout << "          AEGIS-TEWA | HAVA SAVUNMA TEHDIT DEGERLENDIRME VE SILAH TAHSIS            \n";
    std::cout << "====================================================================================\n\n";

    // Gerçek zamanlı performans ölçümü başlat (High-Resolution Clock)
    auto startTime = std::chrono::high_resolution_clock::now();

    // 3. Aşama: Tüm hedefler için Tehdit Skorunu (CPA, Mesafe, Hız, Tip) hesapla
    for (auto& target : targets) {
        ThreatEvaluator::evaluateThreat(target);
    }

    // 4. Aşama: Bataryaları tehdit önceliğine ve maliyet-etkinliğe göre tahsis et
    std::vector<EngagementPlan> plans = WeaponAssigner::assignWeapons(targets, batteries);

    auto endTime = std::chrono::high_resolution_clock::now();
    auto durationUs = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();

    // 5. Komuta-Kontrol Karar Tablosunu Yazdır
    std::cout << std::left 
              << std::setw(14) << "HEDEF KODU"
              << std::setw(12) << "MESAFE"
              << std::setw(14) << "TEHDIT SKORU"
              << std::setw(20) << "ATANAN BATARYA"
              << std::setw(12) << "FAYDA SKOR"
              << "DURUM\n";
    std::cout << "------------------------------------------------------------------------------------\n";

    for (const auto& plan : plans) {
        std::cout << std::left << std::fixed << std::setprecision(1)
                  << std::setw(14) << plan.targetCallsign
                  << std::setw(12) << (std::to_string(static_cast<int>(plan.distanceKm)) + " km")
                  << std::setw(14) << plan.targetThreatScore
                  << std::setw(20) << plan.batteryName
                  << std::setw(12) << std::setprecision(2) << plan.utilityScore
                  << plan.statusNote << "\n";
    }

    std::cout << "------------------------------------------------------------------------------------\n";
    std::cout << "Toplam Karar Suresi (TEWA Dongusu): " << durationUs << " mikrosaniye (" 
              << (durationUs / 1000.0) << " ms)\n";
    std::cout << "Not: Dost (FRIEND) ve sivil hedefler IFF filtrelemesi ile angajman disi birakildi.\n";

    return 0;
}