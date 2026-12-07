#pragma once
#include "Entities.hpp"
#include <vector>
#include <random>
#include <string>
#include <cmath>

class ScenarioGenerator {
public:
    // Yoğun Saldırı (Saturation Attack) Senaryosu Üretici
    // seed parametresi sabit tutularak (örn: 42) testlerin tekrarlanabilir (reproducible) olması sağlanır.
    static std::vector<AirTarget> generateSaturationAttack(int targetCount = 50, unsigned int seed = 42) {
        std::vector<AirTarget> targets;
        targets.reserve(targetCount); // Bellek yeniden tahsisini (reallocation) önler -> O(1) ekleme

        std::mt19937 rng(seed); // Mersenne Twister yüksek kaliteli rastgele sayı üreteci
        std::uniform_real_distribution<double> angleDist(0.0, 2.0 * M_PI);
        std::uniform_real_distribution<double> radiusDist(3.0, 145.0); // 3 km ile 145 km arası mesafe
        std::uniform_int_distribution<int> typeDist(0, 99);
        std::uniform_real_distribution<double> deviationDist(-0.15, 0.15); // Yönelim sapması (rad)

        for (int i = 0; i < targetCount; ++i) {
            int id = 200 + i;
            double angle = angleDist(rng);
            double radius = radiusDist(rng);

            // Kutupsal koordinatlardan (r, theta) Kartezyen koordinatlara (x, y) dönüşüm
            double x = radius * std::cos(angle);
            double y = radius * std::sin(angle);

            // Gerçekçi dağılım: %15 Balistik, %25 Seyir, %20 Savaş Uçağı, %30 İHA, %10 Dost/Sivil
            int roll = typeDist(rng);
            IFFStatus iff = IFFStatus::HOSTILE;
            TargetType type = TargetType::UAV;
            double speed = 0.08; // km/s (~288 km/h)
            std::string prefix = "TRG-UAV-";

            if (roll < 15) {
                type = TargetType::BALLISTIC_MISSILE;
                speed = 1.40; // ~5040 km/h (Hipersonik/Balistik hız)
                prefix = "TRG-BAL-";
            } else if (roll < 40) {
                type = TargetType::CRUISE_MISSILE;
                speed = 0.28; // ~1000 km/h (Ses altı seyir füzesi)
                prefix = "TRG-CRS-";
            } else if (roll < 60) {
                type = TargetType::FIGHTER_JET;
                speed = 0.55; // ~1980 km/h (Süpersonik savaş uçağı)
                prefix = "TRG-JET-";
            } else if (roll < 90) {
                type = TargetType::UAV;
                speed = 0.07; // ~250 km/h (Kamikaze İHA)
                prefix = "TRG-UAV-";
            } else {
                iff = IFFStatus::FRIEND;
                type = TargetType::CIVILIAN;
                speed = 0.24;
                prefix = "TRG-FRD-";
            }

            // Hedeflerin %80'i üsse (0,0) doğru yönelirken, %20'si teğet/farklı yöne uçar
            double headingToBase = std::atan2(-y, -x) + deviationDist(rng);
            if (i % 5 == 0) {
                headingToBase += 1.2; // Bazı hedefler üssü ıskalayacak açıyla ilerler (CPA testi)
            }

            double vx = speed * std::cos(headingToBase);
            double vy = speed * std::sin(headingToBase);

            targets.push_back({
                id,
                prefix + std::to_string(id),
                iff,
                type,
                x, y,
                vx, vy,
                0.0
            });
        }

        return targets;
    }
};