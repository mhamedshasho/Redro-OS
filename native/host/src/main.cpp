#include <QApplication>
#include <QLabel>
#include <QIcon>
#include <QListWidget>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QScrollArea>
#include <QHeaderView>
#include <QSysInfo>
#include <QDir>
#include <QStorageInfo>
#include <QFont>
#include <QFrame>
#include <QList>
#include <QString>
#include <QByteArray>
#include <QFile>
#include <QSaveFile>
#include <QStringList>
#include <QListWidgetItem>
#include <QCheckBox>
#include <QStandardPaths>
#include <QRegularExpression>
#include <QProcess>
#include <QSettings>
#include <QScreen>
#include <QGuiApplication>
#include <QLocale>
#include <cstdlib>

#include "app_catalog.h"

static QString readCpuModel() {
    QFile file("/proc/cpuinfo");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return "Unavailable";
    while (!file.atEnd()) {
        const QString line = QString::fromUtf8(file.readLine()).trimmed();
        if (line.startsWith("model name") || line.startsWith("Hardware")) {
            const qsizetype separator = line.indexOf(':');
            if (separator >= 0) return line.mid(separator + 1).trimmed();
        }
    }

    QFile deviceTree("/proc/device-tree/model");
    if (deviceTree.open(QIODevice::ReadOnly)) {
        const QString model = QString::fromUtf8(deviceTree.readAll()).trimmed();
        if (!model.isEmpty()) return model;
    }
    return "Unavailable";
}

static QString readMemorySummary() {
    QFile file("/proc/meminfo");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return "Unavailable";
    quint64 total = 0;
    quint64 available = 0;
    while (!file.atEnd()) {
        const QString line = QString::fromUtf8(file.readLine());
        const QStringList fields = line.split(' ', Qt::SkipEmptyParts);
        if (fields.size() < 2) continue;
        bool ok = false;
        const quint64 value = fields[1].toULongLong(&ok);
        if (!ok) continue;
        if (fields[0] == "MemTotal:") total = value;
        if (fields[0] == "MemAvailable:") available = value;
    }
    if (total == 0 || available > total) return "Unavailable";
    const double totalGiB = static_cast<double>(total) / 1048576.0;
    const double usedGiB = static_cast<double>(total - available) / 1048576.0;
    return QString::number(usedGiB, 'f', 1) + " / " +
        QString::number(totalGiB, 'f', 1) + " GiB used";
}

static QString readBatterySummary() {
    QDir power("/sys/class/power_supply");
    const QStringList entries = power.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &entry : entries) {
        QFile type(power.filePath(entry + "/type"));
        if (!type.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
        if (QString::fromUtf8(type.readAll()).trimmed() != "Battery") continue;
        QFile capacity(power.filePath(entry + "/capacity"));
        if (!capacity.open(QIODevice::ReadOnly | QIODevice::Text)) return "Battery detected";
        const QString value = QString::fromUtf8(capacity.readAll()).trimmed();
        bool ok = false;
        const int percent = value.toInt(&ok);
        return ok && percent >= 0 && percent <= 100 ? QString::number(percent) + "%" : "Battery detected";
    }
    return "Not available";
}

static QString readNetworkSummary() {
    const QString executable = QStandardPaths::findExecutable("nmcli");
    if (executable.isEmpty()) return "NetworkManager unavailable";
    QProcess process;
    process.start(executable, {"-t", "-f", "STATE,CONNECTIVITY", "general"});
    if (!process.waitForFinished(1800) || process.exitCode() != 0) return "Status unavailable";
    const QString result = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
    return result.isEmpty() ? "Status unavailable" : result;
}

static QString readAudioSummary() {
    const QString executable = QStandardPaths::findExecutable("wpctl");
    if (!executable.isEmpty()) {
        QProcess process;
        process.start(executable, {"get-volume", "@DEFAULT_AUDIO_SINK@"});
        if (process.waitForFinished(1800) && process.exitCode() == 0) {
            const QString result = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
            if (!result.isEmpty()) return result;
        }
    }
    const QString pactl = QStandardPaths::findExecutable("pactl");
    if (!pactl.isEmpty()) {
        QProcess process;
        process.start(pactl, {"get-sink-volume", "@DEFAULT_SINK@"});
        if (process.waitForFinished(1800) && process.exitCode() == 0) {
            const QString result = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
            if (!result.isEmpty()) return result;
        }
    }
    return "Audio status unavailable";
}

