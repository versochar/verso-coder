#include "SettingsManager.h"
#include "Version.h"
#include <QDir>
#include <QSettings>

SettingsManager& SettingsManager::instance() {
    static SettingsManager m;
    return m;
}

AppSettings SettingsManager::load() const {
    if (m_cacheValid) return m_cache; // Stage 32: pahalı QSettings okumasını atla
    QSettings q("Verso", "VersoCoder");
    AppSettings s;
    s.language      = q.value("language", "tr").toString();
    s.theme         = q.value("theme", "dark").toString();
    s.ollamaHost    = q.value("ollama/host", "http://localhost:11434").toString();
    s.ollamaAutoStart = q.value("ollama/autostart", true).toBool();
    s.ollamaModel   = q.value("ollama/model", "llama3.1").toString();
    s.contextWindow = q.value("ollama/num_ctx", 4096).toInt();
    s.temperature   = q.value("ollama/temperature", 0.7).toDouble();
    s.cpuThreads    = q.value("ollama/num_thread", 4).toInt();
    s.gpuLayers     = q.value("ollama/num_gpu", 999).toInt();
    s.gpuBackend    = q.value("ollama/backend", "CUDA").toString();
    s.systemPrompt  = q.value("ollama/system",
        "You are a helpful coding assistant. Answer concisely with code examples.").toString();
    s.fontSize      = q.value("editor/fontSize", 11).toInt();
    s.tabWidth      = q.value("editor/tabWidth", 4).toInt();
    s.autoSave      = q.value("editor/autoSave", true).toBool();
    s.autoSaveIntervalMs = q.value("editor/autoSaveMs", 2000).toInt();
    s.restoreSession = q.value("editor/restoreSession", true).toBool();
    s.lastRoot      = q.value("editor/lastRoot", QDir::homePath()).toString();
    s.sessionFiles  = q.value("session/files").toStringList();
    s.sessionActive = q.value("session/active", 0).toInt();
    s.sessionCursors = q.value("session/cursors").toStringList();
    s.largeFileMb   = q.value("editor/largeFileMb", 2).toInt();
    s.lspEnabled    = q.value("editor/lspEnabled", true).toBool();
    s.gdbPath       = q.value("editor/gdbPath", "gdb").toString();
    s.terminalShell = q.value("editor/terminalShell", "bash").toString();
    q.beginGroup("shortcuts");
    for (const QString& k : q.childKeys()) s.shortcuts[k] = q.value(k).toString();
    q.endGroup();
    s.useEditorConfig = q.value("editor/useEditorConfig", true).toBool();
    s.spellLang     = q.value("editor/spellLang", "auto").toString();
    s.sessionFiles2  = q.value("session/files2").toStringList();
    s.sessionActive2 = q.value("session/active2", 0).toInt();
    s.sessionCursors2 = q.value("session/cursors2").toStringList();
    s.sessionFolds   = q.value("session/folds").toStringList();
    s.aiStreaming   = q.value("ai/streaming", true).toBool();
    s.aiGhost       = q.value("ai/ghost", false).toBool();
    s.contextMode   = q.value("ai/contextMode", "file").toString();
    s.activeProfile = q.value("ai/activeProfile", "default").toString();
    s.profilesJson  = q.value("ai/profiles", "[]").toString();
    s.version           = q.value("app/version", QStringLiteral(VERSO_VERSION)).toString();
    s.m_firstRun        = q.value("app/firstRun", true).toBool();
    s.newFileTemplate   = q.value("editor/fileTemplate", true).toBool();
    s.editorFontFamily  = q.value("editor/fontFamily", "").toString();
    s.cursorStyle       = q.value("editor/cursorStyle", "bar").toString();
    s.cursorBlink       = q.value("editor/cursorBlink", 0).toInt();
    s.smoothScroll      = q.value("editor/smoothScroll", true).toBool();
    s.lineHighlightOpacity = qBound(0.1, q.value("editor/lineHighlightOpacity", 1.0).toDouble(), 1.0);
    s.selectionOpacity  = qBound(0.2, q.value("editor/selectionOpacity", 1.0).toDouble(), 1.0);
    s.bracketStyle      = q.value("editor/bracketStyle", "renk").toString();
    s.showLineEnds      = q.value("editor/showLineEnds", false).toBool();
    s.foldGutter        = q.value("editor/foldGutter", "sol").toString();
    s.minimapWidth      = qBound(40, q.value("editor/minimapWidth", 90).toInt(), 220);
    s.tabBarMaxWidth    = qBound(0, q.value("editor/tabBarMaxWidth", 0).toInt(), 400);
    s.maxOpenTabs       = qBound(0, q.value("editor/maxOpenTabs", 0).toInt(), 50);
    s.aiTokenBudget     = qMax(0, q.value("ai/tokenBudget", 0).toInt());
    s.testOnSave        = q.value("test/onSave", false).toBool();
    s.aiScheduleMin     = qMax(0, q.value("ai/scheduleMin", 0).toInt());
    s.autoReload        = q.value("editor/autoReload", false).toBool();
    s.crashReport       = q.value("app/crashReport", false).toBool();
    // Stage 33
    s.aiVisionEnabled   = q.value("ai/vision", true).toBool();
    s.aiEmbedModel      = q.value("ai/embedModel", "").toString();
    s.aiKeepAlive       = q.value("ai/keepAlive", 5).toInt();
    s.aiParallel        = qBound(1, q.value("ai/parallel", 1).toInt(), 8);
    s.aiSummaryTokens   = qMax(0, q.value("ai/summaryTokens", 2200).toInt());
    // Stage 34
    s.agentAutonomous   = q.value("agent/autonomous", false).toBool();
    s.agentMaxToolCalls = qMax(1, q.value("agent/maxToolCalls", 20).toInt());
    s.agentMaxWrites    = qMax(0, q.value("agent/maxWrites", 3).toInt());
    s.agentMaxTokens    = qMax(0, q.value("agent/maxTokens", 0).toInt());
    s.agentMaxMinutes   = qMax(1, q.value("agent/maxMinutes", 10).toInt());
    s.agentMemory       = q.value("agent/memory", true).toBool();
    s.agentSkills       = q.value("agent/skills", true).toBool();
    s.agentTestCommand  = q.value("agent/testCommand", "").toString();
    // Stage 9: görünüm
    s.accentColor    = q.value("ui/accent", "").toString();
    s.uiFontFamily   = q.value("ui/fontFamily", "").toString();
    s.uiFontSize     = q.value("ui/fontSize", 13).toInt();
    s.lineHeight     = q.value("ui/lineHeight", 1.0).toDouble();
    s.letterSpacing  = q.value("ui/letterSpacing", 0.0).toDouble();
    s.ligatures      = q.value("ui/ligatures", true).toBool();
    s.cursorWidth    = q.value("ui/cursorWidth", 2).toInt();
    s.lineHighlightOn = q.value("ui/lineHighlight", true).toBool();
    // Stage 10
    s.reducedMotion  = q.value("ui/reducedMotion", false).toBool();
    s.layoutPreset   = q.value("ui/layoutPreset", "standart").toString();
    // Stage 11
    s.showWhitespace = q.value("editor/showWhitespace", false).toBool();
    s.rulerColumn    = q.value("editor/rulerColumn", 0).toInt();
    s.stickyScroll   = q.value("editor/stickyScroll", true).toBool();
    // Stage 12
    s.density        = q.value("ui/density", "comfortable").toString();
    s.autoThemeMode  = q.value("ui/autoThemeMode", "off").toString();
    s.dayTheme       = q.value("ui/dayTheme", "light").toString();
    s.nightTheme     = q.value("ui/nightTheme", "dark").toString();
    s.colorVision    = q.value("ui/colorVision", "none").toString();
    s.focusMode      = q.value("editor/focusMode", false).toBool();
    s.customTitleBar = q.value("ui/customTitleBar", false).toBool();
    s.chipGit        = q.value("ui/chipGit", true).toBool();
    s.chipProblems   = q.value("ui/chipProblems", true).toBool();
    s.chipCursor     = q.value("ui/chipCursor", true).toBool();
    s.chipLang       = q.value("ui/chipLang", true).toBool();
    s.chipEol        = q.value("ui/chipEol", true).toBool();
    s.chipEnc        = q.value("ui/chipEnc", true).toBool();
    s.compactStatus  = q.value("ui/compactStatus", false).toBool();
    s.sidePages      = q.value("ui/sidePages",
                               QStringList({"explorer", "search", "git", "ai", "problems"}))
                           .toStringList();
    s.bottomOrder    = q.value("ui/bottomOrder").toStringList();
    s.activeUiProfile = q.value("ui/activeUiProfile").toString();
    // Stage 13
    s.formatOnSave      = q.value("editor/formatOnSave", false).toBool();
    s.inlayHints        = q.value("editor/inlayHints", false).toBool();
    s.semanticHighlight = q.value("editor/semanticHighlight", true).toBool();
    s.autoComplete      = q.value("editor/autoComplete", true).toBool();
    s.autoClose         = q.value("editor/autoClose", true).toBool();
    s.historyKeep       = q.value("history/keep", 50).toInt();
    m_cache = s;          // Stage 32: sonucu önbelleğe al
    m_cacheValid = true;
    return s;
}

