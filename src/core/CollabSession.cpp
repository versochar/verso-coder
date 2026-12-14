#include "CollabSession.h"
#include "CollabMerge.h"
#include <QJsonArray>
#include "CollabCrypt.h"
#include <QHostAddress>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSet>
#include <QUrl>
#include <QtWebSockets/QWebSocket>
#include <QtWebSockets/QWebSocketServer>
#include <QJsonObject>

CollabSession::CollabSession(QObject* parent) : QObject(parent) {}

CollabSession::~CollabSession() { leave(); }

int CollabSession::host(const QString& user, quint16 port) {
    leave();
    m_server = new QWebSocketServer("verso-collab", QWebSocketServer::NonSecureMode,
                                    this);
    if (!m_server->listen(QHostAddress::Any, port)) {
        emit sessionError("Dinlenemedi: " + m_server->errorString());
        m_server->deleteLater();
        m_server = nullptr;
        return -1;
    }
    m_user = user.trimmed().isEmpty() ? "evsahibi" : user.trimmed();
    m_role = "host";
    m_active = true;
    m_rev = 0;
    connect(m_server, &QWebSocketServer::newConnection, this,
            &CollabSession::onNewConnection);
    emit activeChanged(true);
    return m_server->serverPort();
}

bool CollabSession::join(const QString& url, const QString& user) {
    leave();
    QUrl u(url.trimmed());
    const QString anahtar = u.fragment(QUrl::FullyDecoded);
    u.setFragment(QString()); // parça tele gitmez
    if (!anahtar.isEmpty()) setKey(anahtar);
    m_pendingUser = user.trimmed().isEmpty() ? "misafir" : user.trimmed();
    m_client = new QWebSocket(QString(), QWebSocketProtocol::VersionLatest, this);
    connect(m_client, &QWebSocket::connected, this, &CollabSession::onConnected);
    connect(m_client, &QWebSocket::textMessageReceived, this,
            &CollabSession::onTextMessage);
    connect(m_client, &QWebSocket::disconnected, this, &CollabSession::onClosed);
    connect(m_client, &QWebSocket::errorOccurred, this, &CollabSession::onWsError);
    m_client->open(u);
    return true;
}

void CollabSession::onConnected() {
    if (!m_client || m_active) return;
    m_user = m_pendingUser;
    m_role = "peer";
    m_active = true;
    m_rev = 0;
    sendTo(m_client, CollabMerge::makeHello(m_user, 0));
    emit activeChanged(true);
}

void CollabSession::onWsError(QAbstractSocket::SocketError err) {
    Q_UNUSED(err);
    if (m_active || !m_client) return;
    const QString e = m_client->errorString();
    m_client->deleteLater();
    m_client = nullptr;
    m_pendingUser.clear();
    emit sessionError("Bağlanılamadı: " + e);
}

void CollabSession::leave() {
    // close() sinyalleri eszamanli calistirabilir ve leave()'i yeniden
    // cagirabilir; isaretcileri kapatmadan once sahiplenip temizle.
    QWebSocket* istemci = m_client;
    m_client = nullptr;
    const QList<QWebSocket*> sunguler = m_socks;
    m_socks.clear();
    m_sockUser.clear();
    QWebSocketServer* sunucu = m_server;
    m_server = nullptr;
    if (istemci) {
        istemci->close();
        istemci->deleteLater();
    }
    for (QWebSocket* s : sunguler) {
        s->close();
        s->deleteLater();
    }
    if (sunucu) {
        sunucu->close();
        sunucu->deleteLater();
    }
    const bool was = m_active;
    m_active = false;
    m_role.clear();
    m_pendingUser.clear();
    m_cursors.clear();
    m_kilitler.clear();
    m_key.clear(); // oturum bitince anahtar düşer
    m_warned.clear();
    if (was) emit activeChanged(false);
}

