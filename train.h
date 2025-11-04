#pragma once
#include <QThread>
#include <QLabel>
#include <QAtomicInt>

// Classe do trem (thread)
class Train : public QThread {
    Q_OBJECT
public:
    Train(int id, QLabel *sprite, QVector<QPoint> path, QObject *parent=nullptr);
    void setSpeed(int v);

signals:
    void moved(int id, int x, int y);

protected:
    void run() override;

private:
    int m_id, m_idx=0, m_region=-1;
    QLabel *m_sprite;
    QVector<QPoint> m_path;
    QAtomicInt m_speed;

    int sleepTime(int v);
    void moveStep();
};