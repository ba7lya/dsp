// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#ifndef WAVEPROPERTIESWIDGET_H
#define WAVEPROPERTIESWIDGET_H

#include <QTableWidget>
#include "aquila/source/WaveFile.h"

/**
 * A simple table displaying metadata information of a WaveFile object.
 */
class wave_properties_widget : public QTableWidget
{
    Q_OBJECT

public:
    wave_properties_widget(QWidget* parent = 0);

    void set_wave_file(Aquila::wave_file* wav);
};

#endif // WAVEPROPERTIESWIDGET_H
