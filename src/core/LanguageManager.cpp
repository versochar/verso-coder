#include "LanguageManager.h"

LanguageManager& LanguageManager::instance() {
    static LanguageManager m;
    return m;
}

LanguageManager::LanguageManager() {
    // key -> { tr, en }
    auto add = [&](const QString& k, const QString& tr, const QString& en) {
        m_dict[k] = {{"tr", tr}, {"en", en}};
    };
    add("explorer", "GEZGİN", "EXPLORER");
    add("source_control", "KAYNAK DENETİMİ", "SOURCE CONTROL");
    add("ai_assistant", "AI ASİSTAN", "AI ASSISTANT");
    add("files", "Dosyalar", "Files");
    add("open_folder", "Klasör Aç", "Open Folder");
    add("save", "Kaydet", "Save");
    add("save_all", "Tümünü Kaydet", "Save All");
    add("commit", "Commit", "Commit");
    add("push", "Push", "Push");
    add("pull", "Pull", "Pull");
    add("refresh", "Yenile", "Refresh");
    add("stage_all", "Tümünü Stage'le", "Stage All");
    add("changes", "Değişiklikler", "Changes");
    add("message", "Commit mesajı...", "Commit message...");
    add("ask_ai", "AI'a sor...", "Ask AI...");
    add("send", "Gönder", "Send");
    add("model", "Model", "Model");
    add("settings", "Ayarlar", "Settings");
    add("general", "Genel", "General");
    add("ai_connection", "AI Bağlantısı", "AI Connection");
    add("language", "Dil", "Language");
    add("theme", "Tema", "Theme");
    add("host", "Ollama Adresi", "Ollama Host");
    add("context_window", "Context Window (num_ctx)", "Context Window (num_ctx)");
    add("temperature", "Temperature", "Temperature");
    add("cpu_threads", "CPU Threads (num_thread)", "CPU Threads (num_thread)");
    add("gpu_offload", "GPU Offload (num_gpu)", "GPU Offload (num_gpu)");
    add("gpu_backend", "GPU Backend", "GPU Backend");
    add("system_prompt", "Sistem Promptu", "System Prompt");
    add("test", "Bağlantıyı Test Et", "Test Connection");
    add("no_repo", "Git deposu bulunamadı.", "No git repository found.");
    add("statusbar_ready", "Hazır", "Ready");

    // Ek arayüz dilleri: de, fr, es, it (anahtar başına tek tablo)
    auto ekle = [&](const QString& kod, const QMap<QString, QString>& ceviriler) {
        for (auto it = ceviriler.constBegin(); it != ceviriler.constEnd(); ++it)
            if (m_dict.contains(it.key())) m_dict[it.key()][kod] = it.value();
    };
    ekle("de", {
        {"explorer", "EXPLORER"}, {"source_control", "QUELLCODE-VERWALTUNG"},
        {"ai_assistant", "KI-ASSISTENT"}, {"files", "Dateien"},
        {"open_folder", "Ordner öffnen"}, {"save", "Speichern"},
        {"save_all", "Alle speichern"}, {"commit", "Commit"}, {"push", "Push"},
        {"pull", "Pull"}, {"refresh", "Aktualisieren"}, {"stage_all", "Alle vormerken"},
        {"changes", "Änderungen"}, {"message", "Commit-Nachricht..."},
        {"ask_ai", "Frag die KI..."}, {"send", "Senden"}, {"model", "Modell"},
        {"settings", "Einstellungen"}, {"general", "Allgemein"},
        {"ai_connection", "KI-Verbindung"}, {"language", "Sprache"}, {"theme", "Design"},
        {"host", "Ollama-Adresse"}, {"context_window", "Kontextfenster (num_ctx)"},
        {"temperature", "Temperatur"}, {"cpu_threads", "CPU-Threads (num_thread)"},
        {"gpu_offload", "GPU-Auslagerung (num_gpu)"}, {"gpu_backend", "GPU-Backend"},
        {"system_prompt", "System-Prompt"}, {"test", "Verbindung testen"},
        {"no_repo", "Kein Git-Repository gefunden."}, {"statusbar_ready", "Bereit"}
    });
    ekle("fr", {
        {"explorer", "EXPLORATEUR"}, {"source_control", "CONTRÔLE DE SOURCE"},
        {"ai_assistant", "ASSISTANT IA"}, {"files", "Fichiers"},
        {"open_folder", "Ouvrir un dossier"}, {"save", "Enregistrer"},
        {"save_all", "Tout enregistrer"}, {"commit", "Commit"}, {"push", "Push"},
        {"pull", "Pull"}, {"refresh", "Actualiser"}, {"stage_all", "Tout indexer"},
        {"changes", "Modifications"}, {"message", "Message de commit..."},
        {"ask_ai", "Demander à l'IA..."}, {"send", "Envoyer"}, {"model", "Modèle"},
        {"settings", "Paramètres"}, {"general", "Général"},
        {"ai_connection", "Connexion IA"}, {"language", "Langue"}, {"theme", "Thème"},
        {"host", "Adresse Ollama"}, {"context_window", "Fenêtre de contexte (num_ctx)"},
        {"temperature", "Température"}, {"cpu_threads", "Threads CPU (num_thread)"},
        {"gpu_offload", "Déport GPU (num_gpu)"}, {"gpu_backend", "Backend GPU"},
        {"system_prompt", "Prompt système"}, {"test", "Tester la connexion"},
        {"no_repo", "Aucun dépôt Git trouvé."}, {"statusbar_ready", "Prêt"}
    });
    ekle("es", {
        {"explorer", "EXPLORADOR"}, {"source_control", "CONTROL DE CÓDIGO"},
        {"ai_assistant", "ASISTENTE IA"}, {"files", "Archivos"},
        {"open_folder", "Abrir carpeta"}, {"save", "Guardar"},
        {"save_all", "Guardar todo"}, {"commit", "Commit"}, {"push", "Push"},
        {"pull", "Pull"}, {"refresh", "Actualizar"}, {"stage_all", "Preparar todo"},
        {"changes", "Cambios"}, {"message", "Mensaje de commit..."},
        {"ask_ai", "Pregunta a la IA..."}, {"send", "Enviar"}, {"model", "Modelo"},
        {"settings", "Ajustes"}, {"general", "General"},
        {"ai_connection", "Conexión IA"}, {"language", "Idioma"}, {"theme", "Tema"},
        {"host", "Dirección de Ollama"}, {"context_window", "Ventana de contexto (num_ctx)"},
        {"temperature", "Temperatura"}, {"cpu_threads", "Hilos de CPU (num_thread)"},
        {"gpu_offload", "Descarga GPU (num_gpu)"}, {"gpu_backend", "Backend GPU"},
        {"system_prompt", "Prompt del sistema"}, {"test", "Probar conexión"},
        {"no_repo", "No se encontró repositorio Git."}, {"statusbar_ready", "Listo"}
    });
    ekle("it", {
        {"explorer", "ESPLORATORE"}, {"source_control", "CONTROLLO SORGENTI"},
        {"ai_assistant", "ASSISTENTE IA"}, {"files", "File"},
        {"open_folder", "Apri cartella"}, {"save", "Salva"},
        {"save_all", "Salva tutto"}, {"commit", "Commit"}, {"push", "Push"},
        {"pull", "Pull"}, {"refresh", "Aggiorna"}, {"stage_all", "Prepara tutto"},
        {"changes", "Modifiche"}, {"message", "Messaggio di commit..."},
        {"ask_ai", "Chiedi all'IA..."}, {"send", "Invia"}, {"model", "Modello"},
        {"settings", "Impostazioni"}, {"general", "Generale"},
        {"ai_connection", "Connessione IA"}, {"language", "Lingua"}, {"theme", "Tema"},
        {"host", "Indirizzo Ollama"}, {"context_window", "Finestra di contesto (num_ctx)"},
        {"temperature", "Temperatura"}, {"cpu_threads", "Thread CPU (num_thread)"},
        {"gpu_offload", "Offload GPU (num_gpu)"}, {"gpu_backend", "Backend GPU"},
        {"system_prompt", "Prompt di sistema"}, {"test", "Prova connessione"},
        {"no_repo", "Nessun repository Git trovato."}, {"statusbar_ready", "Pronto"}
    });
}

void LanguageManager::setLanguage(const QString& lang) {
    // tr, en + ek arayüz dilleri
    if (lang == "tr" || lang == "en" || lang == "de" || lang == "fr" ||
        lang == "es" || lang == "it")
        m_lang = lang;
}

QString LanguageManager::t(const QString& key) const {
    auto it = m_dict.find(key);
    if (it == m_dict.end()) return key;
    return it->value(m_lang, key);
}

// Stage 22: kapsama denetimi — anahtar ilgili dilde ve boş değil mi?
bool LanguageManager::hasTranslation(const QString& key, const QString& lang) const {
    auto it = m_dict.find(key);
    if (it == m_dict.end()) return false;
    return !it->value(lang).trimmed().isEmpty();
}
