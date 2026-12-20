#include "equipment.h"
int findEquipment(const Database *db, int id) {
    if (!db) return -1;
    for (size_t i = 0; i < db->count; ++i)
        if (db->equipment[i].id == id) return (int)i;
    return -1;
}
Result addEquipment(Database *db, Equipment e) {
    if (!db || !validEquipment(&e)) return INVALID;
    if (findEquipment(db, e.id) >= 0) return DUPLICATE;
    if (db->count >= CAP) return FULL;
    db->equipment[db->count++] = e;
    return OK;
}
