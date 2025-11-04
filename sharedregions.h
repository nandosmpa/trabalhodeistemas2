#pragma once
#include <QMutex>
#include <QRect>

// Regiões críticas do mapa
struct Region { QRect area; QMutex mtx; };

inline Region g_regions[] = {
    { QRect(140,80,20,20) },
    { QRect(240,80,20,20) },
    { QRect(340,80,20,20) },
    { QRect(140,180,20,20) },
    { QRect(240,180,20,20) },
    { QRect(340,180,20,20) },
    { QRect(240,280,20,20) }
};

inline constexpr int REGION_COUNT = sizeof(g_regions)/sizeof(g_regions[0]);
