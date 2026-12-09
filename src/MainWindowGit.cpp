// MainWindowGit.cpp — MainWindow'un git dilimi.
// Davranis degismedi: yalnizca MainWindow.cpp'den tasindi.

#include "MainWindow.h"
#include "MainWindowIncludes.h"


// Stage 25: staged diff'e AI kod incelemesi
void MainWindow::reviewStagedDiff() {
    if (m_root.isEmpty()) return;
    runProcessAsync("git", {"diff", "--cached", "--no-color"}, m_root,
                    [this](int code, const QString& out, const QString&) {
        if (code != 0) { toast(3, "git diff zaman aşımı"); return; }
        const QString diff = out.trimmed();
    if (diff.isEmpty()) { toast(0, "Staged değişiklik yok (önce Stage yapın)"); return; }
    askAiTask(int(AiTask::Review), "Titiz kod inceleme asistanı. Kısa, maddeli, Türkçe yaz.",
          "Aşağıdaki staged diff'i incele: hata riski, kenar durumları, stil. "
          "Varsa en kritik 5 madde; yoksa 'Temiz ✓'.\n```diff\n" + diff.left(12000) + "\n```",
          QJsonObject(), [this](QString reply, QString err) {
              if (!err.isEmpty()) toast(3, "AI hatası: " + err.left(120));
              else m_status->setText("İnceleme hazır — AI paneline bakın");
              Q_UNUSED(reply);
          });
    });
}

void MainWindow::refreshGitBranch() {
    if (!m_chipGit) return;
    auto* p = new QProcess(this);
    p->setWorkingDirectory(m_root);
    // Stage 46: QPointer koruması — yıkım sırasında biten süreç asılı
    // etikete yazıyordu (m_chipGit ham gösterge, null değil dangling olur).
    QPointer<QLabel> chip = m_chipGit;
    connect(p, &QProcess::finished, this, [this, p, chip](int code, QProcess::ExitStatus) {
        p->deleteLater();
        if (!chip) return;
        QLabel* m_chipGit = chip;
        if (code != 0) {
            m_chipGit->setText("—");
            m_chipGit->setToolTip("Git deposu değil");
            return;
        }
        const QString b = QString::fromUtf8(p->readAllStandardOutput()).trimmed();
        m_chipGit->setText("⑂ " + (b.isEmpty() ? QString("detached") : b));
    });
    p->start("git", {"rev-parse", "--abbrev-ref", "HEAD"});
}

// --- Stage 6: git diff görüntüleme ---
static void repoDiffGoster(QWidget* ebeveyn, GitPanel* panel, const QString& top,
                           const QString& rel, const QString& diff) {
    DiffDialog d(ebeveyn);
    d.setRepoDiff(top, diff, diff.contains("+++ b/"));
    d.exec();
    if (panel) panel->refresh();
}

void MainWindow::diffPath(const QString& path) {
    runProcessAsync("git", {"rev-parse", "--show-toplevel"}, m_root,
                    [this, path](int code, const QString& out, const QString&) {
        const QString top = out.trimmed();
        if (code != 0 || top.isEmpty()) {
            m_status->setText("Git deposu bulunamadı.");
            return;
        }
        const QString rel = QDir(top).relativeFilePath(path);
        runProcessAsync("git", {"diff", "--no-color", "--no-ext-diff", "--", rel}, m_root,
                        [this, top, rel](int, const QString& d1, const QString&) {
            if (!d1.trimmed().isEmpty()) { repoDiffGoster(this, m_git, top, rel, d1); return; }
            runProcessAsync("git", {"diff", "--no-color", "--cached", "--", rel}, m_root,
                            [this, top, rel](int, const QString& d2, const QString&) {
                if (d2.trimmed().isEmpty()) {
                    m_status->setText("Fark yok: " + rel);
                    return;
                }
                repoDiffGoster(this, m_git, top, rel, d2);
            });
        });
    });
}

void MainWindow::diffExternal(const QString& fileA, const QString& fileB,
                              const QString& title) {
    runProcessAsync("git", {"diff", "--no-color", "--no-index", "--", fileA, fileB},
                    QString(), [this, title](int, const QString& out, const QString&) {
        if (out.trimmed().isEmpty()) { m_status->setText("Fark yok."); return; }
        DiffDialog d(this);
        d.setExternalDiff(out, title);
        d.exec();
    });
}

