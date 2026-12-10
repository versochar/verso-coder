#include "ToastManager.h"
#include "Animator.h"
#include <QEvent>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPointer>
#include <QTimer>
#include <QVBoxLayout>

ToastManager& ToastManager::instance() {
    static ToastManager m;
    return m;
}

ToastManager::ToastManager(QObject* parent) : QObject(parent) {}

QString ToastManager::typeString(ToastType t) {
    switch (t) {
    case ToastType::Success: return "success";
    case ToastType::Warning: return "warning";
    case ToastType::Error:   return "error";
    default:                 return "info";
    }
}

void ToastManager::attach(QWidget* hostWindow) {
    if (!hostWindow) return;
    if (m_host == hostWindow) return;
    if (m_host) m_host->removeEventFilter(this);
    m_host = hostWindow;
    m_host->installEventFilter(this);

    m_overlay = new QWidget(m_host);
    m_overlay->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_overlay->setAttribute(Qt::WA_NoSystemBackground);
    m_lay = new QVBoxLayout(m_overlay);
    m_lay->setContentsMargins(0, 0, 14, 14);
    m_lay->setSpacing(8);
    m_lay->addStretch(1); // alttaki toast'lar sağ-alta yaslanır
    onHostResized();
}

void ToastManager::onHostResized() {
    if (!m_host || !m_overlay) return;
    m_overlay->setGeometry(m_host->rect());
    m_overlay->update(); // eski pikseller kalmasin (buyutunce iki renk gorunuyordu)
}

int ToastManager::visibleCount() const {
    return m_overlay ? int(m_overlay->findChildren<QFrame*>(QString(), Qt::FindDirectChildrenOnly).size())
                     : 0;
}

void ToastManager::show(ToastType type, const QString& message, int ms) {
    if (!m_host || !m_overlay || message.trimmed().isEmpty()) return;
    // Stage 28: geçmişe kaydet (tekrarları üste taşı)
    {
        const QString h = QString("[%1] %2").arg(typeString(type), message.left(200));
        m_history.removeAll(h);
        m_history.prepend(h);
        while (m_history.size() > 50) m_history.removeLast();
    }
    // Aynı mesaj görünüyorsa: yenisini ekleme, süresini tazele
    if (m_aktif && m_aktif->property("toastText").toString() == message) {
        if (QTimer* life = m_aktif->findChild<QTimer*>()) life->start(ms);
        return;
    }
    // Kuyrukta aynı mesaj varsa yineleme
    for (const Bekleyen& b : m_kuyruk)
        if (b.mesaj == message) return;
    if (m_aktif) {
        // Üst üste binme yerine sıraya gir (küçük pencerede de okunur kalır)
        if (m_kuyruk.size() < 20) m_kuyruk.append({type, message, ms});
        return;
    }
    goster(type, message, ms);
}

void ToastManager::goster(ToastType type, const QString& message, int ms) {
    auto* toast = new QFrame(m_overlay);
    toast->setObjectName("toast");
    toast->setAttribute(Qt::WA_StyledBackground, true); // QSS zemini tek parca boyansin
    toast->setProperty("severity", typeString(type));
    toast->setProperty("toastText", message);
    auto* row = new QHBoxLayout(toast);
    row->setContentsMargins(12, 8, 14, 8);
    row->setSpacing(8);
    auto* dot = new QLabel("●", toast);
    dot->setObjectName("toastDot");
    auto* text = new QLabel(message, toast);
    text->setObjectName("toastText");
    text->setAttribute(Qt::WA_TranslucentBackground);
    text->setWordWrap(true);
    text->setMaximumWidth(340);
    row->addWidget(dot);
    row->addWidget(text, 1);
    m_aktif = toast;

    auto* life = new QTimer(toast);
    life->setSingleShot(true);
    connect(life, &QTimer::timeout, this, [this, toast]() {
        QPointer<QFrame> guard(toast);
        Animator::fadeOut(toast, 140, [this, guard]() {
            if (!guard) return;
            m_lay->removeWidget(guard);
            guard->deleteLater();
            if (m_aktif == guard) m_aktif = nullptr;
            QTimer::singleShot(120, this, [this]() { sonraki(); });
        });
    });
    m_lay->addWidget(toast);
    toast->adjustSize();
    Animator::slideDownIn(toast, 180);
    life->start(ms);
}

void ToastManager::sonraki() {
    if (m_aktif || m_kuyruk.isEmpty()) return;
    const Bekleyen b = m_kuyruk.takeFirst();
    goster(b.tur, b.mesaj, b.ms);
}

void ToastManager::dismissAll() {
    m_kuyruk.clear();
    m_aktif = nullptr;
    if (!m_overlay) return;
    const auto toasts = m_overlay->findChildren<QFrame*>(QString(), Qt::FindDirectChildrenOnly);
    for (QFrame* t : toasts) {
        m_lay->removeWidget(t);
        t->deleteLater();
    }
}

bool ToastManager::eventFilter(QObject* o, QEvent* e) {
    if (o == m_host && (e->type() == QEvent::Resize || e->type() == QEvent::Show))
        onHostResized();
    return QObject::eventFilter(o, e);
}
