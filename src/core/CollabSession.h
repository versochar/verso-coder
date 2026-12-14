#pragma once
#include "CollabMerge.h"
#include <QAbstractSocket>
#include <QMap>
#include <QObject>

class QWebSocket;
class QWebSocketServer;

// Stage 18: canlı işbirliği oturumu — ev sahibi (server) ya da eş (client).
// Aktif belge metni + imleçler paylaşılır; roller: "host" | "peer" | "guest".
class CollabSession : public QObject {
    Q_OBJECT
public:
    explicit CollabSession(QObject* parent = nullptr);
    ~CollabSession() override;

    bool isActive() const { return m_active; }
    QString role() const { return m_role; }
    QString userName() const { return m_user; }
    QStringList peers() const { return m_cursors.keys(); }
    // Eş imleçleri: kullanıcı → (satır, sütun)
    QMap<QString, QPair<int, int>> cursors() const { return m_cursors; }
    int revision() const { return m_rev; }

    // Ev sahipliği: port dinle (0 = rastgele) → gerçek port döner, hata -1
    int host(const QString& user, quint16 port = 0);
    // Katıl: ws://host:port (zamanuyumsuz — bağlanınca activeChanged(true))
    bool join(const QString& url, const QString& user);
    void leave();
    // Ön-paylaşımlı anahtar: boş = şifresiz (eski davranış). Doluysa tüm
    // trafik ChaCha20+HMAC zarfında gider; anahtarsız/yanlış eş düşer.
    // Davet adresi anahtarı parçada taşır: ws://host:port#anahtar
    void setKey(const QString& password);
    bool hasKey() const { return !m_key.isEmpty(); }

    // Giden: belge metni değişti (yerel diff → yayın)
    void publishText(const QString& newText);
    // Aktif dosya değişti: birleştirme tabanını o dosyaya sıfırla.
    void setAktifDosya(const QString& yol, const QString& text);
    // Çok dosyalı işbirliği: herhangi bir dosyanın içeriğini eşlere gönderir.
    void publishIcerik(const QString& yol, const QString& text);
    // Geçerli tabanı eşlere gönder (dosya değişiminde).
    void syncGonder();
    void setBaseText(const QString& text); // rev sıfırla (dosya açılışı)
    void publishCursor(int line, int col);
    void publishTerm(const QString& chunk); // terminal yayını (host)
    // Depo işbirliği: aktif dosyanın köke göreli yolu eşlere duyurulur.
    void publishDosya(const QString& yol);
    // Dosya kilidi: ayni dosyada ayni anda yazmayi onlemek icin isaret.
    void publishKilit(const QString& yol, bool acik);
    QString kilitleyen(const QString& yol) const { return m_kilitler.value(yol); }
    // Kökteki dosyaların göreli listesini yayınla (ev sahibi).
    void publishDosyaListesi(const QStringList& ogeler, const QString& kok);
    // Eşten listeyi ister (bağlanınca).
    void istekListe();
    // Eşten tek bir dosyayı ister.
    void istekDosya(const QString& yol);
    // İçerik yanıtını yayınlar (ev sahibi).
    void gonderDosya(const QString& yol, const QString& icerik);

signals:
    void activeChanged(bool on);
    void textMerged(const QString& text, const QString& fromUser);
    void textMergedYol(const QString& text, const QString& fromUser, const QString& yol);
    void cursorsChanged();
    void termChunk(const QString& user, const QString& chunk);
    void dosyaPaylasildi(const QString& yol);
    void kilitDegisti(const QString& yol, const QString& kullanici, bool acik);
    void dosyaListesi(const QStringList& ogeler, const QString& kok);
    void dosyaIstendi(const QString& yol);
    void dosyaIcerik(const QString& yol, const QString& icerik);
    void fileListRequested();
    void peerJoined(const QString& user);
    void peerLeft(const QString& user);
    void sessionError(const QString& msg);

private slots:
    void onNewConnection();
    void onConnected();
    void onTextMessage(const QString& text);
    void onClosed();
    void onWsError(QAbstractSocket::SocketError err);

private:
    void handleMessage(QWebSocket* from, const QJsonObject& msg);
    void broadcast(const QJsonObject& msg, QWebSocket* except = nullptr);
    void sendTo(QWebSocket* s, const QJsonObject& msg); // anahtar varsa mühürler
    QString m_user;
    QString m_role; // "", "host", "peer", "guest"
    bool m_active = false;
    int m_rev = 0;
    QString m_base; // son mutabık metin
    QString m_aktifYol; // ortak düzenlenen dosyanın köke göreli yolu
    QMap<QString, QString> m_tabanlar; // cok dosyalı: yol -> mutabık metin
    QMap<QString, int> m_revs;         // yol -> mutabık rev
    QMap<QString, QPair<int, int>> m_cursors;
    QMap<QString, QString> m_kilitler; // yol -> kullanici
    QWebSocketServer* m_server = nullptr;
    QList<QWebSocket*> m_socks;
    QMap<QWebSocket*, QString> m_sockUser; // Stage 49: ani kopuşta hayalet temizliği
    QWebSocket* m_client = nullptr; // peer/guest tarafı tek soket
    QString m_pendingUser;
    QByteArray m_key; // boş = şifresiz
    QSet<QWebSocket*> m_warned; // anahtar uyarısı verilen soketler (spam yok)
};
