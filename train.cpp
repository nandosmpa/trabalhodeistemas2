#include "train.h"
#include "region_utils.h"
#include "shared_regions.h"

// Construtor
Train::Train(int id, QLabel *sprite, QVector<QPoint> path, QObject *parent)
: QThread(parent), m_id(id), m_sprite(sprite), m_path(path) {}

void Train::setSpeed(int v){ if(v<0)v=0; if(v>200)v=200; m_speed.store(v); }

// Retorna tempo de espera conforme velocidade
int Train::sleepTime(int v){
    if(v<=0) return -1;
    int t = 200 - (v*0.9);
    return t < 5 ? 5 : t;
}

// Thread do trem
void Train::run(){
    while(true){
        int t = sleepTime(m_speed.load());
        if(t<0){ msleep(30); continue; }
        moveStep();
        msleep(t);
    }
}

// Controle de região e movimento
void Train::moveStep(){
    int next = (m_idx+1) % m_path.size();
    QPoint np = m_path[next];
    int r = regionIndexForPoint(np);

    if(m_region==-1){
        if(r==-1) m_idx = next;
        else if(g_regions[r].mtx.tryLock()){ m_region=r; m_idx=next; }
        else return;
    } else {
        if(r==m_region || r==-1){
            QPoint cur = m_path[m_idx];
            m_idx = next;
            if(regionIndexForPoint(cur)==m_region && r==-1){
                g_regions[m_region].mtx.unlock();
                m_region = -1;
            }
        } else return;
    }

    auto p = m_path[m_idx];
    emit moved(m_id,p.x(),p.y());
}