void SettingsManager::save(const AppSettings& s) const {
    QSettings q("Verso", "VersoCoder");
    q.setValue("language", s.language);
    q.setValue("theme", s.theme);
    q.setValue("ollama/host", s.ollamaHost);
    q.setValue("ollama/autostart", s.ollamaAutoStart);
    q.setValue("ollama/model", s.ollamaModel);
    q.setValue("ollama/num_ctx", s.contextWindow);
    q.setValue("ollama/temperature", s.temperature);
    q.setValue("ollama/num_thread", s.cpuThreads);
    q.setValue("ollama/num_gpu", s.gpuLayers);
    q.setValue("ollama/backend", s.gpuBackend);
    q.setValue("ollama/system", s.systemPrompt);
    q.setValue("editor/fontSize", s.fontSize);
    q.setValue("editor/tabWidth", s.tabWidth);
    q.setValue("editor/autoSave", s.autoSave);
    q.setValue("editor/autoSaveMs", s.autoSaveIntervalMs);
    q.setValue("editor/restoreSession", s.restoreSession);
    q.setValue("editor/lastRoot", s.lastRoot);
    q.setValue("session/files", s.sessionFiles);
    q.setValue("session/active", s.sessionActive);
    q.setValue("session/cursors", s.sessionCursors);
    q.setValue("editor/largeFileMb", s.largeFileMb);
    q.setValue("editor/lspEnabled", s.lspEnabled);
    q.setValue("editor/gdbPath", s.gdbPath);
    q.setValue("editor/terminalShell", s.terminalShell);
    q.beginGroup("shortcuts");
    for (auto it = s.shortcuts.begin(); it != s.shortcuts.end(); ++it) q.setValue(it.key(), it.value());
    q.endGroup();
    q.setValue("editor/useEditorConfig", s.useEditorConfig);
    q.setValue("editor/spellLang", s.spellLang);
    q.setValue("session/files2", s.sessionFiles2);
    q.setValue("session/active2", s.sessionActive2);
    q.setValue("session/cursors2", s.sessionCursors2);
    q.setValue("session/folds", s.sessionFolds);
    q.setValue("ai/streaming", s.aiStreaming);
    q.setValue("ai/ghost", s.aiGhost);
    q.setValue("ai/contextMode", s.contextMode);
    q.setValue("ai/activeProfile", s.activeProfile);
    q.setValue("ai/profiles", s.profilesJson);
    // Stage 9: görünüm
    q.setValue("ui/accent", s.accentColor);
    q.setValue("ui/fontFamily", s.uiFontFamily);
    q.setValue("ui/fontSize", s.uiFontSize);
    q.setValue("ui/lineHeight", s.lineHeight);
    q.setValue("ui/letterSpacing", s.letterSpacing);
    q.setValue("ui/ligatures", s.ligatures);
    q.setValue("ui/cursorWidth", s.cursorWidth);
    q.setValue("ui/lineHighlight", s.lineHighlightOn);
    // Stage 10
    q.setValue("ui/reducedMotion", s.reducedMotion);
    q.setValue("ui/layoutPreset", s.layoutPreset);
    // Stage 11
    q.setValue("editor/showWhitespace", s.showWhitespace);
    q.setValue("editor/rulerColumn", s.rulerColumn);
    q.setValue("editor/stickyScroll", s.stickyScroll);
    // Stage 12
    q.setValue("ui/density", s.density);
    q.setValue("ui/autoThemeMode", s.autoThemeMode);
    q.setValue("ui/dayTheme", s.dayTheme);
    q.setValue("ui/nightTheme", s.nightTheme);
    q.setValue("ui/colorVision", s.colorVision);
    q.setValue("editor/focusMode", s.focusMode);
    q.setValue("ui/customTitleBar", s.customTitleBar);
    q.setValue("ui/chipGit", s.chipGit);
    q.setValue("ui/chipProblems", s.chipProblems);
    q.setValue("ui/chipCursor", s.chipCursor);
    q.setValue("ui/chipLang", s.chipLang);
    q.setValue("ui/chipEol", s.chipEol);
    q.setValue("ui/chipEnc", s.chipEnc);
    q.setValue("ui/compactStatus", s.compactStatus);
    q.setValue("ui/sidePages", s.sidePages);
    q.setValue("ui/bottomOrder", s.bottomOrder);
    q.setValue("ui/activeUiProfile", s.activeUiProfile);
    // Stage 13
    q.setValue("editor/formatOnSave", s.formatOnSave);
    q.setValue("editor/inlayHints", s.inlayHints);
    q.setValue("editor/semanticHighlight", s.semanticHighlight);
    q.setValue("editor/autoComplete", s.autoComplete);
    q.setValue("editor/autoClose", s.autoClose);
    q.setValue("history/keep", s.historyKeep);
    q.setValue("app/version", s.version);
    q.setValue("app/firstRun", s.m_firstRun);
    q.setValue("editor/fileTemplate", s.newFileTemplate);
    q.setValue("editor/fontFamily", s.editorFontFamily);
    q.setValue("editor/cursorStyle", s.cursorStyle);
    q.setValue("editor/cursorBlink", s.cursorBlink);
    q.setValue("editor/smoothScroll", s.smoothScroll);
    q.setValue("editor/lineHighlightOpacity", s.lineHighlightOpacity);
    q.setValue("editor/selectionOpacity", s.selectionOpacity);
    q.setValue("editor/bracketStyle", s.bracketStyle);
    q.setValue("editor/showLineEnds", s.showLineEnds);
    q.setValue("editor/foldGutter", s.foldGutter);
    q.setValue("editor/minimapWidth", s.minimapWidth);
    q.setValue("editor/tabBarMaxWidth", s.tabBarMaxWidth);
    q.setValue("editor/maxOpenTabs", s.maxOpenTabs);
    q.setValue("ai/tokenBudget", s.aiTokenBudget);
    q.setValue("test/onSave", s.testOnSave);
    q.setValue("ai/scheduleMin", s.aiScheduleMin);
    // Stage 33
    q.setValue("ai/vision", s.aiVisionEnabled);
    q.setValue("ai/embedModel", s.aiEmbedModel);
    q.setValue("ai/keepAlive", s.aiKeepAlive);
    q.setValue("ai/parallel", s.aiParallel);
    q.setValue("ai/summaryTokens", s.aiSummaryTokens);
    // Stage 34
    q.setValue("agent/autonomous", s.agentAutonomous);
    q.setValue("agent/maxToolCalls", s.agentMaxToolCalls);
    q.setValue("agent/maxWrites", s.agentMaxWrites);
    q.setValue("agent/maxTokens", s.agentMaxTokens);
    q.setValue("agent/maxMinutes", s.agentMaxMinutes);
    q.setValue("agent/memory", s.agentMemory);
    q.setValue("agent/skills", s.agentSkills);
    q.setValue("agent/testCommand", s.agentTestCommand);
    q.setValue("editor/autoReload", s.autoReload);
    q.setValue("app/crashReport", s.crashReport);
    m_cache = s;          // Stage 32: kaydedileni önbellekle (yeniden okuma yok)
    m_cacheValid = true;
}
