#pragma once
#include "shared_regions.h"

// Retorna a região onde o ponto está
inline int regionIndexForPoint(const QPoint &p) {
    for(int i=0;i<REGION_COUNT;i++)
        if(g_regions[i].area.contains(p)) return i;
    return -1;
}
