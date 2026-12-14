#pragma once
#include <QObject>
#include <QString>
#include <QStringList>
#include <functional>

class CollabSession;
class CodeEditor;
class QTimer;
class QWidget;

// Ikinci asama: isbirligi mantigi MainWindow'dan ayrildi.
// Sinif MainWindow'u tanimaz; ihtiyaci olan UI islemleri geri cagirmayla
// enjekte edilir (test edilebilir, bagimliligi tek yonlu).
class CollabController : public QObject {
    Q_OBJECT
public:
    struct Ui {
        std::function<void(int, const QString&)> toast; // 0 bilgi 1 basari 2 uyari 3 hata
        std::function<void(const QString&)> setStatus;
        std::function<CodeEditor*()> currentEditor;
        std::function<QWidget*()> dialogParent;
        // Depo işbirliği: kök, açık dosya yolu ve güvenli yazma.
        std::function<QString()> root;
        std::function<QString()> currentFilePath;
        std::function<bool(const QString&, const QString&)> writeFile;
    };

    explicit CollabController(Ui ui, QObject* parent = nullptr);

    CollabSession* session();
    bool isActive() const;
    QStringList peers() const;

    // Yeni sekme acildiginda metin/imlec sinyallerini baglar.
    void attachEditor(CodeEditor* e);

    // Kullanici eylemleri (eski MainWindow yuvalarinin yerine).
    void host();
    void join();
    void leave();

    // Oturum sinyallerinden gelen isler.
    void renderPeerCursors();
    void applyText(const QString& text);
    void applyTextYol(const QString& text, const QString& yol);

    // Açık dosyanın köke göreli yolunu eşlere duyur (depo işbirliği).
    void paylasDosya();
    // Kökteki dosyaları tara (ev sahibi).
    QStringList kokDosyalar() const;
    // Eş ten listeyi ister (bağlanınca).
    void istekListe();
    void istekDosya(const QString& yol);
    // Acik dosyanin kilidini ac/kapat (baska biri kilitlediyse uyarir).
    void kilitDegistir();
    QString kullaniciAdi() const;

signals:
    void dosyaGeldi(const QString& yol);
    void dosyaListesi(const QStringList& ogeler, const QString& kok);
    void dosyaIcerik(const QString& yol, const QString& icerik);
    void cakismaUyarisi(const QString& dosya);
    void kilitDegisti(const QString& yol, const QString& kullanici, bool acik);

private:
    void publishEdit();
    void publishCursor();

    Ui m_ui;
    CollabSession* m_session = nullptr;
    bool m_applying = false;
    QTimer* m_cursorTimer = nullptr;
};
