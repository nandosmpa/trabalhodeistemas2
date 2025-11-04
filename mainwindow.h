#pragma once
#include <QMainWindow>
#include "train.h"

// Interface principal
namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow{
    Q_OBJECT
public:
    MainWindow(QWidget *parent=nullptr);
    ~MainWindow();

private slots:
    void onMoved(int id, int x, int y);

private:
    Ui::MainWindow *ui;
    QVector<Train*> trains;
};
