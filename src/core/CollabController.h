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

private:
    void publishEdit();
    void publishCursor();

    Ui m_ui;
    CollabSession* m_session = nullptr;
    bool m_applying = false;
    QTimer* m_cursorTimer = nullptr;
};
