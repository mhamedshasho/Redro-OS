#include <QApplication>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QMessageBox>
#include <QDateTime>
#include <QTimer>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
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
#include <QFileDialog>
#include <QFileInfo>
#include <QStringList>
#include <QListWidgetItem>
#include <QCheckBox>
#include <QStandardPaths>
#include <QRegularExpression>
#include <QProcess>
#include <QSettings>
#include <QScreen>
#include <QGuiApplication>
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
        auto *updatesButton = new QPushButton("System Updates");
        auto *welcomeButton = new QPushButton("Welcome to Redro");
        overviewButton->setObjectName("navButton");
        appsButton->setObjectName("navButton");
        widgetsButton->setObjectName("navButton");
        settingsButton->setObjectName("navButton");
        updatesButton->setObjectName("navButton");
        welcomeButton->setObjectName("navButton");
        sideLayout->addWidget(overviewButton);
        sideLayout->addWidget(appsButton);
        sideLayout->addWidget(widgetsButton);
        sideLayout->addWidget(settingsButton);
        sideLayout->addWidget(updatesButton);
        sideLayout->addWidget(welcomeButton);
        sideLayout->addStretch();

        auto *mainPanel = new QWidget(root);
        auto *mainLayout = new QVBoxLayout(mainPanel);
        auto *heading = new QLabel("Redro Desktop");
        heading->setObjectName("heading");
        mainLayout->addWidget(heading);

        content = new QWidget(mainPanel);
        contentLayout = new QVBoxLayout(content);
        mainLayout->addWidget(content);

        layout->addWidget(sidebar);
        layout->addWidget(mainPanel, 1);
        setCentralWidget(root);
        const QString locale = qEnvironmentVariable("LANG");
        if (locale.startsWith("ar") || locale.startsWith("AR")) setLayoutDirection(Qt::RightToLeft);

        connect(overviewButton, &QPushButton::clicked, this, [this] { showOverview(); });
        connect(appsButton, &QPushButton::clicked, this, [this] { showApplications(); });
        connect(widgetsButton, &QPushButton::clicked, this, [this] { showWidgets(); });
        connect(settingsButton, &QPushButton::clicked, this, [this] { showDesktopSettings(); });
        connect(updatesButton, &QPushButton::clicked, this, [this] { showUpdates(); });
        connect(welcomeButton, &QPushButton::clicked, this, [this] { showWelcome(); });
        showOverview();

        QSettings settings("Redro", "ControlCenter");
        applyRedroStyle(settings.value("appearance", "dark").toString() == "dark");
    }

    void showWelcome() {
        QMessageBox welcome(this);
        welcome.setWindowTitle("Welcome to Redro OS");
        welcome.setIcon(QMessageBox::Information);
        welcome.setTextFormat(Qt::RichText);
        welcome.setText("<h2 style=\"color:#ef3f4d\">Welcome to Redro OS</h2><p>Your desktop, your tools, your control.</p><p><b>Getting started</b><br>• Open Applications to launch installed software.<br>• Use Desktop Widgets to show or hide the clock, calendar and system monitor.<br>• Open Desktop Settings to configure displays, appearance, sound and network.<br>• Use System Updates to update installed packages without downloading a new ISO.</p><p>Redro is under active development. The dedicated Redro package repository and graphical updater are not available yet.</p>");
        welcome.setStandardButtons(QMessageBox::Ok);
        welcome.exec();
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
        addMetric("Operating system", QSysInfo::prettyProductName().isEmpty()
            ? "Linux" : QSysInfo::prettyProductName());
        addMetric("Kernel", QSysInfo::kernelVersion());
        addMetric("Processor", readCpuModel());
        addMetric("Memory", readMemorySummary());
        addMetric("System uptime", readSystemUptime());
        addMetric("Root filesystem free", storage.isValid()
            ? QString::number(storage.bytesAvailable() / (1024 * 1024)) + " MB"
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


    QString autostartDirectory() const {
        return QStandardPaths::writableLocation(QStandardPaths::ConfigLocation) + "/autostart";
    }

    bool widgetEnabled(const QString &id) const {
        const QString path = autostartDirectory() + "/redro-" + id + ".desktop";
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
        const QString contents = QString::fromUtf8(file.readAll());
        return !contents.contains(QRegularExpression("(^|\\n)Hidden=true(\\n|$)"));
    }

    bool setWidgetEnabled(const QString &id, bool enabled) {
        const QString path = autostartDirectory() + "/redro-" + id + ".desktop";
        QFile file(path);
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
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) return false;
        const QByteArray bytes = contents.toUtf8();
        if (file.write(bytes) != bytes.size()) return false;
        file.close();
        const QString config = QStandardPaths::writableLocation(QStandardPaths::HomeLocation) + "/.config/conky/" +
            (id == "clock" ? "conky.conf" : id == "calendar" ? "calendar.conf" : "system.conf");
        const QString wmClass = id == "clock" ? "RedroClockWidget" :
            id == "calendar" ? "RedroCalendarWidget" : "RedroSystemWidget";
        if (enabled) {
            if (!QProcess::startDetached("conky", {"-c", config, "--daemonize"})) return false;
            QProcess::startDetached("redro-widget-position-watch", {wmClass, config});
        } else {
            const QString pattern = QString("[c]onky -c %1").arg(config);
            QProcess::execute("pkill", {"-f", pattern});
            const QString watcherPattern = QString("[r]edro-widget-position-watch %1").arg(wmClass);
            QProcess::execute("pkill", {"-f", watcherPattern});
        }
        return true;
    }

    void showWidgets() {
        clearContent();
        auto *intro = new QLabel("Manage Redro desktop widgets. Changes apply immediately and are also saved for your next login.");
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

        auto *addWidgetButton = new QPushButton("Add more widgets", content);
        addWidgetButton->setMinimumHeight(48);
        connect(addWidgetButton, &QPushButton::clicked, this, [this] {
            const QString selected = QFileDialog::getOpenFileName(
                this, "Add a Conky widget", QDir::homePath(),
                "Conky widget configurations (*.conf *.conky);;All files (*)");
            if (selected.isEmpty()) return;
            const QFileInfo sourceInfo(selected);
            if (!sourceInfo.isFile() || sourceInfo.suffix().compare("conf", Qt::CaseInsensitive) != 0 &&
                sourceInfo.suffix().compare("conky", Qt::CaseInsensitive) != 0) {
                QMessageBox::warning(this, "Redro OS", "Choose a Conky .conf or .conky widget configuration.");
                return;
            }
            const QString widgetDirectory = QStandardPaths::writableLocation(QStandardPaths::HomeLocation) +
                "/.config/conky/custom";
            if (!QDir().mkpath(widgetDirectory)) {
                QMessageBox::warning(this, "Redro OS", "Could not create the custom widget folder.");
                return;
            }
            QString id = sourceInfo.completeBaseName().toLower();
            id.replace(QRegularExpression("[^a-z0-9_-]+"), "-");
            if (id.isEmpty()) id = "custom-widget";
            QString destination = widgetDirectory + "/" + id + ".conf";
            for (int suffix = 2; QFile::exists(destination); ++suffix)
                destination = widgetDirectory + "/" + id + "-" + QString::number(suffix) + ".conf";
            if (!QFile::copy(selected, destination)) {
                QMessageBox::warning(this, "Redro OS", "Could not copy the selected widget configuration.");
                return;
            }
            const QString desktopPath = autostartDirectory() + "/redro-custom-" +
                QFileInfo(destination).completeBaseName() + ".desktop";
            const QString desktopContents =
                "[Desktop Entry]\\nType=Application\\nName=Redro Custom Widget\\n"
                "Comment=Custom Conky desktop widget\\nExec=conky -c \"" + destination +
                "\" --daemonize\\nTerminal=false\\nOnlyShowIn=XFCE;\\n";
            QFile desktopFile(desktopPath);
            if (!desktopFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
                QFile::remove(destination);
                QMessageBox::warning(this, "Redro OS", "Could not register this widget for startup.");
                return;
            }
            const QByteArray desktopBytes = desktopContents.toUtf8();
            if (desktopFile.write(desktopBytes) != desktopBytes.size()) {
                desktopFile.close();
                QFile::remove(desktopPath);
                QFile::remove(destination);
                QMessageBox::warning(this, "Redro OS", "Could not save this widget's startup entry.");
                return;
            }
            desktopFile.close();
            if (!QProcess::startDetached("conky", {"-c", destination, "--daemonize"})) {
                QFile::remove(desktopPath);
                QMessageBox::warning(this, "Redro OS", "The widget was saved, but Conky could not start it.");
                return;
            }
            QMessageBox::information(this, "Redro OS", "Widget added. It will start automatically at your next login.");
        });
        contentLayout->addWidget(addWidgetButton);

        auto *note = new QLabel("Hide and show are reversible. Re-enabling a widget starts it now and restores its automatic startup. Drag widgets to reposition them.");
        note->setWordWrap(true);
        contentLayout->addWidget(note);
        contentLayout->addStretch();
    }


    void launchSettingsTool(const QString &tool, const QString &label) {
        const QString executable = QStandardPaths::findExecutable(tool);
        if (executable.isEmpty() || !QProcess::startDetached(executable, {})) {
            QMessageBox::warning(this, "Redro OS",
                label + " is not available in this installation.");
        }
    }

    void applyRedroStyle(bool dark) {
        if (dark) {
            setStyleSheet(
                "QMainWindow,QWidget { background:#171719; color:#f4f4f5; }"
                "#sidebar { background:#202023; }"
                "#brand { color:#ef3f4d; font-size:26px; font-weight:800; padding:18px 8px; }"
                "#heading { color:#ef3f4d; font-size:25px; font-weight:700; padding:8px; }"
                "#navButton,QPushButton { background:#2b2b30; border:0; border-radius:8px; padding:11px; text-align:left; }"
                "#navButton:hover,QPushButton:hover { background:#791c24; }"
                "#metric { background:#252529; border:1px solid #39393f; border-radius:10px; padding:18px; }"
                "QLineEdit,QListWidget { background:#222226; border:1px solid #3b3b42; border-radius:8px; padding:8px; }"
            );
        } else {
            setStyleSheet(
                "QMainWindow,QWidget { background:#f5f5f6; color:#202024; }"
                "#sidebar { background:#e8e8eb; }"
                "#brand { color:#c92736; font-size:26px; font-weight:800; padding:18px 8px; }"
                "#heading { color:#c92736; font-size:25px; font-weight:700; padding:8px; }"
                "#navButton,QPushButton { background:#dedee3; color:#202024; border:0; border-radius:8px; padding:11px; text-align:left; }"
                "#navButton:hover,QPushButton:hover { background:#f2c9cd; }"
                "#metric { background:#ffffff; border:1px solid #d6d6dc; border-radius:10px; padding:18px; }"
                "QLineEdit,QListWidget { background:#ffffff; color:#202024; border:1px solid #c9c9d0; border-radius:8px; padding:8px; }"
            );
        }
    }

    void setRedroTheme(bool dark) {
        QSettings settings("Redro", "ControlCenter");
        settings.setValue("appearance", dark ? "dark" : "light");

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

    bool readXfconfBool(const QString &channel, const QString &property, bool fallback) const {
        const QString executable = QStandardPaths::findExecutable("xfconf-query");
        if (executable.isEmpty()) return fallback;
        QProcess process;
        process.start(executable, {"-c", channel, "-p", property});
        if (!process.waitForFinished(2500) || process.exitCode() != 0) return fallback;
        const QString value = QString::fromUtf8(process.readAllStandardOutput()).trimmed().toLower();
        return value == "true" || value == "1" || value == "yes";
    }

    bool writeXfconfBool(const QString &channel, const QString &property, bool enabled) const {
        const QString executable = QStandardPaths::findExecutable("xfconf-query");
        if (executable.isEmpty()) return false;
        QProcess process;
        process.start(executable, {"-c", channel, "-p", property, "--create", "-t", "bool", "-s", enabled ? "true" : "false"});
        return process.waitForFinished(3000) && process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
    }

    void showDesktopSettings() {
        clearContent();
        auto *intro = new QLabel(
            "Open the native XFCE settings panels. These tools change the actual Linux desktop, not a web preview.");
        intro->setWordWrap(true);
        contentLayout->addWidget(intro);

        auto *enhancementTitle = new QLabel("DESKTOP ENHANCEMENTS", content);
        enhancementTitle->setStyleSheet("color:#ef3f4d;font-weight:700;padding-top:12px;");
        contentLayout->addWidget(enhancementTitle);

        auto *compositorToggle = new QCheckBox("Enable desktop compositing and transparency", content);
        compositorToggle->setChecked(readXfconfBool("xfwm4", "/general/use_compositing", true));
        connect(compositorToggle, &QCheckBox::toggled, this, [this](bool enabled) {
            if (!writeXfconfBool("xfwm4", "/general/use_compositing", enabled)) {
                QMessageBox::warning(this, "Redro OS", "Could not change the desktop compositor setting.");
            }
        });
        contentLayout->addWidget(compositorToggle);

        auto *shadowToggle = new QCheckBox("Show window frame shadows", content);
        shadowToggle->setChecked(readXfconfBool("xfwm4", "/general/show_frame_shadow", true));
        connect(shadowToggle, &QCheckBox::toggled, this, [this](bool enabled) {
            if (!writeXfconfBool("xfwm4", "/general/show_frame_shadow", enabled)) {
                QMessageBox::warning(this, "Redro OS", "Could not change window shadow settings.");
            }
        });
        contentLayout->addWidget(shadowToggle);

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
            {"File manager", "nemo"}
        };

        for (const auto &panel : panels) {
            auto *button = new QPushButton(panel.first, content);
            button->setMinimumHeight(48);
            connect(button, &QPushButton::clicked, this,
                [this, command = panel.second, label = panel.first] {
                    if (command == "xfce4-panel --preferences") {
                        const QString executable = QStandardPaths::findExecutable("xfce4-panel");
                        if (executable.isEmpty() || !QProcess::startDetached(executable, {"--preferences"}))
                            QMessageBox::warning(this, "Redro OS", "Panel preferences are not available.");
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

    void showUpdates() {
        clearContent();
        auto *title = new QLabel("SYSTEM UPDATES", content);
        title->setStyleSheet("color:#ef3f4d;font-size:20px;font-weight:800;padding:8px;");
        contentLayout->addWidget(title);
        auto *status = new QLabel("Redro currently uses the signed Arch Linux repositories for system package updates. The dedicated signed Redro repository is not active yet.", content);
        status->setWordWrap(true);
        contentLayout->addWidget(status);
        auto *details = new QLabel("Select Check and install updates to open the package manager in a terminal. Review the package transaction and confirm it there. No ISO download or reinstall is required for routine package updates.", content);
        details->setWordWrap(true);
        contentLayout->addWidget(details);
        auto *updateButton = new QPushButton("Check and install system updates", content);
        updateButton->setMinimumHeight(52);
        connect(updateButton, &QPushButton::clicked, this, [this] {
            const QString terminal = QStandardPaths::findExecutable("xfce4-terminal");
            const QString pkexec = QStandardPaths::findExecutable("pkexec");
            const QString pacman = QStandardPaths::findExecutable("pacman");
            if (terminal.isEmpty() || pkexec.isEmpty() || pacman.isEmpty()) {
                QMessageBox::warning(this, "Redro OS", "The terminal, PolicyKit authorization tool, or pacman is unavailable.");
                return;
            }
            if (!QProcess::startDetached(terminal, {"--title=Redro System Updates", "--command=pkexec pacman -Syu"})) {
                QMessageBox::warning(this, "Redro OS", "Could not open the system update terminal.");
            }
        });
        contentLayout->addWidget(updateButton);
        auto *warning = new QLabel("Important: this is a working terminal-based Arch package updater, not the planned graphical Redro updater. Review removals and package changes before approving. Do not interrupt pacman while it is applying a transaction.", content);
        warning->setWordWrap(true);
        warning->setStyleSheet("color:#ef3f4d;padding:12px;");
        contentLayout->addWidget(warning);
        contentLayout->addStretch();
    }

    void showApplications() {
        clearContent();
        auto *search = new QLineEdit(content);
        search->setPlaceholderText("Search installed applications");
        auto *list = new QListWidget(content);
        contentLayout->addWidget(search);
        contentLayout->addWidget(list, 1);

        const auto populate = [this, list](const QString &query) {
            list->clear();
            if (!applications) return;
            for (guint i = 0; i < applications->len; ++i) {
                auto *app = static_cast<RedroAppInfo *>(g_ptr_array_index(applications, i));
                const QString name = QString::fromUtf8(app->name);
                if (!query.isEmpty() && !name.contains(query, Qt::CaseInsensitive)) continue;
                auto *row = new QListWidgetItem(name, list);
                row->setData(Qt::UserRole, QString::fromUtf8(app->desktop_id));
            }
            if (list->count() == 0) {
                auto *empty = new QListWidgetItem("No matching applications found", list);
                empty->setFlags(Qt::NoItemFlags);
            }
        };
        populate({});
        connect(search, &QLineEdit::textChanged, this, populate);
        connect(list, &QListWidget::itemDoubleClicked, this,
            [this](QListWidgetItem *item) {
                const QByteArray id = item->data(Qt::UserRole).toString().toUtf8();
                GError *error = nullptr;
                if (!redro_app_catalog_launch(id.constData(), &error)) {
                    QMessageBox::warning(this, "Redro OS",
                        error ? QString::fromUtf8(error->message) : "Unable to launch application");
                    if (error) g_error_free(error);
                }
            });
        auto *hint = new QLabel("Double-click an application to open it.");
        contentLayout->addWidget(hint);
    }
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    app.setApplicationName("Redro OS");
    RedroWindow window;
    if (app.arguments().contains("--welcome")) {
        QSettings welcomeSettings("Redro", "ControlCenter");
        if (welcomeSettings.value("welcomeShown", false).toBool()) return 0;
        QTimer::singleShot(100, &window, [&window, &welcomeSettings, &app] {
            window.showWelcome();
            welcomeSettings.setValue("welcomeShown", true);
            app.quit();
        });
        return app.exec();
    }
    window.show();
    const int result = app.exec();
    return result;
}
