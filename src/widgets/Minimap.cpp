#include "Minimap.h"
#include "../core/ThemeManager.h"
#include <QAbstractTextDocumentLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QPlainTextEdit>
#include <QRegularExpression>
#include <QScrollBar>
#include <QSet>
#include <QTextBlock>

Minimap::Minimap(QWidget* parent) : QWidget(parent) {
    setFixedWidth(88);
    setMinimumHeight(100);
    setMouseTracking(true);
}

void Minimap::setDiffMarks(const QMap<int, char>& marks) {
    m_diff = marks;
    update();
}

void Minimap::setSearchMarks(const QList<int>& lines0, int currentLine0) {
    m_search = lines0;
    m_searchCur = currentLine0;
    update();
}

// Stage 17: tanı işaretleri (sağ şerit, aramayla çakışırsa tanı üstte)
void Minimap::setDiagMarks(const QMap<int, int>& marks) {
    m_diags = marks;
    update();
}

void Minimap::setUserVisible(bool on) {
    m_kullanici = on;
    setVisible(on);
}

void Minimap::setHost(QWidget* host) {
    if (m_host == host) return;
    if (m_host) m_host->removeEventFilter(this);
    m_host = host;
    if (m_host) {
        m_host->installEventFilter(this);
        if (m_editor) {
            setParent(m_host);
            yerles();
            setVisible(m_kullanici);
            raise();
        }
    }
}

void Minimap::yerles() {
    if (!m_host || !m_editor || !m_editor->viewport()) return;
    const QRect vp(m_editor->viewport()->mapTo(m_host, QPoint(0, 0)),
                   m_editor->viewport()->size());
    setGeometry(vp.x() + vp.width() - width(), vp.y(), width(), vp.height());
}

bool Minimap::eventFilter(QObject* o, QEvent* e) {
    if ((o == m_izlenen || o == m_host) && e->type() == QEvent::Resize) yerles();
    return QWidget::eventFilter(o, e);
}

void Minimap::setEditor(QPlainTextEdit* editor) {
    if (m_editor) disconnect(m_editor, nullptr, this, nullptr);
    m_editor = editor;
    m_diff.clear();
    m_search.clear();
    m_searchCur = -1;
    m_lensLine = -1;
    if (!m_editor) { update(); return; }
    // Kod alaninin ustunde yüzen katman: ayri pencere/kenar yok, sabit konum.
    QWidget* vp = m_editor->viewport();
    if (m_izlenen != vp) {
        if (m_izlenen) m_izlenen->removeEventFilter(this);
        m_izlenen = vp;
        vp->installEventFilter(this);
    }
    if (m_host && parentWidget() != m_host) setParent(m_host);
    yerles();
    raise();
    setVisible(m_kullanici);
    // Editör silinirse sarkan göstericiyle boyama (çökme)
    connect(m_editor, &QObject::destroyed, this, [this]() {
        m_editor = nullptr;
        update();
    });
    connect(m_editor->document(), &QTextDocument::contentsChanged, this,
            &Minimap::invalidateBars); // Stage 32: içerik değişince çubuklar tazelenir
    connect(m_editor->verticalScrollBar(), &QScrollBar::valueChanged, this, &Minimap::scheduleUpdate);
    connect(m_editor, &QPlainTextEdit::cursorPositionChanged, this, &Minimap::scheduleUpdate);
    update();
}

void Minimap::scheduleUpdate() { update(); }

void Minimap::invalidateBars() {
    ++m_barRev;
    update();
}

// Stage 10: satır içeriğinden çubuk rengi (sözdizimi sezgisi)
QColor Minimap::lineColor(const QString& line, const ThemeTokens& tk) {
    const QString s = line.trimmed();
    if (s.isEmpty()) return QColor(); // çağıran varsayılanı kullanır
    if (s.startsWith("//") || s.startsWith("#") || s.startsWith("/*") || s.startsWith("*"))
        return tk.synComment;
    if (s.startsWith("\"") || s.startsWith("'"))
        return tk.synString;
    if (s.startsWith("#include") || s.startsWith("import ") || s.startsWith("from "))
        return tk.synString;
    static const QSet<QString> kws = {
        "if", "else", "for", "while", "return", "class", "struct", "void", "int",
        "float", "double", "bool", "const", "static", "auto", "namespace", "using",
        "public", "private", "protected", "def", "function", "let", "var", "new"};
    const QString first = s.section(QRegularExpression("[\\s(]"), 0, 0);
    if (kws.contains(first)) return tk.synKeyword;
    return QColor();
}

