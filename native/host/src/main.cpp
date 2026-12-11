#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QLabel>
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
#include <QTimer>
#include <QTextEdit>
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
        auto *updatesButton = new QPushButton("Software Updates");
        overviewButton->setObjectName("navButton");
        appsButton->setObjectName("navButton");
        widgetsButton->setObjectName("navButton");
        settingsButton->setObjectName("navButton");
        updatesButton->setObjectName("navButton");
        sideLayout->addWidget(overviewButton);
        sideLayout->addWidget(appsButton);
        sideLayout->addWidget(widgetsButton);
        sideLayout->addWidget(settingsButton);
        sideLayout->addWidget(updatesButton);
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
        const QString locale = qEnvironmentVariable("LANG");
        if (locale.startsWith("ar") || locale.startsWith("AR")) setLayoutDirection(Qt::RightToLeft);

        connect(overviewButton, &QPushButton::clicked, this, [this] { showOverview(); });
        connect(appsButton, &QPushButton::clicked, this, [this] { showApplications(); });
        connect(widgetsButton, &QPushButton::clicked, this, [this] { showWidgets(); });
        connect(settingsButton, &QPushButton::clicked, this, [this] { showDesktopSettings(); });
        connect(updatesButton, &QPushButton::clicked, this, [this] { showUpdates(); });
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
        return !contents.contains(QRegularExpression("(^|\n)Hidden=true(\n|$)"));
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

        const QString config = QDir::homePath() + "/.config/conky/" +
            (id == "clock" ? "conky.conf" : id == "calendar" ? "calendar.conf" : "system.conf");
        const QString wmClass = id == "clock" ? "RedroClockWidget" :
            id == "calendar" ? "RedroCalendarWidget" : "RedroSystemWidget";
        if (enabled) {
            if (!QProcess::startDetached("conky", {"-c", config, "--daemonize"})) return false;
            QProcess::startDetached("redro-widget-position-watch", {wmClass, config});
        } else {
            QProcess::execute("pkill", {"-f", QString("[c]onky -c %1").arg(config)});
            QProcess::execute("pkill", {"-f", QString("[r]edro-widget-position-watch %1").arg(wmClass)});
        }
        return true;
    }

    void showWidgets() {
        clearContent();
        auto *intro = new QLabel("Manage Redro desktop widgets. Show and hide them instantly, drag to reposition, and import additional Conky widgets.");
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
            const QString selected = QFileDialog::getOpenFileName(this, "Add a Conky widget",
                QDir::homePath(), "Conky widget configurations (*.conf *.conky)");
            if (selected.isEmpty()) return;
            const QFileInfo source(selected);
            if (!source.isFile() || (source.suffix().compare("conf", Qt::CaseInsensitive) != 0 &&
                source.suffix().compare("conky", Qt::CaseInsensitive) != 0)) {
                QMessageBox::warning(this, "Redro OS", "Choose a Conky .conf or .conky file.");
                return;
            }
            const QString folder = QDir::homePath() + "/.config/conky/custom";
            if (!QDir().mkpath(folder)) {
                QMessageBox::warning(this, "Redro OS", "Could not create the custom widget folder.");
                return;
            }
            QString id = source.completeBaseName().toLower();
            id.replace(QRegularExpression("[^a-z0-9_-]+"), "-");
            if (id.isEmpty()) id = "custom-widget";
            QString destination = folder + "/" + id + ".conf";
            for (int n = 2; QFile::exists(destination); ++n)
                destination = folder + "/" + id + "-" + QString::number(n) + ".conf";
            if (!QFile::copy(selected, destination)) {
                QMessageBox::warning(this, "Redro OS", "Could not copy the widget file.");
                return;
            }
            const QString autostart = autostartDirectory() + "/redro-custom-" +
                QFileInfo(destination).completeBaseName() + ".desktop";
            const QString desktop = "[Desktop Entry]\nType=Application\nName=Redro Custom Widget\n"
                "Exec=conky -c \"" + destination + "\" --daemonize\nTerminal=false\nOnlyShowIn=XFCE;\n";
            QFile entry(autostart);
            if (!entry.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate) ||
                entry.write(desktop.toUtf8()) != desktop.toUtf8().size()) {
                QFile::remove(destination);
                QMessageBox::warning(this, "Redro OS", "Could not register the widget for startup.");
                return;
            }
            entry.close();
            if (!QProcess::startDetached("conky", {"-c", destination, "--daemonize"}))
                QMessageBox::warning(this, "Redro OS", "The widget was saved but could not be started.");
            else
                QMessageBox::information(this, "Redro OS", "Widget added and started. It will also start at login.");
        });
        contentLayout->addWidget(addWidgetButton);

        auto *note = new QLabel("To reposition a gadget, drag its window on the desktop. Use XFCE window controls to minimize or close it.");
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
            const QString theme = dark ? "Redro-Dark" : "Redro-Light";
            process.start(executable, {"-c", "xsettings", "-p", "/Net/ThemeName", "-s", theme});
            if (!process.waitForFinished(3000) || process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0) {
                QMessageBox::warning(this, "Redro OS",
                    "Redro appearance was saved, but XFCE could not update its GTK theme.");
            }
            QProcess icons;
            icons.start(executable, {"-c", "xsettings", "-p", "/Net/IconThemeName", "-s",
                dark ? "Papirus-Dark" : "Papirus"});
            icons.waitForFinished(3000);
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
        darkButton->setMinimumHeight(48);
        lightButton->setMinimumHeight(48);
        darkButton->setToolTip("Apply the native Redro charcoal and crimson desktop theme");
        lightButton->setToolTip("Apply the native Redro light desktop theme");
        connect(darkButton, &QPushButton::clicked, this, [this] { setRedroTheme(true); });
        connect(lightButton, &QPushButton::clicked, this, [this] { setRedroTheme(false); });
        contentLayout->addWidget(darkButton);
        contentLayout->addWidget(lightButton);

        auto *themeNote = new QLabel("Themes update GTK applications and the Control Center. Papirus icons are selected by the desktop profile.", content);
        themeNote->setWordWrap(true);
        contentLayout->addWidget(themeNote);

        auto *updatesTitle = new QLabel("SOFTWARE UPDATES", content);
        updatesTitle->setStyleSheet("color:#ef3f4d;font-weight:700;padding-top:16px;");
        contentLayout->addWidget(updatesTitle);
        auto *updateButton = new QPushButton("Open Software Update Center", content);
        updateButton->setMinimumHeight(48);
        connect(updateButton, &QPushButton::clicked, this, [this] { showUpdates(); });
        contentLayout->addWidget(updateButton);
        auto *updateNote = new QLabel("View available package versions and install updates from your configured Arch repositories.", content);
        updateNote->setWordWrap(true);
        contentLayout->addWidget(updateNote);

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
        auto *title = new QLabel("Software Update Center", content);
        title->setStyleSheet("font-size:22px;font-weight:700;color:#ef3f4d;");
        contentLayout->addWidget(title);

        auto *summary = new QLabel("Check installed packages against your configured repositories. Review the available updates before installing them.", content);
        summary->setWordWrap(true);
        contentLayout->addWidget(summary);

        auto *status = new QLabel("Update information has not been refreshed yet.", content);
        status->setWordWrap(true);
        contentLayout->addWidget(status);

        auto *list = new QListWidget(content);
        list->setMinimumHeight(220);
        contentLayout->addWidget(list, 1);

        auto *refresh = new QPushButton("Refresh update list", content);
        auto *install = new QPushButton("Install all updates", content);
        refresh->setMinimumHeight(46);
        install->setMinimumHeight(46);
        contentLayout->addWidget(refresh);
        contentLayout->addWidget(install);

        connect(refresh, &QPushButton::clicked, this, [this, list, status, refresh, install] {
            const QString executable = QStandardPaths::findExecutable("checkupdates");
            if (executable.isEmpty()) {
                status->setText("The update checker is missing. Install pacman-contrib to enable update detection.");
                list->clear();
                install->setEnabled(false);
                return;
            }

            refresh->setEnabled(false);
            install->setEnabled(false);
            status->setText("Checking repositories for available updates...");
            list->clear();

            QProcess process;
            process.start(executable, {});
            if (!process.waitForStarted(5000) || !process.waitForFinished(120000)) {
                process.kill();
                process.waitForFinished(3000);
                status->setText("The update check timed out or could not start. Check your network and repository configuration.");
                refresh->setEnabled(true);
                return;
            }

            const QString output = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
            const QString errors = QString::fromUtf8(process.readAllStandardError()).trimmed();
            const int exitCode = process.exitCode();
            if (process.exitStatus() != QProcess::NormalExit || (exitCode != 0 && exitCode != 2)) {
                status->setText(errors.isEmpty() ? "Could not check updates. Check repository and network status." : errors);
                refresh->setEnabled(true);
                return;
            }

            const QStringList updates = output.split('\n', Qt::SkipEmptyParts);
            for (const QString &entry : updates) {
                auto *item = new QListWidgetItem(entry, list);
                item->setToolTip(entry);
            }

            if (updates.isEmpty() || exitCode == 2) {
                status->setText("Your installed packages are up to date.");
                install->setEnabled(false);
            } else {
                status->setText(QString::number(updates.size()) + " package update(s) are available.");
                install->setEnabled(true);
            }
            refresh->setEnabled(true);
        });

        connect(install, &QPushButton::clicked, this, [this, status] {
            const auto answer = QMessageBox::question(this, "Install system updates",
                "Install all available package updates now? Pacman may ask for your password and confirmation.",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
            if (answer != QMessageBox::Yes) return;
            const QString terminal = QStandardPaths::findExecutable("xfce4-terminal");
            if (terminal.isEmpty() || !QProcess::startDetached(terminal,
                {"--title=Redro Software Updates", "--command=sudo pacman -Syu"})) {
                QMessageBox::warning(this, "Redro OS", "Could not start the package update process.");
                return;
            }
            status->setText("The package manager was opened in a terminal. Follow its progress and restart if requested.");
        });

        auto *note = new QLabel("This first Update Center release checks and installs packages from configured Arch repositories. Redro's own signed update repository and automatic background updates are not yet available.", content);
        note->setWordWrap(true);
        contentLayout->addWidget(note);
        refresh->click();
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


static bool showRegionSetup() {
    QSettings settings("Redro", "FirstRun");
    if (settings.value("regionSetupComplete", false).toBool()) return true;

    QDialog dialog;
    dialog.setWindowTitle("Personalize Redro OS");
    dialog.setMinimumWidth(360);
    auto *layout = new QVBoxLayout(&dialog);
    auto *heading = new QLabel("Choose your Syrian governorate");
    heading->setStyleSheet("font-size:22px;font-weight:700;color:#ef3f4d;");
    auto *description = new QLabel(
        "Redro will use a regional photograph as your desktop background. "
        "You can change it later in Desktop Settings.");
    description->setWordWrap(true);
    auto *regions = new QComboBox(&dialog);
    regions->addItem("Choose a governorate…", "");
    regions->addItem("Aleppo — حلب", "aleppo.png");
    regions->addItem("Damascus — دمشق", "damascus.png");
    regions->addItem("Rural Damascus — ريف دمشق", "redro-wallpaper.svg");
    regions->addItem("Homs — حمص", "homs.png");
    regions->addItem("Hama — حماة", "hama.png");
    regions->addItem("Latakia — اللاذقية", "lattakia.png");
    regions->addItem("Tartus — طرطوس", "tartus.png");
    regions->addItem("Idlib — إدلب", "redro-wallpaper.svg");
    regions->addItem("Deir ez-Zor — دير الزور", "deir-ez-zor.png");
    regions->addItem("Raqqa — الرقة", "raqqa.png");
    regions->addItem("Hasakah — الحسكة", "hasakah.png");
    regions->addItem("Daraa — درعا", "redro-wallpaper.svg");
    regions->addItem("As-Suwayda — السويداء", "redro-wallpaper.svg");
    regions->addItem("Quneitra — القنيطرة", "quneitra.png");

    auto *apply = new QPushButton("Use my governorate", &dialog);
    auto *outside = new QPushButton("I'm outside Syria — use Redro wallpaper", &dialog);
    apply->setMinimumHeight(46);
    outside->setMinimumHeight(46);
    layout->addWidget(heading);
    layout->addWidget(description);
    layout->addWidget(regions);
    layout->addWidget(apply);
    layout->addWidget(outside);

    const auto applyWallpaper = [&dialog](const QString &filename, const QString &region) {
        const QString path = "/usr/share/backgrounds/redro/" + filename;
        if (!QFile::exists(path)) {
            QMessageBox::warning(&dialog, "Redro OS",
                "The selected wallpaper is missing. The Redro default wallpaper will be used.");
            return false;
        }

        const QString executable = QStandardPaths::findExecutable("xfconf-query");
        if (executable.isEmpty()) {
            QMessageBox::warning(&dialog, "Redro OS",
                "XFCE settings are unavailable. The setup will remain available next login.");
            return false;
        }

        const QString property = "/backdrop/screen0/monitor0/workspace0/last-image";
        QProcess process;
        process.start(executable, {"-c", "xfce4-desktop", "-p", property, "-s", path});
        if (!process.waitForFinished(4000) || process.exitStatus() != QProcess::NormalExit ||
            process.exitCode() != 0) {
            QProcess createProperty;
            createProperty.start(executable, {"-c", "xfce4-desktop", "-p", property,
                "-n", "-t", "string", "-s", path});
            if (!createProperty.waitForFinished(4000) ||
                createProperty.exitStatus() != QProcess::NormalExit ||
                createProperty.exitCode() != 0) {
                QMessageBox::warning(&dialog, "Redro OS",
                    "Could not apply the wallpaper. The setup will remain available next login.");
                return false;
            }
        }

        QProcess::startDetached("xfdesktop", {"--reload"});
        QSettings firstRun("Redro", "FirstRun");
        firstRun.setValue("governorate", region);
        firstRun.setValue("wallpaper", filename);
        firstRun.setValue("regionSetupComplete", true);
        dialog.accept();
        return true;
    };

    QObject::connect(apply, &QPushButton::clicked, &dialog, [&] {
        if (regions->currentIndex() == 0) {
            QMessageBox::information(&dialog, "Redro OS", "Please choose your governorate first.");
            return;
        }
        applyWallpaper(regions->currentData().toString(), regions->currentText());
    });
    QObject::connect(outside, &QPushButton::clicked, &dialog, [&] {
        applyWallpaper("redro-wallpaper.svg", "outside-syria");
    });

    return dialog.exec() == QDialog::Accepted;
}

static void showRedroWelcome() {
    QMessageBox dialog;
    dialog.setWindowTitle("Welcome to Redro OS");
    dialog.setIcon(QMessageBox::Information);
    dialog.setTextFormat(Qt::RichText);
    dialog.setText("<h2 style='color:#ef3340'>Welcome to Redro OS</h2>"
        "<p>A focused Linux desktop built around Redro's dark and crimson identity.</p>"
        "<p><b>Getting started</b><br>Open Applications to launch software, use Desktop Widgets to manage your clock and system monitor, and open Desktop Settings to choose a theme or configure your devices.</p>"
        "<p><b>Install Redro OS</b><br>The guided installer opens from the desktop shortcut. Review the target disk and partition choices carefully before confirming installation.</p>"
        "<p><b>Software Update Center</b><br>Open Software Updates to refresh the package list, review available versions, and install updates from your configured repositories.</p>"
        "<p><b>Included applications</b><br>Redro includes Firefox, GIMP, VLC, LibreOffice, Thunderbird, and common desktop utilities.</p>");
    auto *controlButton = dialog.addButton("Explore Redro Control Center", QMessageBox::ActionRole);
    auto *installButton = dialog.addButton("Open installer", QMessageBox::ActionRole);
    auto *filesButton = dialog.addButton("Open file manager", QMessageBox::ActionRole);
    dialog.addButton(QMessageBox::Ok);
    dialog.exec();
    if (dialog.clickedButton() == controlButton) {
        const QString executable = QStandardPaths::findExecutable("redro-shell");
        if (!executable.isEmpty()) QProcess::startDetached(executable, {});
    } else if (dialog.clickedButton() == installButton) {
        const QString terminal = QStandardPaths::findExecutable("xfce4-terminal");
        if (!terminal.isEmpty())
            QProcess::startDetached(terminal, {"--title=Install Redro OS", "--command=/usr/local/bin/redro-installer"});
    } else if (dialog.clickedButton() == filesButton) {
        const QString executable = QStandardPaths::findExecutable("nemo");
        if (!executable.isEmpty()) QProcess::startDetached(executable, {});
    }
}

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    if (app.arguments().contains("--welcome") || app.arguments().contains("--welcome-again")) {
        QSettings settings("Redro", "FirstRun");
        const bool forceWelcome = app.arguments().contains("--welcome-again");
        if (forceWelcome || !settings.value("welcomeShown", false).toBool()) {
            const bool regionReady = showRegionSetup();
            showRedroWelcome();
            if (regionReady) settings.setValue("welcomeShown", true);
        }
        return 0;
    }
    app.setApplicationName("Redro OS");
    RedroWindow window;
    window.show();
    const int result = app.exec();
    return result;
}
