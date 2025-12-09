#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ✅ Connexion du bouton Animation au slot
    connect(ui->animationButton, &QPushButton::clicked,
            this, &MainWindow::toggleAnimation);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ✅ Slot qui démarre / arrête l’animation
void MainWindow::toggleAnimation()
{
    static bool running = false;

    if (!running)
        ui->widgetVR->startAnimation();
    else
        ui->widgetVR->stopAnimation();

    running = !running;
}