void Minimap::paintEvent(QPaintEvent*) {
    QPainter p(this);
    const ThemeTokens tk = ThemeManager::instance().tokens();
    // VS Code gibi: minimap zemini opak, ustunde yalnizca viewport kaydiricisi
    // yari saydam durur (iki katman ust uste binmez).
    p.fillRect(rect(), tk.gutterBg);
    if (!m_editor || !m_editor->document()) return;
    auto* doc = m_editor->document();
    int n = doc->blockCount();
    if (n <= 0) return;
    int step = n > 15000 ? (n / 8000 + 1) : 1; // büyük dosyada örnekle
    double h = (double)height() / qMax(1, n);
    // Minyatür görünüm: çubuklar satır yüksekliğini geçmesin (az satırda dev blok olmasın)
    double barH = qBound(1.5, h * 0.8 * step, 4.0);
    int curLine = m_editor->textCursor().blockNumber();
    // Stage 32: çubuk katmanını önbelleğe al — kaydırma/cursor sadece üstte çizer
    if (m_barCache.isNull() || m_barSize != size() || m_barDrawn != m_barRev ||
        m_barTheme != tk.gutterBg.rgb()) {
        m_barCache = QPixmap(size());
        m_barCache.fill(tk.gutterBg);
        QPainter bp(&m_barCache);
        for (int i = 0; i < n; i += step) {
            QTextBlock b = doc->findBlockByNumber(i);
            QString t = b.text();
            QString s = t.trimmed();
            double y = i * h;
            int lead = 0;
            while (lead < t.size() && t[lead].isSpace()) ++lead;
            int indent = lead / 4;
            double x = 4 + qMin(30, indent * 5);
            double w = qMin((double)width() - 8 - x, (double)qMax(6, s.size()));
            QColor c = lineColor(t, tk);
            if (!c.isValid()) c = ThemeTokens::withAlphaF(tk.text, tk.dark ? 0.55 : 0.70);
            bp.fillRect(QRectF(x, y, w, barH), c);
        }
        m_barSize = size();
        m_barDrawn = m_barRev;
        m_barTheme = tk.gutterBg.rgb();
    }
    p.drawPixmap(0, 0, m_barCache);
    // Geçerli satır vurgusu (dinamik)
    p.fillRect(QRectF(0, curLine * h, width(), barH),
               ThemeTokens::withAlphaF(tk.textStrong, 0.30));
    // viewport
    auto* sb = m_editor->verticalScrollBar();
    double total = sb->maximum() + sb->pageStep();
    if (total > 0) {
        double y = (double)sb->value() / total * height();
        double vh = (double)sb->pageStep() / total * height();
        // Kenarsiz, tek katmanli kaydirici (hover'da biraz belirginlesir)
        p.setPen(Qt::NoPen);
        p.setBrush(ThemeTokens::withAlphaF(tk.textStrong,
                                          underMouse() ? 0.22 : 0.14));
        p.drawRect(QRectF(0, y, width(), qMax(12.0, vh)));
    }
    // Stage 11: git diff işaretleri (sol kenar şeridi)
    if (!m_diff.isEmpty()) {
        for (auto it = m_diff.begin(); it != m_diff.end(); ++it) {
            const int ln = it.key() - 1;
            if (ln < 0 || ln >= n) continue;
            QColor mc = (it.value() == 'a') ? tk.success
                        : (it.value() == 'm') ? tk.accent : tk.error;
            p.fillRect(QRectF(0, ln * h, 3, qMax(1.5, barH)), mc);
        }
    }
    // Stage 11: arama isabetleri (sağ kenar şeridi)
    if (!m_search.isEmpty()) {
        for (int ln : m_search) {
            if (ln < 0 || ln >= n) continue;
            p.fillRect(QRectF(width() - 4, ln * h, 3, qMax(1.5, barH)),
                       ln == m_searchCur ? tk.textStrong
                                         : ThemeTokens::withAlphaF(tk.accent, 0.8));
        }
    }
    // Stage 17: tanı işaretleri (sağ şerit, aramanın üstüne)
    if (!m_diags.isEmpty()) {
        for (auto it = m_diags.begin(); it != m_diags.end(); ++it) {
            const int ln = it.key() - 1;
            if (ln < 0 || ln >= n) continue;
            p.fillRect(QRectF(width() - 4, ln * h, 3, qMax(1.5, barH)),
                       it.value() == 1 ? tk.error : tk.warning);
        }
    }
    // Hover karesi yok: VS Code da yalnizca viewport kaydiricisini gosterir.
}

int Minimap::lineAtY(int y) const {
    if (!m_editor || !m_editor->document()) return -1;
    const int n = m_editor->document()->blockCount();
    if (n <= 0 || height() <= 0) return -1;
    const double h = (double)height() / qMax(1, n);
    return qBound(0, int(y / h), n - 1);
}

void Minimap::mousePressEvent(QMouseEvent* e) {
    scrollToLine(lineAtY((int)e->position().y()));
}

void Minimap::mouseMoveEvent(QMouseEvent* e) {
    if (e->buttons() & Qt::LeftButton) scrollToLine(lineAtY((int)e->position().y()));
    else {
        const int ln = lineAtY((int)e->position().y());
        if (ln != m_lensLine) { m_lensLine = ln; update(); }
    }
}
void Minimap::leaveEvent(QEvent* e) {
    QWidget::leaveEvent(e);
    if (m_lensLine >= 0) { m_lensLine = -1; update(); }
}
void Minimap::scrollTo(double frac) {
    if (!m_editor) return;
    auto* sb = m_editor->verticalScrollBar();
    sb->setValue(int(frac * (sb->maximum() + sb->pageStep()) - sb->pageStep() / 2));
}

// Stage 21: satır-merkezli atlama — tıklanan satır görünümün ortasına gelir
void Minimap::scrollToLine(int line0) {
    if (!m_editor || line0 < 0) return;
    QTextBlock b = m_editor->document()->findBlockByNumber(line0);
    if (!b.isValid()) return;
    // cursorRect yalnizca gorunur alan icin anlamlidir; belge koordinati kullan.
    const QRectF r = m_editor->document()->documentLayout()->blockBoundingRect(b);
    auto* sb = m_editor->verticalScrollBar();
    sb->setValue(int(r.top()) - sb->pageStep() / 2);
}

void Minimap::resizeEvent(QResizeEvent* e) {
    QWidget::resizeEvent(e);
    scheduleUpdate(); // Stage 21: boyut değişince şeritleri tazele
}
