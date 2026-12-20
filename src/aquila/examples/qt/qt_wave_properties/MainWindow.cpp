// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "aquila/source/WaveFile.h"
#include <QAction>
#include <QFileDialog>
#include <QString>

main_window::main_window(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::main_window),
    waveWidget(new wave_properties_widget(this))
{
    ui->setupUi(this);
    setCentralWidget(waveWidget);
    connect(ui->actionOpen, SIGNAL(triggered()), SLOT(load_wave_file()));
}

main_window::~main_window()
{
    delete ui;
}

void main_window::load_wave_file()
{
    QString filename = QFileDialog::getOpenFileName(this, tr("Open a .wav file"),
                                                    "", tr("WAVE files (*.wav)"));
    if (filename.isEmpty())
        return;

    Aquila::wave_file* wav = new Aquila::wave_file(filename.toStdString());
    waveWidget->set_wave_file(wav);
}
