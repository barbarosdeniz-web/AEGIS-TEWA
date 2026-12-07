#pragma once
#include "Entities.hpp"
#include <cmath>
#include <algorithm>

class ThreatEvaluator {
public:
    // Hedefin üsse (0,0) en yakın yaklaşma mesafesini (CPA) hesaplar
    static double calculateCPA(const AirTarget& t) {
        double vSq = t.vx * t.vx + t.vy * t.vy;
        if (vSq < 1e-9) return std::hypot(t.x, t.y); // Hedef havada asılı (hover)

        // En yakın yaklaşma zamanı: t_cpa = - (P . V) / |V|^2
        double dotProduct = t.x * t.vx + t.y * t.vy;
        double tCpa = -dotProduct / vSq;

        if (tCpa <= 0.0) {
            // Hedef üsten uzaklaşıyor, en yakın nokta şu anki konumudur
            return std::hypot(t.x, t.y);
        }

        double cpaX = t.x + t.vx * tCpa;
        double cpaY = t.y + t.vy * tCpa;
        return std::hypot(cpaX, cpaY);
    }

    static double evaluateThreat(AirTarget& t, double radarMaxRangeKm = 250.0) {
        if (t.iff == IFFStatus::FRIEND || t.type == TargetType::CIVILIAN) {
            t.threatScore = 0.0;
            return 0.0;
        }

        double dist = std::hypot(t.x, t.y);
        if (dist > radarMaxRangeKm) {
            t.threatScore = 0.0;
            return 0.0;
        }

        // 1. Mesafe Skoru (0 - 30 puan)
        double distScore = 30.0 * (1.0 - (dist / radarMaxRangeKm));

        // 2. CPA (Yönelim) Skoru: Üsse 15 km'den fazla yaklaşacaksa tehdit düşer (0 - 35 puan)
        double cpa = calculateCPA(t);
        double cpaScore = 35.0 * std::max(0.0, 1.0 - (cpa / 20.0));

        // 3. Hız / Aciliyet Skoru (0 - 15 puan)
        double speed = std::hypot(t.vx, t.vy); // km/s
        double speedScore = std::min(15.0, (speed / 2.0) * 15.0);

        // 4. Hedef Tipi Kritikliği (0 - 20 puan)
        double typeScore = 5.0;
        switch (t.type) {
            case TargetType::BALLISTIC_MISSILE: typeScore = 20.0; break;
            case TargetType::CRUISE_MISSILE:    typeScore = 16.0; break;
            case TargetType::FIGHTER_JET:       typeScore = 12.0; break;
            case TargetType::UAV:               typeScore = 8.0;  break;
            default: break;
        }

        t.threatScore = distScore + cpaScore + speedScore + typeScore;
        return t.threatScore;
    }
};