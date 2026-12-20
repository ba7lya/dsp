// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "WavePropertiesWidget.h"

#include <QFileInfo>
#include <QHeaderView>
#include <QMessageBox>
#include <QStringList>

/**
 * Creates a widget and prepares the table layout.
 *
 * @param parent parent object
 */
wave_properties_widget::wave_properties_widget(QWidget* parent):
    QTableWidget(8, 1, parent)
{
    // row labels
    QStringList labels;
    labels << tr("Filename")
           << tr("Full path")
           << tr("Length")
           << tr("Channels")
           << tr("Bits per sample")
           << tr("Sample frequency")
           << tr("Bytes per sample")
           << tr("Bytes per sec");
    setVerticalHeaderLabels(labels);
    setAlternatingRowColors(true);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setSelectionMode(QAbstractItemView::SingleSelection);
    QHeaderView* header =  horizontalHeader();
    header->setStretchLastSection(true);
    header->hide();
    setEnabled(false);
}

/**
 * Sets the WaveFile object to be displayed.
 *
 * @param wav the object to display
 */
void wave_properties_widget::set_wave_file(Aquila::wave_file* wav)
{
    QString path = QString::fromStdString(wav->get_filename());
    QFileInfo fi(path);
    setItem(0, 0, new QTableWidgetItem(fi.fileName()));
    setItem(1, 0, new QTableWidgetItem(path));
    setItem(2, 0, new QTableWidgetItem(tr("%1 ms").arg(wav->get_audio_length())));
    QString channels = wav->get_channels_num() == 2 ? tr("2 (stereo)") : tr("1 (mono)");
    setItem(3, 0, new QTableWidgetItem(channels));
    setItem(4, 0, new QTableWidgetItem(tr("%1 bits").arg(wav->get_bits_per_sample())));
    setItem(5, 0, new QTableWidgetItem(tr("%1 Hz").arg(wav->get_sample_frequency())));
    setItem(6, 0, new QTableWidgetItem(tr("%1 bytes").arg(wav->get_bytes_per_sample())));
    setItem(7, 0, new QTableWidgetItem(tr("%1 bytes").arg(wav->get_bytes_per_sec())));
    setEnabled(true);
}
