#pragma once
#include <string>

enum class IFFStatus { FRIEND, HOSTILE, UNKNOWN };
enum class TargetType { BALLISTIC_MISSILE, CRUISE_MISSILE, FIGHTER_JET, UAV, CIVILIAN };

struct AirTarget {
    int id;
    std::string callsign;
    IFFStatus iff;
    TargetType type;
    double x, y;          // Konum (km)
    double vx, vy;        // Hız vektörü (km/saniye)
    double threatScore = 0.0;
};

struct DefenseBattery {
    int id;
    std::string name;     // Örn: "SIPER-UZUN", "HISAR-ORTA", "KORKUT-YAKIN"
    double maxRangeKm;
    double minRangeKm;
    double killProbability; // Pk değeri (0.0 - 1.0)
    int ammoCount;
    double costPerShot;     // Mühimmat maliyet katsayısı (1 - 10)
};