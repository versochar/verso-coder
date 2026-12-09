#pragma once
#include "ProjectSessions.h"
#include <QString>
#include <QStringList>

// Oturumun disk tarafı: QSettings alanları, bütünlük mührü ve anlık
// görüntüler. UI'a dokunmaz; sekmeleri yakalama/uygulama MainWindow'da kalır.
class SessionStore {
public:
    // İki oturum diskte aynı şeyi mi temsil ediyor? (gereksiz yazmayı atla)
    static bool ayni(const DocSession& a, const DocSession& b);

    // Oturumu yazar. `projeler` null olabilir (proje bazlı kayıt atlanır).
    static void save(const DocSession& d, ProjectSessions* projeler);

    // Kayıtlı oturumu okur. `restoreSession` kapalıysa sessizce false.
    // Mühür tutmuyorsa false ve `neden` doldurulur.
    static bool load(DocSession& d, QString* neden = nullptr);

    static void saveSnapshot(ProjectSessions* projeler, const QString& ad,
                             const DocSession& d);
    static bool loadSnapshot(ProjectSessions* projeler, const QString& ad,
                             DocSession& d);
    static QStringList snapshots(ProjectSessions* projeler);
};