void MainWindow::onPathRenamed(const QString& oldPath, const QString& newPath) {
    for (CodeEditor* e : allEditors()) {
        QString p = e->filePath();
        if (p == oldPath) {
            e->setFilePath(newPath);
            // sekme metnini güncelle
            for (QTabWidget* t : {m_tabs, m_tabs2})
                for (int i = 0; i < t->count(); ++i)
                    if (t->widget(i) == e) {
                        t->setTabText(i, QFileInfo(newPath).fileName());
                        t->setTabToolTip(i, newPath);
                    }
            m_diags.remove(oldPath);
            m_spellDiags.remove(oldPath);
            refreshProblemView();
            teardownLsp(oldPath);
            if (!newPath.isEmpty()) setupLspFor(newPath, e->toPlainText());
        } else if (p.startsWith(oldPath + "/")) {
            e->setFilePath(newPath + p.mid(oldPath.length()));
        }
    }
    saveSession();
}

void MainWindow::refreshGitMarks(CodeEditor* e) {
    if (!e) return;
    const QString path = e->filePath();
    if (path.isEmpty() || e->previewMode()) {
        e->setGitMarks({});
        return;
    }
    QFileInfo fi(path);
    QProcess p(this);
    p.setWorkingDirectory(fi.absolutePath());
    p.start("git", {"diff", "HEAD", "-U0", "--no-color", "--", fi.fileName()});
    if (!p.waitForFinished(3000) || p.exitCode() != 0) {
        e->setGitMarks({});
        if (e == currentEditor()) m_minimap->setDiffMarks({});
        return;
    }
    const QMap<int, char> marks =
        DiffGutter::changedLines(QString::fromUtf8(p.readAllStandardOutput()));
    e->setGitMarks(marks);
    if (e == currentEditor()) m_minimap->setDiffMarks(marks);
}

// Stage 28: importları düzenle (source.organizeImports, doğrudan uygula)
void MainWindow::organizeImports() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->isReady()) {
        m_status->setText("Sunucu hazır değil.");
        return;
    }
    QTextCursor cur = e->textCursor();
    c->requestCodeAction(e->filePath(), 0, 0,
                         e->document()->blockCount(), 0,
                         {"source.organizeImports"},
                         [this, e, c](QJsonObject res) {
                             const QList<CodeActionItem> items = CodeActionList::parse(res);
                             const CodeActionItem* pick = nullptr;
                             for (const CodeActionItem& it : items)
                                 if (it.hasEdit || it.kind == "source.organizeImports") {
                                     pick = &it;
                                     break;
                                 }
                             if (!pick) {
                                 m_status->setText("Düzenlenecek import yok.");
                                 return;
                             }
                             // Ham yanıttan WorkspaceEdit uygula
                             QJsonObject raw = pick->raw;
                             QJsonObject edit = raw["edit"].toObject();
                             bool applied = false;
                             // changes: {uri: [TextEdit]}
                             const QJsonObject changes = edit["changes"].toObject();
                             for (auto it = changes.constBegin();
                                  it != changes.constEnd() && !applied; ++it) {
                                 const QString fp = LspClient::uriToPath(it.key());
                                 QList<LspTextEdit> edits =
                                     TextEdits::parseArray(it.value().toArray(), fp);
                                 if (edits.isEmpty()) continue;
                                 if (fp == e->filePath()) {
                                     e->setPlainText(TextEdits::apply(e->toPlainText(), edits));
                                     pushDocToLsp(e);
                                 } else {
                                     QFile f(fp);
                                     if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
                                         const QString t = QString::fromUtf8(f.readAll());
                                         f.close();
                                         if (f.open(QIODevice::WriteOnly | QIODevice::Text |
                                                    QIODevice::Truncate))
                                             f.write(TextEdits::apply(t, edits).toUtf8());
                                     }
                                 }
                                 applied = true;
                             }
                             // command-only eylemse sunucuya ilet
                             if (!applied) {
                                 const QJsonObject cmd = raw["command"].toObject();
                                 if (!cmd.isEmpty() && c) {
                                     c->request("workspace/executeCommand", cmd, nullptr);
                                     applied = true;
                                 }
                             }
                             toast(applied ? 1 : 0, applied ? "Importlar düzenlendi."
                                                             : "Uygulanabilir düzenleme yok.");
                         });
}

