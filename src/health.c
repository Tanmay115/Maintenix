#include "health.h"
#include <math.h>
int healthScore(const Equipment *e, int faults) {
    if (!validEquipment(e) || !e->measured || faults < 0) return -1;
    double p = fmin(30, fmax(0, (e->temperature-60)*1.5)) +
        fmin(30, fmax(0, (e->vibration-3)*6)) +
        fmin(25, e->hours/40) + fmin(15, faults*5.0);
    return (int)lround(100-p);
}
Health classify(int score) {
    return score >= 80 ? HEALTHY : score >= 60 ? WARNING : score >= 40 ? MAINTENANCE_REQUIRED : CRITICAL;
}
const char *healthName(int score) {
    if (score < 0 || score > 100) return "UNASSESSED";
    const char *names[] = {"HEALTHY", "WARNING", "MAINTENANCE REQUIRED", "CRITICAL"};
    return names[classify(score)];
}
