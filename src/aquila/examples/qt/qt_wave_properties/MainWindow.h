// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "WavePropertiesWidget.h"

namespace Ui {
    class main_window;
}

class main_window : public QMainWindow
{
    Q_OBJECT

public:
    explicit main_window(QWidget *parent = 0);
    ~main_window();

public slots:
    void load_wave_file();

private:
    Ui::main_window *ui;
    wave_properties_widget* waveWidget;
};

#endif // MAINWINDOW_H