void CollabSession::setBaseText(const QString& text) {
    m_base = text;
    m_rev = 0;
    m_tabanlar[m_aktifYol] = text;
    m_revs[m_aktifYol] = 0;
}

void CollabSession::setAktifDosya(const QString& yol, const QString& text) {
    m_aktifYol = yol;
    m_base = text;
    m_rev = 0;
    m_tabanlar[yol] = text;
    m_revs[yol] = 0;
}

void CollabSession::publishIcerik(const QString& yol, const QString& text) {
    if (!m_active || yol.isEmpty()) return;
    m_tabanlar[yol] = text;
    m_revs[yol] = 0;
    broadcast({{"t", "sync"}, {"text", text.left(1000000)}, {"rev", 0}, {"yol", yol}});
}

void CollabSession::syncGonder() {
    if (!m_active) return;
    broadcast({{"t", "sync"}, {"text", m_base.left(1000000)},
               {"rev", m_rev}, {"yol", m_aktifYol}});
}

void CollabSession::publishText(const QString& newText) {
    if (!m_active) return;
    const QString taban = m_tabanlar.value(m_aktifYol, m_base);
    const int rev = m_revs.value(m_aktifYol, m_rev) + 1;
    if (newText == taban) return;
    const auto ops = CollabMerge::diff(taban, newText);
    if (ops.isEmpty()) return;
    m_tabanlar[m_aktifYol] = newText;
    m_revs[m_aktifYol] = rev;
    m_base = newText;
    m_rev = rev;
    QJsonObject msg = CollabMerge::makeEdit(m_user, rev - 1, ops);
    msg["yol"] = m_aktifYol; // hangi dosyaya ait olduğu açık
    broadcast(msg);
}

void CollabSession::publishCursor(int line, int col) {
    if (!m_active) return;
    broadcast(CollabMerge::makeCursor(m_user, line, col));
}

void CollabSession::publishTerm(const QString& chunk) {
    if (!m_active || m_role != "host" || chunk.isEmpty()) return;
    broadcast({{"t", "term"}, {"user", m_user}, {"chunk", chunk.left(4000)}});
}

void CollabSession::publishDosya(const QString& yol) {
    if (!m_active || yol.isEmpty()) return;
    broadcast(CollabMerge::makeDosya(m_user, yol, m_rev));
}

void CollabSession::publishKilit(const QString& yol, bool acik) {
    if (!m_active || yol.isEmpty()) return;
    broadcast({{"t", "kilit"}, {"user", m_user}, {"yol", yol.left(4096)}, {"acik", acik}});
}

void CollabSession::publishDosyaListesi(const QStringList& ogeler, const QString& kok) {
    if (!m_active) return;
    broadcast(CollabMerge::makeListe(kok, ogeler, m_rev));
}

void CollabSession::istekListe() {
    if (m_active && m_role != "host") sendTo(m_client, CollabMerge::makeIstek(m_user));
}

void CollabSession::istekDosya(const QString& yol) {
    if (m_active && m_role != "host") sendTo(m_client, CollabMerge::makeFileReq(m_user, yol));
}

void CollabSession::gonderDosya(const QString& yol, const QString& icerik) {
    if (m_active && m_role == "host") broadcast(CollabMerge::makeFileData(yol, icerik));
}

void CollabSession::setKey(const QString& password) {
    m_key = password.isEmpty() ? QByteArray() : CollabCrypt::deriveKey(password);
}

void CollabSession::sendTo(QWebSocket* s, const QJsonObject& msg) {
    if (!s || !s->isValid()) return;
    if (hasKey()) {
        QString err;
        const QString zarf = CollabCrypt::seal(
            m_key, QString::fromUtf8(QJsonDocument(msg).toJson(QJsonDocument::Compact)),
            &err);
        if (zarf.isEmpty()) return;
        s->sendTextMessage(zarf);
        return;
    }
    s->sendTextMessage(QString::fromUtf8(QJsonDocument(msg).toJson()));
}

