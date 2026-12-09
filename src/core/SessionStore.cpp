#include "SessionStore.h"
#include "SettingsManager.h"
#include "Stability.h"
#include <QSettings>

bool SessionStore::ayni(const DocSession& a, const DocSession& b) {
    return a.root == b.root && a.files == b.files && a.cursors == b.cursors &&
           a.files2 == b.files2 && a.cursors2 == b.cursors2 && a.folds == b.folds &&
           a.active == b.active && a.active2 == b.active2;
}

void SessionStore::save(const DocSession& d, ProjectSessions* projeler) {
    AppSettings s = SettingsManager::instance().load();
    s.lastRoot = d.root;
    s.sessionFiles = d.files;
    s.sessionCursors = d.cursors;
    s.sessionFiles2 = d.files2;
    s.sessionCursors2 = d.cursors2;
    s.sessionFolds = d.folds;
    s.sessionActive = d.active;
    s.sessionActive2 = d.active2;
    SettingsManager::instance().save(s);
    // Stage 31: oturum bütünlük mührü
    QSettings q("Verso", "VersoCoder");
    q.setValue("session/sha",
               Stability::shaData((s.sessionFiles + s.sessionCursors + s.sessionFiles2 +
                                   s.sessionCursors2 + s.sessionFolds)
                                      .join("\n")
                                      .toUtf8()));
    if (projeler && !d.root.isEmpty())
        projeler->save(ProjectSessions::projectKey(d.root), d);
}

bool SessionStore::load(DocSession& d, QString* neden) {
    AppSettings s = SettingsManager::instance().load();
    if (!s.restoreSession) return false;
    // Stage 31: mühür tutmuyorsa güvenli kip (geri yükleme yok)
    QSettings q("Verso", "VersoCoder");
    const QString expect = q.value("session/sha").toString();
    const QString actual = Stability::shaData(
        (s.sessionFiles + s.sessionCursors + s.sessionFiles2 + s.sessionCursors2 +
         s.sessionFolds)
            .join("\n")
            .toUtf8());
    if (!expect.isEmpty() && expect != actual) {
        if (neden)
            *neden = QStringLiteral(
                "Oturum dosyası bozuk — güvenli kipte açıldı (sekmeler geri yüklenmedi)");
        return false;
    }
    d.root = s.lastRoot;
    d.files = s.sessionFiles;
    d.cursors = s.sessionCursors;
    d.active = s.sessionActive;
    d.files2 = s.sessionFiles2;
    d.cursors2 = s.sessionCursors2;
    d.active2 = s.sessionActive2;
    d.folds = s.sessionFolds;
    return true;
}

void SessionStore::saveSnapshot(ProjectSessions* projeler, const QString& ad,
                                const DocSession& d) {
    if (projeler) projeler->save(ProjectSessions::snapshotKey(ad), d);
}

bool SessionStore::loadSnapshot(ProjectSessions* projeler, const QString& ad,
                                DocSession& d) {
    return projeler && projeler->load(ProjectSessions::snapshotKey(ad), d);
}

QStringList SessionStore::snapshots(ProjectSessions* projeler) {
    return projeler ? projeler->snapshots() : QStringList();
}