// Stage 28: git dosya geçmişi + etiketler
void MainWindow::showGitHistory() {
    CodeEditor* e = currentEditor();
    const QString path = e ? e->filePath() : QString();
    if (path.isEmpty()) { toast(0, "Önce dosya açın"); return; }
    auto* d = new GitHistoryDialog(m_root, path, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

// Stage 30: çakışmalı dosyayı birleştirme düzenleyicisinde aç
void MainWindow::openMergeEditor() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    if (MergeParse::find(e->toPlainText()).isEmpty()) {
        toast(0, "Çakışma işareti yok");
        return;
    }
    auto* d = new MergeEditorDialog(e->filePath(), e->toPlainText(), this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &QDialog::accepted, this, [this, e, d]() {
        e->setPlainText(d->resolvedText());
        e->document()->setModified(true);
        pushDocToLsp(e);
        toast(1, "Birleştirme uygulandı");
    });
    d->show();
}

void MainWindow::showGitTags() {
    if (m_root.isEmpty()) return;
    auto* d = new GitTagsDialog(m_root, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

void MainWindow::showWorktreeDialog() {
    if (m_root.isEmpty()) {
        toast(0, "Önce bir klasör açın");
        return;
    }
    auto* d = new WorktreeDialog(m_root, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

void MainWindow::hunkMenuAtCursor() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty() || e->isRemote()) return;
    const int line1 = e->textCursor().blockNumber() + 1;
    const auto marks = e->gitMarks();
    if (!marks.contains(line1)) {
        m_status->setText("İmleç satırında değişiklik yok.");
        return;
    }
    QFileInfo fi(e->filePath());
    QProcess p(this);
    p.setWorkingDirectory(fi.absolutePath());
    p.start("git", {"diff", "--no-color", "-U3", "--", fi.fileName()});
    if (!p.waitForFinished(8000) || p.exitCode() != 0) return;
    const QString diff = QString::fromUtf8(p.readAllStandardOutput());
    const auto files = DiffEngine::parseUnified(diff);
    if (files.isEmpty()) return;
    const FileDiff& fd = files.first();
    int pick = -1;
    for (int i = 0; i < fd.hunks.size(); ++i) {
        const DiffHunk& h = fd.hunks[i];
        if (line1 >= h.newStart && line1 < h.newStart + qMax(1, h.newCount)) {
            pick = i;
            break;
        }
    }
    if (pick < 0) {
        m_status->setText("Hunk bulunamadı.");
        return;
    }
    QMenu m(this);
    m.addAction(QString("Farkı göster (%1 satır)").arg(fd.hunks[pick].lines.size()),
                [this, fi, diff]() {
                    DiffDialog d(this);
                    d.setRepoDiff(fi.absolutePath(), diff, false);
                    d.exec();
                    if (auto* ce = currentEditor()) refreshGitMarks(ce);
                });
    m.addAction("Hunk'u geri al", [this, e, fi, fd, pick]() {
        snapshotEditor(e);
        QProcess gp(this);
        gp.setWorkingDirectory(fi.absolutePath());
        gp.start("git", {"apply", "-R", "--unidiff-zero", "-"});
        gp.write(DiffEngine::buildPatch(fd, {pick}).toUtf8());
        gp.closeWriteChannel();
        gp.waitForFinished(8000);
        if (gp.exitCode() != 0) {
            toast(3, "Geri alma başarısız: "
                         + QString::fromUtf8(gp.readAllStandardError()).left(120));
            return;
        }
        e->reloadFromDisk();
        refreshGitMarks(e);
        toast(1, "Hunk geri alındı.");
    });
    m.addAction("Hunk'u stage'le", [this, e, fi, fd, pick]() {
        QProcess gp(this);
        gp.setWorkingDirectory(fi.absolutePath());
        gp.start("git", {"apply", "--cached", "--unidiff-zero", "-"});
        gp.write(DiffEngine::buildPatch(fd, {pick}).toUtf8());
        gp.closeWriteChannel();
        gp.waitForFinished(8000);
        if (gp.exitCode() != 0) {
            toast(3, "Stage başarısız: "
                         + QString::fromUtf8(gp.readAllStandardError()).left(120));
            return;
        }
        refreshGitMarks(e);
        toast(1, "Hunk stage'lendi.");
    });
    m.exec(QCursor::pos());
}
