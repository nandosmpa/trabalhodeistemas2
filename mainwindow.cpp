#include "mainwindow.h"
#include "ui_mainwindow.h"

// Caminho no sentido horário
static QVector<QPoint> rectCW(int x1,int y1,int x2,int y2,int s=5){
    QVector<QPoint> p;
    for(int x=x1;x<=x2;x+=s)p.push_back({x,y1});
    for(int y=y1+s;y<=y2;y+=s)p.push_back({x2,y});
    for(int x=x2-s;x>=x1;x-=s)p.push_back({x,y2});
    for(int y=y2-s;y>y1;y-=s)p.push_back({x1,y});
    return p;
}

// Caminho anti-horário
static QVector<QPoint> rectCCW(int x1,int y1,int x2,int y2,int s=5){
    QVector<QPoint> p;
    for(int y=y1;y<=y2;y+=s)p.push_back({x1,y});
    for(int x=x1+s;x<=x2;x+=s)p.push_back({x,y2});
    for(int y=y2-s;y>=y1;y-=s)p.push_back({x2,y});
    for(int x=x2-s;x>x1;x-=s)p.push_back({x,y1});
    return p;
}

MainWindow::MainWindow(QWidget *parent)
: QMainWindow(parent), ui(new Ui::MainWindow){
    ui->setupUi(this);

    auto p1 = rectCW(120,60,200,140);
    auto p2 = rectCW(220,60,300,140);
    auto p3 = rectCW(320,60,400,140);
    auto p4 = rectCW(120,160,200,240);
    auto p5 = rectCW(320,160,400,240);
    auto p6 = rectCCW(80,20,440,280);

    trains = {
        new Train(0,ui->train1,p1,this),
        new Train(1,ui->train2,p2,this),
        new Train(2,ui->train3,p3,this),
        new Train(3,ui->train4,p4,this),
        new Train(4,ui->train5,p5,this),
        new Train(5,ui->train6,p6,this)
    };

    QList<QSlider*> sl = {ui->s1,ui->s2,ui->s3,ui->s4,ui->s5,ui->s6};
    for(int i=0;i<sl.size();i++){
        sl[i]->setRange(0,200);
        connect(sl[i],&QSlider::valueChanged,trains[i],&Train::setSpeed);
        trains[i]->start();
        trains[i]->setSpeed(100);
        connect(trains[i],&Train::moved,this,&MainWindow::onMoved);
    }
}

MainWindow::~MainWindow(){
    for(auto *t:trains){ t->quit(); t->wait(); }
    delete ui;
}

// Move sprite na tela
void MainWindow::onMoved(int id,int x,int y){
    QLabel *lbl = (id==0?ui->train1:id==1?ui->train2:id==2?ui->train3:id==3?ui->train4:id==4?ui->train5:ui->train6);
    lbl->move(x,y);
}