static QString readRedroVersion() {
    QFile file("/usr/share/redro/version");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return "Development build";
    const QString version = QString::fromUtf8(file.readAll()).trimmed();
    return version.isEmpty() ? "Development build" : version;
}

static QString readSystemUptime() {
    QFile file("/proc/uptime");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return "Unavailable";
    const QStringList fields = QString::fromUtf8(file.readAll()).split(' ', Qt::SkipEmptyParts);
    if (fields.isEmpty()) return "Unavailable";
    bool ok = false;
    const quint64 seconds = static_cast<quint64>(fields[0].toDouble(&ok));
    if (!ok) return "Unavailable";
    const quint64 days = seconds / 86400;
    const quint64 hours = (seconds % 86400) / 3600;
    const quint64 minutes = (seconds % 3600) / 60;
    return QString::number(days) + "d " + QString::number(hours) + "h " +
        QString::number(minutes) + "m";
}

class RedroWindow final : public QMainWindow {
public:
    RedroWindow() {
        setWindowTitle("Redro OS");
        resize(980, 680);
        setMinimumSize(360, 480);

        auto *root = new QWidget(this);
        auto *layout = new QHBoxLayout(root);
        auto *sidebar = new QWidget(root);
        sidebar->setObjectName("sidebar");
        sidebar->setMinimumWidth(132);
        sidebar->setMaximumWidth(220);
        auto *sideLayout = new QVBoxLayout(sidebar);
        auto *brand = new QLabel("REDRO");
        brand->setObjectName("brand");
        sideLayout->addWidget(brand);

        auto *overviewButton = new QPushButton("Overview");
        auto *appsButton = new QPushButton("Applications");
        auto *widgetsButton = new QPushButton("Desktop Widgets");
        auto *settingsButton = new QPushButton("Desktop Settings");
        overviewButton->setObjectName("navButton");
        appsButton->setObjectName("navButton");
        widgetsButton->setObjectName("navButton");
        settingsButton->setObjectName("navButton");
        overviewButton->setAccessibleName("Overview");
        appsButton->setAccessibleName("Applications");
        widgetsButton->setAccessibleName("Desktop Widgets");
        settingsButton->setAccessibleName("Desktop Settings");
        overviewButton->setToolTip("Show system overview");
        appsButton->setToolTip("Browse installed applications");
        widgetsButton->setToolTip("Manage desktop widgets");
        settingsButton->setToolTip("Open desktop settings");
        sideLayout->addWidget(overviewButton);
        sideLayout->addWidget(appsButton);
        sideLayout->addWidget(widgetsButton);
        sideLayout->addWidget(settingsButton);
        sideLayout->addStretch();

        auto *mainPanel = new QWidget(root);
        auto *mainLayout = new QVBoxLayout(mainPanel);
        auto *heading = new QLabel("Redro Desktop");
        heading->setObjectName("heading");
        mainLayout->addWidget(heading);

        auto *scrollArea = new QScrollArea(mainPanel);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);
        content = new QWidget(scrollArea);
        contentLayout = new QVBoxLayout(content);
        contentLayout->setContentsMargins(8, 8, 8, 8);
        contentLayout->setSpacing(12);
        scrollArea->setWidget(content);
        mainLayout->addWidget(scrollArea, 1);

        layout->addWidget(sidebar);
        layout->addWidget(mainPanel, 1);
        setCentralWidget(root);
        const QString locale = qEnvironmentVariable(
            "LC_ALL",
            qEnvironmentVariable("LC_MESSAGES", qEnvironmentVariable("LANG")));
        if (locale.startsWith("ar", Qt::CaseInsensitive) ||
            QLocale::system().language() == QLocale::Arabic) {
            setLayoutDirection(Qt::RightToLeft);
        }

        connect(overviewButton, &QPushButton::clicked, this, [this] { showOverview(); });
        connect(appsButton, &QPushButton::clicked, this, [this] { showApplications(); });
        connect(widgetsButton, &QPushButton::clicked, this, [this] { showWidgets(); });
        connect(settingsButton, &QPushButton::clicked, this, [this] { showDesktopSettings(); });
        showOverview();

        QSettings settings("Redro", "ControlCenter");
        applyRedroStyle(settings.value("appearance", "dark").toString() == "dark");
    }