void CollabSession::broadcast(const QJsonObject& msg, QWebSocket* except) {
    if (m_role == "host") {
        for (QWebSocket* s : m_socks)
            if (s != except) sendTo(s, msg);
    } else if (m_client && m_client != except) {
        sendTo(m_client, msg);
    }
}

void CollabSession::onNewConnection() {
    QWebSocket* s = m_server ? m_server->nextPendingConnection() : nullptr;
    if (!s) return;
    connect(s, &QWebSocket::textMessageReceived, this,
            &CollabSession::onTextMessage);
    connect(s, &QWebSocket::disconnected, this, &CollabSession::onClosed);
    m_socks << s;
    // Yeni eşe güncel durumu gönder
    sendTo(s, QJsonObject{{"t", "sync"},
                          {"text", m_base.left(1000000)},
                          {"rev", m_rev},
                          {"yol", m_aktifYol}});
}

void CollabSession::onTextMessage(const QString& text) {
    QWebSocket* from = qobject_cast<QWebSocket*>(sender());
    if (hasKey()) {
        // Anahtarlı oturum: yalnız mühürlü ileti kabul edilir
        QString err;
        const QString acik = CollabCrypt::open(m_key, text, &err);
        if (acik.isEmpty()) {
            if (from && !m_warned.contains(from)) {
                m_warned << from;
                // Düz bye: sır içermez, eş nedenini görsün
                from->sendTextMessage(QString::fromUtf8(
                    QJsonDocument(QJsonObject{{"t", "bye"},
                                              {"user", "evsahibi"},
                                              {"why", "anahtar"}})
                        .toJson()));
                emit sessionError("Anahtar uyuşmayan bağlantı reddedildi.");
            }
            return;
        }
        QJsonDocument d = QJsonDocument::fromJson(acik.toUtf8());
        if (!d.isObject()) return;
        handleMessage(from, d.object());
        return;
    }
    QJsonDocument d = QJsonDocument::fromJson(text.toUtf8());
    if (!d.isObject()) return;
    handleMessage(from, d.object());
}

void CollabSession::onClosed() {
    QWebSocket* s = qobject_cast<QWebSocket*>(sender());
    if (s == m_client) {
        m_client = nullptr;
        if (!m_active) {
            // Henüz bağlanmadan kapandı (hata zaten onWsError ile bildirildi)
            m_pendingUser.clear();
            return;
        }
        leave();
        emit sessionError("Oturum kapandı.");
        return;
    }
    // Stage 49: ani kopuş (bye gelmeden) hayalet bırakmasın
    if (s && m_socks.removeOne(s)) {
        const QString u = m_sockUser.take(s);
        if (!u.isEmpty()) {
            if (m_cursors.remove(u)) emit cursorsChanged();
            emit peerLeft(u);
        }
        s->deleteLater();
    }
}

