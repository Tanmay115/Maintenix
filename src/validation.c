#include "validation.h"
#include <math.h>
#include <string.h>
int validText(const char *s, size_t limit) {
    if (!s || !limit) return 0;
    size_t n = 0;
    while (n < limit && s[n]) {
        if (s[n] == ',' || s[n] == '\n' || s[n] == '\r') return 0;
        ++n;
    }
    return n > 0 && n < limit;
}
int validEquipment(const Equipment *e) {
    return e && e->id > 0 && validText(e->name, NAME) &&
        isfinite(e->temperature) && e->temperature >= 0 && e->temperature <= 150 &&
        isfinite(e->vibration) && e->vibration >= 0 && e->vibration <= 50 &&
        isfinite(e->hours) && e->hours >= 0 && e->hours <= 1000000 &&
        (e->measured == 0 || e->measured == 1);
}
