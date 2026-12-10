#include "CollabController.h"
#include "CollabSession.h"
#include "../widgets/CodeEditor.h"
#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QClipboard>
#include <QInputDialog>
#include <QLineEdit>
#include <QTextCursor>
#include <QTextEdit>
#include <QTimer>
#include <QWidget>
#include <algorithm>
#include <utility>

CollabController::CollabController(Ui ui, QObject* parent)
    : QObject(parent), m_ui(std::move(ui)) {
    // Imlec yayini kisik: her hareketten sonra 500 ms sessizlik bekle.
    m_cursorTimer = new QTimer(this);
    m_cursorTimer->setSingleShot(true);
    m_cursorTimer->setInterval(500);
    connect(m_cursorTimer, &QTimer::timeout, this, &CollabController::publishCursor);
}

CollabSession* CollabController::session() {
    if (!m_session) {
        m_session = new CollabSession(this);
        connect(m_session, &CollabSession::peerJoined, this, [this](const QString& u) {
            m_ui.toast(0, QString("%1 katıldı").arg(u));
            m_ui.setStatus(QString("Birlikte: %1").arg(peers().join(", ")));
        });
        connect(m_session, &CollabSession::peerLeft, this, [this](const QString& u) {
            m_ui.toast(0, QString("%1 ayrıldı").arg(u));
            renderPeerCursors();
        });
        connect(m_session, &CollabSession::cursorsChanged, this,
                &CollabController::renderPeerCursors);
        connect(m_session, &CollabSession::textMerged, this, &CollabController::applyText);
        connect(m_session, &CollabSession::sessionError, this,
                [this](const QString& m) { m_ui.toast(2, m); });
        connect(m_session, &CollabSession::activeChanged, this, [this](bool on) {
            if (!on) renderPeerCursors();
        });
        connect(m_session, &CollabSession::dosyaPaylasildi, this,
                [this](const QString& yol) { emit dosyaGeldi(yol); });
    }
    return m_session;
}

bool CollabController::isActive() const {
    return m_session && m_session->isActive();
}

QStringList CollabController::peers() const {
    if (!m_session || !m_session->isActive()) return {};
    return m_session->peers();
}

void CollabController::attachEditor(CodeEditor* e) {
    if (!e) return;
    connect(e, &QPlainTextEdit::textChanged, this, &CollabController::publishEdit);
    connect(e, &QPlainTextEdit::cursorPositionChanged, this, [this]() {
        if (isActive() && !m_cursorTimer->isActive()) m_cursorTimer->start();
    });
}

void CollabController::host() {
    CollabSession* c = session();
    if (c->isActive()) {
        m_ui.toast(1, "Zaten bir oturumdasın (önce ayrıl).");
        return;
    }
    QWidget* parent = m_ui.dialogParent();
    const QString user = QInputDialog::getText(parent, "Oturum Barındır", "Adın:");
    if (user.trimmed().isEmpty()) return;
    bool ok = false;
    const QString key =
        QInputDialog::getText(parent, "Oturum Barındır",
                              "Anahtar (boş = şifresiz; davetlilere verilir):",
                              QLineEdit::Password, QString(), &ok);
    if (!ok) return;
    const int port = c->host(user.trimmed());
    if (port <= 0) {
        m_ui.toast(3, "Oturum açılamadı.");
        return;
    }
    if (CodeEditor* e = m_ui.currentEditor()) c->setBaseText(e->toPlainText());
    QString url = QString("ws://<bu-bilgisayar>:%1").arg(port);
    if (!key.isEmpty()) {
        c->setKey(key);
        url += "#" + key;
    }
    QApplication::clipboard()->setText(url);
    m_ui.toast(0, QString("Oturum açık (port %1%2) — adres panoda, davetlilerle paylaş.")
                      .arg(port)
                      .arg(key.isEmpty() ? "" : ", 🔒 şifreli"));
    m_ui.setStatus(QString("Birlikte (evsahibi, port %1%2)")
                       .arg(port)
                       .arg(key.isEmpty() ? "" : ", 🔒"));
}

