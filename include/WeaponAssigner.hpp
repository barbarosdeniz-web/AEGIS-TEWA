#pragma once
#include "Entities.hpp"
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

// Atama kararını tutan çıktı yapısı
struct EngagementPlan {
    int targetId;
    std::string targetCallsign;
    double targetThreatScore;
    int batteryId;
    std::string batteryName;
    double distanceKm;
    double utilityScore; // Maliyet-etkinlik fayda skoru
    bool assigned;       // Hedefe batarya atanabildi mi?
    std::string statusNote;
};

class WeaponAssigner {
public:
    static std::vector<EngagementPlan> assignWeapons(
        std::vector<AirTarget>& targets,
        std::vector<DefenseBattery>& batteries) 
    {
        std::vector<EngagementPlan> plans;

        // 1. Adım: Hedefleri tehdit skoruna göre büyükten küçüğe sırala: O(N log N)
        std::sort(targets.begin(), targets.end(), [](const AirTarget& a, const AirTarget& b) {
            return a.threatScore > b.threatScore;
        });

        // 2. Adım: Her hedef için en uygun bataryayı seç: O(N * M)
        for (const auto& target : targets) {
            // Dost uçak, sivil veya menzil dışı (skoru 0) hedeflere atış planlanmaz
            if (target.threatScore <= 0.0) {
                continue;
            }

            double dist = std::hypot(target.x, target.y);
            int bestBatteryIdx = -1;
            double bestUtility = -1.0;

            for (size_t i = 0; i < batteries.size(); ++i) {
                const auto& bat = batteries[i];

                // Kısıt 1: Mühimmat kontrolü
                if (bat.ammoCount <= 0) continue;

                // Kısıt 2: Minimum ve Maksimum menzil kontrolü (Dead-zone kontrolü)
                if (dist < bat.minRangeKm || dist > bat.maxRangeKm) continue;

                // Maliyet-Etkinlik (Utility) Formülü:
                // Tehdit yüksekse vuruş olasılığı (Pk) ağır basar; tehdit düşükse maliyet (cost) cezalandırılır.
                double urgencyWeight = target.threatScore / 100.0;
                double utility = (bat.killProbability * 100.0 * urgencyWeight) / std::sqrt(bat.costPerShot);

                if (utility > bestUtility) {
                    bestUtility = utility;
                    bestBatteryIdx = static_cast<int>(i);
                }
            }

            // Karar kaydını oluştur
            if (bestBatteryIdx != -1) {
                batteries[bestBatteryIdx].ammoCount--; // Mühimmat stoktan düşülür
                plans.push_back({
                    target.id,
                    target.callsign,
                    target.threatScore,
                    batteries[bestBatteryIdx].id,
                    batteries[bestBatteryIdx].name,
                    dist,
                    bestUtility,
                    true,
                    "KILITLENDI - ATIS ONAYLI"
                });
            } else {
                plans.push_back({
                    target.id,
                    target.callsign,
                    target.threatScore,
                    -1,
                    "YOK",
                    dist,
                    0.0,
                    false,
                    "ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)"
                });
            }
        }

        return plans;
    }
};