void CollabSession::handleMessage(QWebSocket* from, const QJsonObject& msg) {
    const QString t = msg.value("t").toString();
    if (!CollabMerge::validType(t)) return;
    const QString user = msg.value("user").toString().left(40);
    if (t == "hello") {
        if (!user.isEmpty() && user != m_user) {
            if (from) m_sockUser[from] = user;
            emit peerJoined(user);
            // Host: diğer eşlere de duyur
            if (m_role == "host") broadcast(msg, from);
        }
        return;
    }
    if (t == "cursor") {
        if (!user.isEmpty()) {
            if (from) m_sockUser[from] = user;
            m_cursors[user] = qMakePair(msg.value("line").toInt(),
                                        msg.value("col").toInt());
            emit cursorsChanged();
            if (m_role == "host") broadcast(msg, from);
        }
        return;
    }
    if (t == "term") {
        emit termChunk(user, msg.value("chunk").toString());
        return;
    }
    if (t == "dosya") {
        emit dosyaPaylasildi(msg.value("yol").toString());
        if (m_role == "host") broadcast(msg, from); // eşten eşe de ulaşsın
        return;
    }
    if (t == "kilit") {
        const QString yol = msg.value("yol").toString();
        const bool acik = msg.value("acik").toBool();
        if (yol.isEmpty()) return;
        if (acik) m_kilitler[yol] = user;
        else m_kilitler.remove(yol);
        emit kilitDegisti(yol, user, acik);
        if (m_role == "host") broadcast(msg, from);
        return;
    }
    if (t == "istek") {
        if (m_role == "host") emit fileListRequested(); // ev sahibi yanit verir
        return;
    }
    if (t == "fileReq") {
        if (m_role == "host") emit dosyaIstendi(msg.value("yol").toString());
        return;
    }
    if (t == "fileData") {
        emit dosyaIcerik(msg.value("yol").toString(), msg.value("icerik").toString());
        return;
    }
    if (t == "liste") {
        QStringList items;
        const QJsonArray a = msg.value("items").toArray();
        for (const QJsonValue& v : a) items << v.toString();
        emit dosyaListesi(items, msg.value("kok").toString());
        if (m_role == "host") broadcast(msg, from);
        return;
    }
    if (t == "bye") {
        if (m_cursors.remove(user)) emit cursorsChanged();
        for (auto it = m_kilitler.begin(); it != m_kilitler.end();) {
            if (it.value() == user) { emit kilitDegisti(it.key(), user, false); it = m_kilitler.erase(it); }
            else ++it;
        }
        emit peerLeft(user);
        if (msg.value("why").toString() == "anahtar")
            emit sessionError("Oturum anahtarı uyuşmadı.");
        if (m_role == "host") broadcast(msg, from);
        return;
    }
    if (t == "sync") {
        // Eş tarafı: ev sahibinin metnini olduğu gibi al (dosya bazlı)
        if (m_role != "host") {
            const QString yol = msg.value("yol").toString();
            const QString metin = msg.value("text").toString();
            const int rev = msg.value("rev").toInt();
            m_base = metin; m_rev = rev;
            if (!yol.isEmpty() || !m_aktifYol.isEmpty()) {
                const QString anahtar = !yol.isEmpty() ? yol : m_aktifYol;
                m_tabanlar[anahtar] = metin;
                m_revs[anahtar] = rev;
            }
            if (!yol.isEmpty()) emit textMergedYol(metin, "evsahibi", yol);
            else emit textMerged(m_base, "evsahibi");
        }
        return;
    }
    if (t == "edit") {
        const QString yol = msg.value("yol").toString();
        // Dosya alanlı eski istemcileri aktif dosya gibi ele al.
        // Yol bosken aktif dosya kabul edilir (eski akista testler bunu bekler).
        const QString hedef = yol.isEmpty() ? m_aktifYol : yol;
        const int base = msg.value("base").toInt();
        auto ops = CollabMerge::parseOps(msg);
        if (ops.isEmpty()) return;
        const int beklenen = m_revs.contains(hedef) ? m_revs.value(hedef) : m_rev;
        if (base == beklenen) {
            int nr = beklenen;
            const QString taban = m_tabanlar.value(hedef, m_base);
            const QString sonuc = CollabMerge::apply(taban, ops, {}, nr);
            m_tabanlar[hedef] = sonuc;
            m_revs[hedef] = nr;
            if (hedef == m_aktifYol) { m_base = sonuc; m_rev = nr; }
            if (!yol.isEmpty()) emit textMergedYol(sonuc, user, hedef);
            else emit textMerged(sonuc, user);
        } else {
            // Rev uyuşmazlığı: tam eşitlemeyi istek gönderene yolla
            if (m_role == "host" && from) {
                const QString taban = m_tabanlar.value(hedef, m_base);
                sendTo(from, QJsonObject{{"t", "sync"},
                                         {"text", taban.left(1000000)},
                                         {"rev", m_revs.value(hedef, m_rev)},
                                         {"yol", hedef}});
            }
        }
        if (m_role == "host") broadcast(msg, from);
        return;
    }
}