void CollabController::join() {
    CollabSession* c = session();
    if (c->isActive()) {
        m_ui.toast(1, "Zaten bir oturumdasın (önce ayrıl).");
        return;
    }
    QWidget* parent = m_ui.dialogParent();
    const QString url = QInputDialog::getText(
        parent, "Oturuma Katıl", "Adres (ws://bilgisayar:port[#anahtar]):");
    if (url.trimmed().isEmpty()) return;
    const QString user = QInputDialog::getText(parent, "Oturuma Katıl", "Adın:");
    if (user.trimmed().isEmpty()) return;
    if (!c->join(url.trimmed(), user.trimmed()))
        m_ui.toast(3, "Katılınamadı.");
    else
        m_ui.setStatus("Birlikte: bağlanıyor...");
}

void CollabController::leave() {
    if (!isActive()) return;
    m_session->leave();
    renderPeerCursors();
    m_ui.setStatus("Birlikte: kapalı");
    m_ui.toast(1, "Oturumdan ayrıldın.");
}

void CollabController::renderPeerCursors() {
    CodeEditor* e = m_ui.currentEditor();
    if (!e) return;
    QList<QTextEdit::ExtraSelection> sel = e->extraSelections();
    // Eski es imleclerini temizle (kullanicinin secimleri korunur)
    sel.erase(std::remove_if(sel.begin(), sel.end(),
                             [](const QTextEdit::ExtraSelection& s) {
                                 return s.format.property(QTextFormat::UserProperty + 41).isValid();
                             }),
              sel.end());
    if (isActive()) {
        static const QStringList colors = {"#ff6b6b", "#4ec9b0", "#cca700",
                                           "#9d7bff", "#4aa8ff"};
        int i = 0;
        const auto curs = m_session->cursors();
        for (auto it = curs.constBegin(); it != curs.constEnd(); ++it, ++i) {
            QTextCursor c(e->document());
            const int block = qBound(0, it.value().first - 1, e->blockCount() - 1);
            c.movePosition(QTextCursor::NextBlock, QTextCursor::MoveAnchor, block);
            c.movePosition(QTextCursor::Right, QTextCursor::MoveAnchor,
                           qMax(0, it.value().second - 1));
            QTextEdit::ExtraSelection xs;
            xs.cursor = c;
            xs.format.setBackground(QColor(colors.at(i % colors.size())));
            xs.format.setProperty(QTextFormat::UserProperty + 41, it.key());
            xs.format.setToolTip(it.key());
            sel << xs;
        }
    }
    e->setExtraSelections(sel);
}

void CollabController::applyText(const QString& text) {
    CodeEditor* e = m_ui.currentEditor();
    if (!e || m_applying) return;
    // Imleci korumaya calisarak uygula
    QTextCursor c = e->textCursor();
    const int pos = c.position();
    m_applying = true;
    e->setPlainText(text);
    c = e->textCursor();
    c.setPosition(qBound(0, pos, e->document()->characterCount() - 1));
    e->setTextCursor(c);
    m_applying = false;
    if (m_session) m_session->setBaseText(text);
    // Depo işbirliği: birleşen metni diske de yaz ki eşin kopyası güncel kalsın.
    if (m_ui.writeFile && !e->filePath().isEmpty()) m_ui.writeFile(e->filePath(), text);
}

void CollabController::paylasDosya() {
    if (!isActive() || !m_ui.currentFilePath || !m_ui.root) return;
    const QString yol = m_ui.currentFilePath();
    const QString kok = m_ui.root();
    if (yol.isEmpty() || kok.isEmpty()) return;
    const QString rel = QDir(kok).relativeFilePath(yol);
    if (!rel.isEmpty() && !rel.startsWith("..")) m_session->publishDosya(rel);
}

void CollabController::publishEdit() {
    if (!isActive() || m_applying) return;
    if (CodeEditor* e = m_ui.currentEditor()) m_session->publishText(e->toPlainText());
}

void CollabController::publishCursor() {
    if (!isActive()) return;
    if (CodeEditor* e = m_ui.currentEditor()) {
        const QTextCursor c = e->textCursor();
        m_session->publishCursor(c.blockNumber() + 1, c.columnNumber() + 1);
    }
}
