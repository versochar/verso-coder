#pragma once
// MainWindow ceviri birimleri arasinda paylasilan saf yardimcilar.
#include "core/LspClient.h"
#include <QList>
#include <QMap>
#include <QString>

// Stage 14: tanilari (LSP + yazim + derleme) tek listede birlestirir.
// Stage 14: derleme/test sorunları da birleşir
static QList<LspDiag> mergedDiags3(const QMap<QString, QList<LspDiag>>& a,
                                   const QMap<QString, QList<LspDiag>>& b,
                                   const QMap<QString, QList<LspDiag>>& c,
                                   const QString& path) {
    QList<LspDiag> out = a.value(path) + b.value(path) + c.value(path);
    return out;
}
