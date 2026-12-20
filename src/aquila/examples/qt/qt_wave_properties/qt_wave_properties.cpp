// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    main_window w;
    w.show();
    return a.exec();
}