~RedroWindow() override {
        if (applications) g_ptr_array_unref(applications);
    }

private:
    QWidget *content{};
    QVBoxLayout *contentLayout{};
    GPtrArray *applications{redro_app_catalog_list()};

    void clearContent() {
        while (auto *item = contentLayout->takeAt(0)) {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
    }

    void addMetric(const QString &label, const QString &value) {
        auto *card = new QFrame(content);
        card->setObjectName("metric");
        auto *box = new QVBoxLayout(card);
        auto *name = new QLabel(label);
        auto *number = new QLabel(value);
        number->setStyleSheet("font-size:22px;font-weight:700;color:#ef3f4d;");
        box->addWidget(name);
        box->addWidget(number);
        contentLayout->addWidget(card);
    }

    void showOverview() {
        clearContent();
        QStorageInfo storage(QDir::rootPath());
        addMetric("Redro version", readRedroVersion());
        addMetric("Update channel", "redro-testing (installed systems)");
        addMetric("Operating system", QSysInfo::prettyProductName().isEmpty()
            ? "Linux" : QSysInfo::prettyProductName());
        addMetric("Kernel", QSysInfo::kernelVersion());
        addMetric("Processor", readCpuModel());
        addMetric("Memory", readMemorySummary());
        addMetric("System uptime", readSystemUptime());
        addMetric("Root filesystem free", storage.isValid()
            ? QString::number(static_cast<double>(storage.bytesAvailable()) /
                (1024.0 * 1024.0 * 1024.0), 'f', 1) + " GiB"
            : "Unavailable");
        const char *desktop = std::getenv("XDG_CURRENT_DESKTOP");
        addMetric("Desktop environment", desktop && *desktop ? QString::fromUtf8(desktop) : "XFCE (default)");
        addMetric("Battery", readBatterySummary());
        addMetric("Network", readNetworkSummary());
        addMetric("Audio output", readAudioSummary());
        auto *quickControls = new QFrame(content);
        quickControls->setObjectName("metric");
        auto *quickLayout = new QHBoxLayout(quickControls);
        auto *networkButton = new QPushButton("Open network settings", quickControls);
        auto *audioButton = new QPushButton("Open audio mixer", quickControls);
        connect(networkButton, &QPushButton::clicked, this, [this] {
            launchSettingsTool("nm-connection-editor", "Network settings");
        });
        connect(audioButton, &QPushButton::clicked, this, [this] {
            launchSettingsTool("pavucontrol", "Audio mixer");
        });
        quickLayout->addWidget(networkButton);
        quickLayout->addWidget(audioButton);
        contentLayout->addWidget(quickControls);
        contentLayout->addStretch();
    }


    bool isKnownWidgetId(const QString &id) const {
        return id == "clock" || id == "system" || id == "calendar";
    }

    QString autostartDirectory() const {
        return QStandardPaths::writableLocation(QStandardPaths::ConfigLocation) + "/autostart";
    }

    bool widgetEnabled(const QString &id) const {
        if (!isKnownWidgetId(id)) return false;
        QString path = autostartDirectory() + "/redro-" + id + ".desktop";
        if (!QFile::exists(path)) path = "/etc/xdg/autostart/redro-" + id + ".desktop";
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
        const QString contents = QString::fromUtf8(file.readAll());
        return !contents.contains(QRegularExpression("(^|\\n)Hidden=true(\\n|$)"));
    }

    bool setWidgetEnabled(const QString &id, bool enabled) {
        if (!isKnownWidgetId(id)) return false;
        const QString userPath = autostartDirectory() + "/redro-" + id + ".desktop";
        QString sourcePath = userPath;
        if (!QFile::exists(sourcePath)) sourcePath = "/etc/xdg/autostart/redro-" + id + ".desktop";
        QFile file(sourcePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
        QString contents = QString::fromUtf8(file.readAll());
        file.close();
        QStringList lines = contents.split('\n');
        for (qsizetype i = lines.size(); i > 0; --i) {
            if (lines.at(i - 1).startsWith("Hidden=")) lines.removeAt(i - 1);
        }
        if (!enabled) lines.append("Hidden=true");
        contents = lines.join('\n');
        if (!contents.endsWith('\n')) contents += '\n';
        if (!QDir().mkpath(autostartDirectory())) return false;
        QSaveFile output(userPath);
        if (!output.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
        const QByteArray bytes = contents.toUtf8();
        if (output.write(bytes) != bytes.size()) {
            output.cancelWriting();
            return false;
        }
        return output.commit();
    }

    void showWidgets() {
        clearContent();
        auto *intro = new QLabel("Manage the Redro desktop gadgets. Startup changes take effect at your next login.");
        intro->setWordWrap(true);
        contentLayout->addWidget(intro);

        const QList<QPair<QString, QString>> widgets = {
            {"clock", "Clock and date"},
            {"system", "CPU, memory and disk monitor"},
            {"calendar", "Calendar"}
        };

        for (const auto &widget : widgets) {
            auto *toggle = new QCheckBox(widget.second, content);
            toggle->setChecked(widgetEnabled(widget.first));
            toggle->setStyleSheet("QCheckBox { padding:12px; font-size:16px; }");
            connect(toggle, &QCheckBox::toggled, this,
                [this, id = widget.first, toggle](bool enabled) {
                    if (!setWidgetEnabled(id, enabled)) {
                        QMessageBox::warning(this, "Redro OS", "Could not update this widget's startup setting.");
                        toggle->blockSignals(true);
                        toggle->setChecked(!enabled);
                        toggle->blockSignals(false);
                    }
                });
            contentLayout->addWidget(toggle);
        }

        auto *note = new QLabel("To reposition a gadget, drag its window on the desktop. Use XFCE window controls to minimize or close it.");
        note->setWordWrap(true);
        contentLayout->addWidget(note);
        contentLayout->addStretch();
    }


    void launchSettingsTool(
        const QString &tool,
        const QString &label,
        const QStringList &arguments = {}
    ) {
        const QString executable = QStandardPaths::findExecutable(tool);
        if (executable.isEmpty() || !QProcess::startDetached(executable, arguments)) {
            QMessageBox::warning(this, "Redro OS",
                label + " is not available in this installation.");
        }
    }

    void applyRedroStyle(bool dark) {
        if (dark) {
            setStyleSheet(
                "QMainWindow { background:#151518; color:#f4f4f5; }"
                "QWidget { color:#f4f4f5; font-family:'Noto Sans'; font-size:10pt; }"
                "#sidebar { background:#1d1d22; border-right:1px solid #303037; }"
                "#brand { color:#f04452; font-size:27px; font-weight:900; letter-spacing:2px; padding:22px 12px; }"
                "#heading { color:#fafafa; font-size:25px; font-weight:750; padding:12px 10px; }"
                "#navButton { background:transparent; color:#d4d4d8; border:0; border-radius:9px; padding:12px 14px; text-align:left; }"
                "#navButton:hover { background:#302126; color:#ffffff; }"
                "#navButton:pressed { background:#7f1d2d; }"
                "QPushButton { background:#29292f; color:#f4f4f5; border:1px solid #414149; border-radius:9px; padding:10px 14px; }"
                "QPushButton:hover { background:#383039; border-color:#c73543; }"
                "QPushButton:pressed { background:#8f1d2b; }"
                "QPushButton:disabled { color:#77777f; background:#222226; border-color:#303037; }"
                "#metric { background:#202025; border:1px solid #34343c; border-radius:13px; padding:18px; }"
                "QLineEdit,QListWidget { background:#1c1c21; color:#f4f4f5; border:1px solid #3c3c45; border-radius:9px; padding:10px; selection-background-color:#9f1d2b; }"
                "QLineEdit:focus { border:1px solid #e23b49; }"
                "QListWidget::item { padding:9px; border-radius:7px; }"
                "QListWidget::item:hover { background:#302126; }"
                "QListWidget::item:selected { background:#7f1d2d; color:#ffffff; }"
                "QCheckBox { spacing:10px; padding:10px; }"
                "QCheckBox::indicator { width:19px; height:19px; }"
                "QScrollBar:vertical { background:#18181c; width:10px; margin:2px; }"
                "QScrollBar::handle:vertical { background:#494950; border-radius:5px; min-height:28px; }"
                "QScrollBar::handle:vertical:hover { background:#c73543; }"
            );
        } else {
            setStyleSheet(
                "QMainWindow { background:#f4f4f5; color:#202024; }"
                "QWidget { color:#202024; font-family:'Noto Sans'; font-size:10pt; }"
                "#sidebar { background:#ffffff; border-right:1px solid #e1e1e5; }"
                "#brand { color:#c92736; font-size:27px; font-weight:900; letter-spacing:2px; padding:22px 12px; }"
                "#heading { color:#242428; font-size:25px; font-weight:750; padding:12px 10px; }"
                "#navButton { background:transparent; color:#3f3f46; border:0; border-radius:9px; padding:12px 14px; text-align:left; }"
                "#navButton:hover { background:#fce7e9; color:#8f1d2b; }"
                "#navButton:pressed { background:#f5c5ca; }"
                "QPushButton { background:#ffffff; color:#202024; border:1px solid #dedee3; border-radius:9px; padding:10px 14px; }"
                "QPushButton:hover { background:#fff1f2; border-color:#d94a56; }"
                "QPushButton:pressed { background:#f5c5ca; }"
                "#metric { background:#ffffff; border:1px solid #e1e1e5; border-radius:13px; padding:18px; }"
                "QLineEdit,QListWidget { background:#ffffff; color:#202024; border:1px solid #dedee3; border-radius:9px; padding:10px; selection-background-color:#c92736; selection-color:#ffffff; }"
                "QLineEdit:focus { border:1px solid #c92736; }"
                "QListWidget::item { padding:9px; border-radius:7px; }"
                "QListWidget::item:hover { background:#fff1f2; }"
                "QListWidget::item:selected { background:#f5c5ca; color:#65121d; }"
                "QCheckBox { spacing:10px; padding:10px; }"
                "QCheckBox::indicator { width:19px; height:19px; }"
                "QScrollBar:vertical { background:#f4f4f5; width:10px; margin:2px; }"
                "QScrollBar::handle:vertical { background:#c7c7cf; border-radius:5px; min-height:28px; }"
                "QScrollBar::handle:vertical:hover { background:#c92736; }"
            );
        }
    }

    void setRedroTheme(bool dark) {
        QSettings settings("Redro", "ControlCenter");
        settings.setValue("appearance", dark ? "dark" : "light");
        settings.sync();
        if (settings.status() != QSettings::NoError) {
            QMessageBox::warning(this, "Redro OS",
                "The appearance preference could not be saved.");
            return;
        }

        const QString executable = QStandardPaths::findExecutable("xfconf-query");
        if (!executable.isEmpty()) {
            QProcess process;
            const QString theme = dark ? "Adwaita-dark" : "Adwaita";
            process.start(executable, {"-c", "xsettings", "-p", "/Net/ThemeName", "-s", theme});
            if (!process.waitForFinished(3000) || process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0) {
                QMessageBox::warning(this, "Redro OS",
                    "Redro appearance was saved, but XFCE could not update its GTK theme.");
            }
        }
        applyRedroStyle(dark);
    }

    void showDesktopSettings() {
        clearContent();
        auto *intro = new QLabel(
            "Open the native XFCE settings panels. These tools change the actual Linux desktop, not a web preview.");
        intro->setWordWrap(true);
        contentLayout->addWidget(intro);

        auto *appearanceTitle = new QLabel("REDRO APPEARANCE", content);
        appearanceTitle->setStyleSheet("color:#ef3f4d;font-weight:700;padding-top:12px;");
        contentLayout->addWidget(appearanceTitle);

        auto *darkButton = new QPushButton("Redro Dark", content);
        auto *lightButton = new QPushButton("Redro Light", content);
        darkButton->setMinimumHeight(44);
        lightButton->setMinimumHeight(44);
        connect(darkButton, &QPushButton::clicked, this, [this] { setRedroTheme(true); });
        connect(lightButton, &QPushButton::clicked, this, [this] { setRedroTheme(false); });
        contentLayout->addWidget(darkButton);
        contentLayout->addWidget(lightButton);

        auto *xfceTitle = new QLabel("XFCE SETTINGS", content);
        xfceTitle->setStyleSheet("color:#ef3f4d;font-weight:700;padding-top:12px;");
        contentLayout->addWidget(xfceTitle);

        const QList<QPair<QString, QString>> panels = {
            {"Desktop background", "xfdesktop-settings"},
            {"Appearance and themes", "xfce4-appearance-settings"},
            {"Display and monitors", "xfce4-display-settings"},
            {"Window manager", "xfwm4-settings"},
            {"Panel preferences", "xfce4-panel --preferences"},
            {"Window manager tweaks", "xfwm4-tweaks-settings"},
            {"Keyboard", "xfce4-keyboard-settings"},
            {"Mouse and touchpad", "xfce4-mouse-settings"},
            {"Power management", "xfce4-power-manager-settings"},
            {"Notifications", "xfce4-notifyd-config"},
            {"Preferred applications", "exo-preferred-applications"},
            {"Session and startup", "xfce4-session-settings"},
            {"Accessibility", "xfce4-accessibility-settings"},
            {"Network connections", "nm-connection-editor"},
            {"Audio mixer", "pavucontrol"},
            {"File manager", "thunar"}
        };

        for (const auto &panel : panels) {
            auto *button = new QPushButton(panel.first, content);
            button->setMinimumHeight(48);
            connect(button, &QPushButton::clicked, this,
                [this, command = panel.second, label = panel.first] {
                    if (command == "xfce4-panel --preferences") {
                        launchSettingsTool("xfce4-panel", label, {"--preferences"});
                    } else {
                        launchSettingsTool(command, label);
                    }
                });
            contentLayout->addWidget(button);
        }

        auto *note = new QLabel(
            "Redro keeps XFCE's native configuration tools so wallpaper, theme, display, and panel changes remain compatible with the desktop environment.");
        note->setWordWrap(true);
        contentLayout->addWidget(note);
        contentLayout->addStretch();
    }

    void showApplications() {
        clearContent();
        auto *search = new QLineEdit(content);
        search->setPlaceholderText("Search installed applications");
        search->setAccessibleName("Search installed applications");
        search->setToolTip("Filter by application name or desktop entry ID");
        auto *refresh = new QPushButton("Refresh applications", content);
        refresh->setAccessibleName("Refresh application catalog");
        refresh->setToolTip("Reload installed desktop applications");
        auto *list = new QListWidget(content);
        list->setAccessibleName("Installed applications");
        auto *searchRow = new QHBoxLayout();
        searchRow->addWidget(search, 1);
        searchRow->addWidget(refresh);
        contentLayout->addLayout(searchRow);
        contentLayout->addWidget(list, 1);

        const auto populate = [this, list](const QString &query) {
            list->clear();
            if (!applications) return;
            for (guint i = 0; i < applications->len; ++i) {
                auto *app = static_cast<RedroAppInfo *>(g_ptr_array_index(applications, i));
                const QString name = QString::fromUtf8(app->name);
                const QString desktopId = QString::fromUtf8(app->desktop_id);
                const bool matchesName = name.contains(query, Qt::CaseInsensitive);
                const bool matchesId = desktopId.contains(query, Qt::CaseInsensitive);
                if (!query.isEmpty() && !matchesName && !matchesId) continue;
                auto *row = new QListWidgetItem(name, list);
                row->setData(Qt::UserRole, desktopId);
                const QString iconName = QString::fromUtf8(app->icon ? app->icon : "");
                if (!iconName.isEmpty()) row->setIcon(QIcon::fromTheme(iconName));
            }
            if (list->count() == 0) {
                const bool catalogEmpty = applications->len == 0;
                auto *empty = new QListWidgetItem(
                    catalogEmpty ? "No installed applications are available"
                                 : "No matching applications found",
                    list);
                empty->setFlags(Qt::NoItemFlags);
            }
        };
        populate({});
        connect(search, &QLineEdit::textChanged, this, populate);
        connect(refresh, &QPushButton::clicked, this, [this, search, populate] {
            if (applications) g_ptr_array_unref(applications);
            applications = redro_app_catalog_list();
            populate(search->text());
        });
        connect(list, &QListWidget::itemActivated, this,
            [this](QListWidgetItem *item) {
                const QByteArray id = item->data(Qt::UserRole).toString().toUtf8();
                GError *error = nullptr;
                if (!redro_app_catalog_launch(id.constData(), &error)) {
                    QMessageBox::warning(this, "Redro OS",
                        error ? QString::fromUtf8(error->message) : "Unable to launch application");
                    if (error) g_error_free(error);
                }
            });
        auto *hint = new QLabel("Select an application and press Enter or double-click to open it.");
        contentLayout->addWidget(hint);
    }
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    app.setApplicationName("Redro OS");
    RedroWindow window;
    window.show();
    const int result = app.exec();
    return result;
}
