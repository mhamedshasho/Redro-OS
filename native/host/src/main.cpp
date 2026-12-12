#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QLabel>
#include <QPixmap>
#include <QListWidget>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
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
#include <QDateTime>
#include <QDirIterator>
#include <QListView>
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
        sidebar->setMinimumWidth(220);
        sidebar->setMaximumWidth(280);
        auto *sideLayout = new QVBoxLayout(sidebar);
        auto *brand = new QLabel("REDRO");
        brand->setObjectName("brand");
        sideLayout->addWidget(brand);

        auto *overviewButton = new QPushButton("Home  ·  Overview");
        auto *appsButton = new QPushButton("Apps  ·  Applications");
        auto *widgetsButton = new QPushButton("Personalization  ·  Widgets");
        auto *settingsButton = new QPushButton("System  ·  Settings");
        auto *updatesButton = new QPushButton("Windows Update  ·  Software Updates");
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
        auto *heading = new QLabel("Redro Control Center");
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
        const bool darkAppearance = settings.value("appearance", "dark").toString() == "dark";
        applyRedroStyle(darkAppearance);
        setGtkAppearance(darkAppearance);
    }

~RedroWindow() override {
        if (applications) g_ptr_array_unref(applications);
    }

    void openUpdatesFromCommandLine() {
        showUpdates();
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
        addMetric("Desktop environment", desktop && *desktop ? QString::fromUtf8(desktop) : "KDE Plasma (default)");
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

        const QString mode = id == "clock" ? "--clock" : id == "calendar" ? "--calendar" : "--system";
        if (enabled) {
            const QString executable = QStandardPaths::findExecutable("redro-widget");
            if (executable.isEmpty() || !QProcess::startDetached(executable, {mode})) return false;
        } else {
            QProcess::execute("pkill", {"-f", QString("[r]edro-widget %1").arg(mode)});
        }
        return true;
    }

    void showWidgets() {
        clearContent();
        auto *intro = new QLabel("Manage native Redro Qt widgets. Show and hide them instantly, drag them to reposition, and keep their positions between logins.");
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

        auto *note = new QLabel("To reposition a widget, drag its surface on the desktop. Positions are saved automatically. The native Qt widgets do not execute imported configuration files.");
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
                "#navButton,QPushButton { background:#2b2b30; border:0; border-radius:8px; padding:13px 14px; text-align:left; font-size:13px; }"
                "#navButton:hover,QPushButton:hover { background:#791c24; }"
                "#navButton:focus,QPushButton:focus { border:1px solid #ef3f4d; }"
                "#metric { background:#252529; border:1px solid #39393f; border-radius:10px; padding:18px; }"
                "QLineEdit,QListWidget { background:#222226; border:1px solid #3b3b42; border-radius:8px; padding:8px; }"
            );
        } else {
            setStyleSheet(
                "QMainWindow,QWidget { background:#f5f5f6; color:#202024; }"
                "#sidebar { background:#e8e8eb; }"
                "#brand { color:#c92736; font-size:26px; font-weight:800; padding:18px 8px; }"
                "#heading { color:#c92736; font-size:25px; font-weight:700; padding:8px; }"
                "#navButton,QPushButton { background:#dedee3; color:#202024; border:0; border-radius:8px; padding:13px 14px; text-align:left; font-size:13px; }"
                "#navButton:hover,QPushButton:hover { background:#f2c9cd; }"
                "#metric { background:#ffffff; border:1px solid #d6d6dc; border-radius:10px; padding:18px; }"
                "QLineEdit,QListWidget { background:#ffffff; color:#202024; border:1px solid #c9c9d0; border-radius:8px; padding:8px; }"
            );
        }
    }

    void setGtkAppearance(bool dark) {
        const QString configRoot = QStandardPaths::writableLocation(QStandardPaths::ConfigLocation);
        const QString theme = dark ? "Redro-Dark" : "Redro-Light";
        const QString icons = dark ? "Papirus-Dark" : "Papirus";
        for (const QString &version : {QString("gtk-3.0"), QString("gtk-4.0")}) {
            const QString directory = configRoot + "/" + version;
            if (!QDir().mkpath(directory)) continue;
            QSettings gtkSettings(directory + "/settings.ini", QSettings::IniFormat);
            gtkSettings.beginGroup("Settings");
            gtkSettings.setValue("gtk-theme-name", theme);
            gtkSettings.setValue("gtk-icon-theme-name", icons);
            gtkSettings.setValue("gtk-application-prefer-dark-theme", dark);
            gtkSettings.endGroup();
            gtkSettings.sync();
        }
    }

    void setRedroTheme(bool dark) {
        QSettings settings("Redro", "ControlCenter");
        settings.setValue("appearance", dark ? "dark" : "light");

        const QString colorScheme = dark ? "Redro-Dark" : "Redro-Light";
        const QString plasmaColors = QStandardPaths::findExecutable("plasma-apply-colorscheme");
        if (plasmaColors.isEmpty() || !QProcess::startDetached(plasmaColors, {colorScheme})) {
            QMessageBox::warning(this, "Redro OS",
                "The KDE color scheme could not be applied. Confirm that the Redro color schemes are installed.");
        }
        const QString kwriteconfig = QStandardPaths::findExecutable("kwriteconfig6");
        if (!kwriteconfig.isEmpty()) {
            QProcess::startDetached(kwriteconfig, {"--file", "kdeglobals", "--group", "Icons",
                "--key", "Theme", dark ? "Papirus-Dark" : "Papirus"});
        }
        setGtkAppearance(dark);
        applyRedroStyle(dark);
    }

    void showWallpaperGallery() {
        QDialog dialog(this);
        dialog.setWindowTitle("Redro Wallpaper Gallery");
        dialog.setMinimumSize(680, 500);
        auto *layout = new QVBoxLayout(&dialog);
        auto *intro = new QLabel(
            "Choose a Redro background or a wallpaper supplied by KDE. Your selection is saved for this desktop session.", &dialog);
        intro->setWordWrap(true);
        layout->addWidget(intro);

        auto *list = new QListWidget(&dialog);
        list->setViewMode(QListView::IconMode);
        list->setIconSize(QSize(160, 90));
        list->setGridSize(QSize(190, 132));
        list->setResizeMode(QListView::Adjust);
        list->setMovement(QListView::Static);
        list->setWrapping(true);
        list->setWordWrap(true);
        list->setSelectionMode(QAbstractItemView::SingleSelection);
        layout->addWidget(list, 1);

        QStringList roots = {
            "/usr/share/backgrounds/redro",
            "/usr/share/wallpapers",
            "/usr/share/backgrounds"
        };
        QStringList seen;
        const QStringList filters = {"*.png", "*.jpg", "*.jpeg", "*.webp"};
        for (const QString &root : roots) {
            if (!QDir(root).exists()) continue;
            QDirIterator iterator(root, filters, QDir::Files, QDirIterator::Subdirectories);
            while (iterator.hasNext() && list->count() < 72) {
                const QString path = iterator.next();
                if (seen.contains(path)) continue;
                seen.append(path);
                const QPixmap source(path);
                if (source.isNull()) continue;
                const QPixmap preview = source.scaled(160, 90, Qt::KeepAspectRatioByExpanding,
                    Qt::SmoothTransformation);
                auto *item = new QListWidgetItem(QIcon(preview),
                    QFileInfo(path).completeBaseName().replace('_', ' '));
                item->setData(Qt::UserRole, path);
                item->setToolTip(path);
                list->addItem(item);
            }
            if (list->count() >= 72) break;
        }

        if (list->count() == 0) {
            auto *empty = new QLabel("No installed wallpapers were found. Use Browse to choose an image file.", &dialog);
            empty->setWordWrap(true);
            layout->addWidget(empty);
        }

        auto *buttons = new QHBoxLayout();
        auto *browse = new QPushButton("Browse for image…", &dialog);
        auto *apply = new QPushButton("Apply selected wallpaper", &dialog);
        auto *close = new QPushButton("Close", &dialog);
        apply->setEnabled(false);
        buttons->addWidget(browse);
        buttons->addStretch();
        buttons->addWidget(apply);
        buttons->addWidget(close);
        layout->addLayout(buttons);

        const auto applyImage = [this, &dialog](const QString &path) {
            const QString executable = QStandardPaths::findExecutable("plasma-apply-wallpaperimage");
            if (executable.isEmpty()) {
                QMessageBox::warning(&dialog, "Redro OS",
                    "The KDE wallpaper command is not available in this installation.");
                return;
            }
            if (!QProcess::startDetached(executable, {path})) {
                QMessageBox::warning(&dialog, "Redro OS",
                    "The selected wallpaper could not be applied.");
                return;
            }
            QSettings settings("Redro", "ControlCenter");
            settings.setValue("wallpaper", path);
            dialog.accept();
        };

        connect(list, &QListWidget::itemSelectionChanged, &dialog,
            [list, apply] { apply->setEnabled(list->currentItem() != nullptr); });
        connect(apply, &QPushButton::clicked, &dialog, [list, applyImage] {
            if (auto *item = list->currentItem())
                applyImage(item->data(Qt::UserRole).toString());
        });
        connect(browse, &QPushButton::clicked, &dialog, [&dialog, applyImage] {
            const QString path = QFileDialog::getOpenFileName(&dialog,
                "Choose a desktop background", "/usr/share/backgrounds",
                "Images (*.png *.jpg *.jpeg *.webp *.bmp)");
            if (!path.isEmpty()) applyImage(path);
        });
        connect(close, &QPushButton::clicked, &dialog, &QDialog::reject);
        dialog.exec();
    }

    void showDesktopSettings() {
        clearContent();
        auto *title = new QLabel("System  ·  Settings", content);
        title->setStyleSheet("font-size:22px;font-weight:700;color:#ef3f4d;");
        contentLayout->addWidget(title);

        auto *intro = new QLabel(
            "A Windows-style settings hub for real Linux controls. Search by name, open a category, and use the native KDE or NetworkManager page for the change. "
            "Unavailable hardware and services are reported instead of shown as fake switches.", content);
        intro->setWordWrap(true);
        contentLayout->addWidget(intro);

        auto *search = new QLineEdit(content);
        search->setPlaceholderText("Search settings  ·  Display, Wi-Fi, sound, apps...");
        search->setClearButtonEnabled(true);
        contentLayout->addWidget(search);

        QList<QPushButton *> settingButtons;
        QList<QPair<QLabel *, QList<QWidget *>>> categories;
        int activeCategory = -1;
        const auto addCategory = [this, &categories, &activeCategory](const QString &name) {
            auto *heading = new QLabel(name.toUpper(), content);
            heading->setStyleSheet("color:#ef3f4d;font-weight:700;padding-top:14px;");
            contentLayout->addWidget(heading);
            categories.append(qMakePair(heading, QList<QWidget *>{}));
            activeCategory = categories.size() - 1;
        };
        const auto addSetting = [this, &settingButtons, &categories, &activeCategory](const QString &name,
            const QString &keywords, const QString &tool, const QString &label,
            const QStringList &arguments = QStringList()) {
            auto *button = new QPushButton(name, content);
            button->setMinimumHeight(46);
            button->setProperty("searchText", (name + " " + keywords).toCaseFolded());
            settingButtons.append(button);
            if (activeCategory >= 0) categories[activeCategory].second.append(button);
            connect(button, &QPushButton::clicked, this,
                [this, tool, label, arguments] {
                    const QString executable = QStandardPaths::findExecutable(tool);
                    if (executable.isEmpty() || !QProcess::startDetached(executable, arguments)) {
                        QMessageBox::warning(this, "Redro OS",
                            label + " is not available in this installation.");
                    }
                });
            contentLayout->addWidget(button);
        };

        addCategory("System");
        addSetting("Display and monitors", "screen resolution refresh rate scaling", "systemsettings", "Display settings", {"--show", "kcm_kscreen"});
        addSetting("Sound and audio devices", "volume microphone output input", "pavucontrol", "Audio settings");
        addSetting("Power and battery", "sleep energy battery lid", "systemsettings", "Power settings", {"--show", "kcm_powerdevil"});
        addSetting("Notifications", "alerts do not disturb", "systemsettings", "Notification settings", {"--show", "kcm_notifications"});
        addSetting("Window behavior and workspaces", "multitasking windows workspaces", "systemsettings", "Window manager settings", {"--show", "kcm_kwinoptions"});
        addSetting("Window manager advanced options", "compositor effects focus", "systemsettings", "Window manager tweaks", {"--show", "kcm_kwin_effects"});
        addSetting("Session and startup", "startup login autostart", "systemsettings", "Session settings", {"--show", "kcm_autostart"});

        addCategory("Bluetooth & devices");
        addSetting("Mouse and touchpad", "pointer scrolling touchpad", "systemsettings", "Mouse settings", {"--show", "kcm_mouse"});
        addSetting("Bluetooth and paired devices", "bluetooth wireless headphones devices", "systemsettings", "Bluetooth settings", {"--show", "kcm_bluetooth"});
        addSetting("Printers and scanners", "printer scanner printing", "systemsettings", "Printer settings", {"--show", "kcm_printer_manager"});
        addSetting("USB and removable devices", "usb drives removable storage", "dolphin", "File manager");
        addSetting("Keyboard and shortcuts", "layout input shortcuts", "systemsettings", "Keyboard settings", {"--show", "kcm_keyboard"});
        addSetting("File manager and removable media", "dolphin files usb drives", "dolphin", "File manager");

        addCategory("Network & internet");
        addSetting("Network connections", "wifi wi-fi ethernet vpn proxy", "nm-connection-editor", "Network settings");
        addSetting("Network status and connection details", "ip dns internet connectivity", "systemsettings", "Network details", {"--show", "kcm_networkmanagement"});

        addCategory("Personalization");
        auto *darkButton = new QPushButton("Use Redro Dark", content);
        auto *lightButton = new QPushButton("Use Redro Light", content);
        darkButton->setMinimumHeight(46);
        lightButton->setMinimumHeight(46);
        darkButton->setProperty("searchText", QString("redro dark theme appearance colors"));
        lightButton->setProperty("searchText", QString("redro light theme appearance colors"));
        settingButtons.append(darkButton);
        settingButtons.append(lightButton);
        categories[activeCategory].second.append(darkButton);
        categories[activeCategory].second.append(lightButton);
        connect(darkButton, &QPushButton::clicked, this, [this] { setRedroTheme(true); });
        connect(lightButton, &QPushButton::clicked, this, [this] { setRedroTheme(false); });
        contentLayout->addWidget(darkButton);
        contentLayout->addWidget(lightButton);
        auto *wallpaperButton = new QPushButton("Redro wallpaper gallery", content);
        wallpaperButton->setMinimumHeight(46);
        wallpaperButton->setProperty("searchText", QString("wallpaper background desktop image Redro KDE"));
        settingButtons.append(wallpaperButton);
        categories[activeCategory].second.append(wallpaperButton);
        connect(wallpaperButton, &QPushButton::clicked, this, [this] { showWallpaperGallery(); });
        contentLayout->addWidget(wallpaperButton);
        addSetting("Appearance, icons and fonts", "gtk themes cursor icons font", "systemsettings", "Appearance settings", {"--show", "kcm_lookandfeel"});
        addSetting("Panel and taskbar", "panel taskbar launchers", "systemsettings", "Panel preferences", {"--show", "kcm_plasmadesktop"});
        addSetting("Preferred applications", "default browser email applications", "systemsettings", "Preferred applications", {"--show", "kcm_filetypes"});

        addCategory("Apps");
        auto *installedApps = new QPushButton("Browse installed applications", content);
        installedApps->setMinimumHeight(46);
        installedApps->setProperty("searchText", QString("installed applications catalog search launch"));
        settingButtons.append(installedApps);
        categories[activeCategory].second.append(installedApps);
        connect(installedApps, &QPushButton::clicked, this, [this] { showApplications(); });
        contentLayout->addWidget(installedApps);
        addSetting("Default application associations", "default apps file types", "systemsettings", "Default applications", {"--show", "kcm_filetypes"});

        addCategory("Time & language");
        addSetting("Regional and language settings", "locale language formats timezone date time", "systemsettings", "KDE Plasma settings manager", {"--show", "kcm_translations"});

        addCategory("Accessibility");
        addSetting("Accessibility settings", "assistive technology keyboard visual", "systemsettings", "Accessibility settings", {"--show", "kcm_accessibility"});

        addCategory("Accounts");
        auto *account = new QLabel("Current user: " + qEnvironmentVariable("USER", "Unknown") +
            ". User administration is not yet integrated into Redro Control Center.", content);
        account->setWordWrap(true);
        account->setProperty("searchText", QString("current user account administration"));
        categories[activeCategory].second.append(account);
        contentLayout->addWidget(account);

        addCategory("Privacy & security");
        auto *security = new QLabel(
            "Firewall management, application permissions, and account administration are not yet integrated. "
            "No security control is presented as active until its system service is detected and safely connected.", content);
        security->setWordWrap(true);
        security->setProperty("searchText", QString("firewall permissions privacy security unavailable"));
        categories[activeCategory].second.append(security);
        contentLayout->addWidget(security);

        addCategory("Gaming");
        auto *gaming = new QLabel(
            "Gaming launchers and specialist tools remain the user's choice and are not installed by default.", content);
        gaming->setWordWrap(true);
        gaming->setProperty("searchText", QString("gaming games launchers specialist software"));
        categories[activeCategory].second.append(gaming);
        contentLayout->addWidget(gaming);

        auto *updates = new QPushButton("Open Software Update Center", content);
        updates->setMinimumHeight(46);
        updates->setProperty("searchText", QString("updates software packages system"));
        settingButtons.append(updates);
        connect(updates, &QPushButton::clicked, this, [this] { showUpdates(); });
        categories[activeCategory].second.append(updates);
        contentLayout->addWidget(updates);

        connect(search, &QLineEdit::textChanged, this,
            [settingButtons, categories](const QString &query) {
                const QString needle = query.trimmed().toCaseFolded();
                for (auto *button : settingButtons)
                    button->setVisible(needle.isEmpty() ||
                        button->property("searchText").toString().contains(needle));
                for (const auto &category : categories) {
                    bool hasMatch = false;
                    for (auto *item : category.second) {
                        if (auto *button = qobject_cast<QPushButton *>(item)) {
                            hasMatch = hasMatch || button->isVisible();
                        } else {
                            const bool matches = needle.isEmpty() ||
                                item->property("searchText").toString().contains(needle);
                            item->setVisible(matches);
                            hasMatch = hasMatch || matches;
                        }
                    }
                    category.first->setVisible(hasMatch);
                }
            });

        auto *note = new QLabel(
            "Redro keeps the Windows Settings order and discoverability, but every action uses a real Linux/KDE tool. "
            "If a service or device is missing, Redro reports that clearly and does not pretend the change succeeded.", content);
        note->setWordWrap(true);
        contentLayout->addWidget(note);
        contentLayout->addStretch();
    }

    void showUpdates() {
        clearContent();
        auto *title = new QLabel("Software Update Center", content);
        title->setStyleSheet("font-size:22px;font-weight:700;color:#ef3f4d;");
        contentLayout->addWidget(title);

        auto *summary = new QLabel("Check installed packages against your configured repositories. Redro keeps the interface responsive while pacman checks repository data.", content);
        summary->setWordWrap(true);
        contentLayout->addWidget(summary);

        auto *status = new QLabel("Update information has not been refreshed yet.", content);
        status->setWordWrap(true);
        contentLayout->addWidget(status);

        auto *list = new QListWidget(content);
        list->setMinimumHeight(220);
        list->setAlternatingRowColors(true);
        list->setSelectionMode(QAbstractItemView::NoSelection);
        contentLayout->addWidget(list, 1);

        auto *refresh = new QPushButton("Refresh update list", content);
        auto *install = new QPushButton("Install all updates", content);
        refresh->setMinimumHeight(46);
        install->setMinimumHeight(46);
        install->setEnabled(false);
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
            status->setText("Checking repositories for available updates… The window will remain responsive.");
            list->clear();

            if (QFileInfo::exists("/var/lib/pacman/db.lck")) {
                status->setText("A package transaction is already running. Close it before checking updates.");
                refresh->setEnabled(true);
                return;
            }
            const QStorageInfo rootStorage("/");
            constexpr qint64 minimumFreeBytes = 512LL * 1024LL * 1024LL;
            if (!rootStorage.isValid() || !rootStorage.isReady() ||
                rootStorage.bytesAvailable() < minimumFreeBytes) {
                status->setText("At least 512 MiB of free system storage is required before checking updates.");
                refresh->setEnabled(true);
                return;
            }

            auto *process = new QProcess(content);
            auto *timeout = new QTimer(process);
            timeout->setSingleShot(true);
            timeout->setInterval(120000);
            connect(timeout, &QTimer::timeout, process, [process, status, refresh] {
                if (process->state() == QProcess::NotRunning) return;
                process->setProperty("redroTimedOut", true);
                process->kill();
                status->setText("The update check timed out after two minutes. Stopping the check…");
            });
            connect(process, &QProcess::errorOccurred, this,
                [process, timeout, status, refresh](QProcess::ProcessError error) {
                    if (error == QProcess::FailedToStart) {
                        timeout->stop();
                        status->setText("Could not start the update checker. Install pacman-contrib and try again.");
                        refresh->setEnabled(true);
                        process->deleteLater();
                    }
                });
            connect(process, qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
                this, [process, timeout, list, status, refresh, install](int exitCode, QProcess::ExitStatus exitStatus) {
                    timeout->stop();
                    if (process->property("redroTimedOut").toBool()) {
                        status->setText("The update check timed out after two minutes. Check your network and repository configuration.");
                        refresh->setEnabled(true);
                        process->deleteLater();
                        return;
                    }
                    const QString output = QString::fromUtf8(process->readAllStandardOutput()).trimmed();
                    const QString errors = QString::fromUtf8(process->readAllStandardError()).trimmed();
                    const QStringList updates = output.split('\n', Qt::SkipEmptyParts);
                    if (exitStatus != QProcess::NormalExit || (exitCode != 0 && exitCode != 2)) {
                        status->setText(errors.isEmpty() ?
                            "Could not check updates. Check repository and network status." : errors);
                        refresh->setEnabled(true);
                        process->deleteLater();
                        return;
                    }

                    const QRegularExpression packageLine(
                        R"(^\s*(\S+)\s+(\S+)\s+->\s+(\S+)\s*$)");
                    for (const QString &entry : updates) {
                        const auto match = packageLine.match(entry);
                        const QString display = match.hasMatch()
                            ? QString("%1    %2  →  %3").arg(match.captured(1), match.captured(2), match.captured(3))
                            : entry;
                        auto *item = new QListWidgetItem(display, list);
                        item->setToolTip(entry);
                    }

                    const QString checkedAt = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm");
                    if (updates.isEmpty() || exitCode == 2) {
                        status->setText("Your system is up to date. Last checked: " + checkedAt);
                        install->setEnabled(false);
                    } else {
                        status->setText(QString("%1 package update(s) available. Last checked: %2")
                            .arg(updates.size()).arg(checkedAt));
                        install->setEnabled(true);
                    }
                    refresh->setEnabled(true);
                    process->deleteLater();
                });
            process->start(executable, {});
            timeout->start();
        });

        connect(install, &QPushButton::clicked, this, [this, status, install] {
            if (QFileInfo::exists("/var/lib/pacman/db.lck")) {
                QMessageBox::warning(this, "Redro OS",
                    "Another package operation appears to be active. Wait for it to finish before starting an update.");
                return;
            }
            if (QStandardPaths::findExecutable("sudo").isEmpty() ||
                QStandardPaths::findExecutable("pacman").isEmpty()) {
                QMessageBox::warning(this, "Redro OS",
                    "The required sudo or pacman command is unavailable. No update was started.");
                return;
            }
            const QStorageInfo rootStorage("/");
            if (!rootStorage.isValid() || !rootStorage.isReady()) {
                QMessageBox::warning(this, "Redro OS",
                    "The system storage is not ready. No update was started.");
                return;
            }
            const auto answer = QMessageBox::question(this, "Install system updates",
                "Install all available package updates now? Pacman may ask for your password and confirmation.",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
            if (answer != QMessageBox::Yes) return;
            const QString terminal = QStandardPaths::findExecutable("konsole");
            if (terminal.isEmpty() || !QProcess::startDetached(terminal,
                {"--title", "Redro Software Updates", "-e", "sudo", "pacman", "-Syu"})) {
                QMessageBox::warning(this, "Redro OS", "Could not start the package update process.");
                return;
            }
            install->setEnabled(false);
            status->setText("The package manager was opened in a terminal. Follow pacman's prompts; refresh this page after it finishes to verify the result.");
        });

        auto *note = new QLabel("Updates come from the configured Arch repositories. Redro does not claim success until you verify the pacman transaction. A signed Redro repository, automatic background updates, rollback, and graphical transaction preview are not yet available.", content);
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
    dialog.setMinimumWidth(380);
    const QString locale = qEnvironmentVariable("LANG");
    if (locale.startsWith("ar") || locale.startsWith("AR"))
        dialog.setLayoutDirection(Qt::RightToLeft);

    auto *layout = new QVBoxLayout(&dialog);
    auto *heading = new QLabel("Choose your Syrian governorate", &dialog);
    heading->setStyleSheet("font-size:22px;font-weight:700;color:#ef3f4d;");
    auto *description = new QLabel(
        "Choose a regional desktop background. You can change it later in KDE Plasma Desktop Settings. "
        "Where a regional photo is not yet available, Redro's default background will be used.", &dialog);
    description->setWordWrap(true);

    auto *regions = new QComboBox(&dialog);
    regions->addItem("Choose a governorate…", "");
    regions->addItem("Aleppo — حلب", "aleppo.png");
    regions->addItem("Damascus — دمشق", "damascus.png");
    regions->addItem("Rural Damascus — ريف دمشق (Redro default)", "redro-wallpaper.svg");
    regions->addItem("Homs — حمص", "homs.png");
    regions->addItem("Hama — حماة", "hama.png");
    regions->addItem("Latakia — اللاذقية", "lattakia.png");
    regions->addItem("Tartus — طرطوس", "tartus.png");
    regions->addItem("Idlib — إدلب (Redro default)", "redro-wallpaper.svg");
    regions->addItem("Deir ez-Zor — دير الزور", "deir-ez-zor.png");
    regions->addItem("Raqqa — الرقة", "raqqa.png");
    regions->addItem("Hasakah — الحسكة", "hasakah.png");
    regions->addItem("Daraa — درعا (Redro default)", "redro-wallpaper.svg");
    regions->addItem("As-Suwayda — السويداء (Redro default)", "redro-wallpaper.svg");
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

        const QString executable = QStandardPaths::findExecutable("plasma-apply-wallpaperimage");
        if (executable.isEmpty()) {
            QMessageBox::warning(&dialog, "Redro OS",
                "KDE Plasma wallpaper tools are unavailable. The setup will remain available next login.");
            return false;
        }

        QProcess process;
        process.start(executable, {path});
        if (!process.waitForFinished(4000) || process.exitStatus() != QProcess::NormalExit ||
            process.exitCode() != 0) {
            QMessageBox::warning(&dialog, "Redro OS",
                "Could not apply the wallpaper. The setup will remain available next login.");
            return false;
        }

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
    QDialog dialog;
    dialog.setWindowTitle("Welcome to Redro OS");
    dialog.setMinimumSize(760, 560);
    const QString locale = qEnvironmentVariable("LANG");
    if (locale.startsWith("ar") || locale.startsWith("AR"))
        dialog.setLayoutDirection(Qt::RightToLeft);

    auto *root = new QVBoxLayout(&dialog);
    root->setContentsMargins(34, 28, 34, 28);
    root->setSpacing(18);

    auto *header = new QHBoxLayout();
    auto *logo = new QLabel(&dialog);
    const QPixmap logoPixmap("/usr/share/pixmaps/redro-start-logo.png");
    if (!logoPixmap.isNull()) {
        logo->setPixmap(logoPixmap.scaled(92, 92, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        logo->setFixedSize(100, 100);
    }
    auto *heading = new QLabel(
        "<h1 style='color:#ef3340;margin:0'>Welcome to Redro OS</h1>"
        "<p style='font-size:15px'>Your desktop is ready. Let us help you make it yours.</p>", &dialog);
    heading->setTextFormat(Qt::RichText);
    heading->setWordWrap(true);
    header->addWidget(logo, 0, Qt::AlignTop);
    header->addWidget(heading, 1, Qt::AlignVCenter);
    root->addLayout(header);

    auto *progress = new QLabel(
        "<b>Get started</b> &nbsp; 1. Explore Redro &nbsp; 2. Personalize &nbsp; 3. Keep your system updated", &dialog);
    progress->setStyleSheet("color:#b8b8c2;padding:8px 12px;background:#25252d;border-radius:8px;");
    progress->setWordWrap(true);
    root->addWidget(progress);

    auto *intro = new QLabel(
        "Redro combines KDE Plasma with a focused dark-and-crimson desktop. "
        "Use the actions below to explore the system, choose your appearance, and manage updates. "
        "You can reopen this guide any time from Applications.", &dialog);
    intro->setWordWrap(true);
    root->addWidget(intro);

    auto *actions = new QGridLayout();
    actions->setHorizontalSpacing(14);
    actions->setVerticalSpacing(14);
    auto *controlButton = new QPushButton("Open Redro Control Center\nThemes, wallpaper, settings and widgets", &dialog);
    auto *filesButton = new QPushButton("Open Dolphin\nBrowse files and removable drives", &dialog);
    auto *updateButton = new QPushButton("Check for updates\nReview packages before installing", &dialog);
    auto *installButton = new QPushButton("Install Redro OS\nUse the guided installer", &dialog);
    for (auto *button : {controlButton, filesButton, updateButton, installButton}) {
        button->setMinimumHeight(72);
        button->setStyleSheet("text-align:left;padding:12px;border:1px solid #454552;border-radius:8px;");
    }
    actions->addWidget(controlButton, 0, 0);
    actions->addWidget(filesButton, 0, 1);
    actions->addWidget(updateButton, 1, 0);
    actions->addWidget(installButton, 1, 1);
    root->addLayout(actions);

    auto *status = new QLabel("Choose an action to continue, or close this guide to use the desktop.", &dialog);
    status->setWordWrap(true);
    status->setStyleSheet("color:#b8b8c2;");
    root->addWidget(status);
    root->addStretch();

    auto *closeButton = new QPushButton("Start using Redro", &dialog);
    closeButton->setMinimumHeight(44);
    root->addWidget(closeButton);

    QObject::connect(controlButton, &QPushButton::clicked, &dialog, [&dialog, status] {
        const QString executable = QStandardPaths::findExecutable("redro-shell");
        if (executable.isEmpty() || !QProcess::startDetached(executable, {}))
            status->setText("Redro Control Center is unavailable on this installation.");
        else
            status->setText("Control Center opened. This Welcome guide remains available.");
        dialog.raise();
        dialog.activateWindow();
    });
    QObject::connect(filesButton, &QPushButton::clicked, &dialog, [&dialog, status] {
        const QString executable = QStandardPaths::findExecutable("dolphin");
        if (executable.isEmpty() || !QProcess::startDetached(executable, {}))
            status->setText("Dolphin is unavailable on this installation.");
        else
            status->setText("Dolphin opened. This Welcome guide remains available.");
        dialog.raise();
        dialog.activateWindow();
    });
    QObject::connect(updateButton, &QPushButton::clicked, &dialog, [&dialog, status] {
        const QString executable = QStandardPaths::findExecutable("redro-shell");
        if (executable.isEmpty() || !QProcess::startDetached(executable, {"--updates"}))
            status->setText("Redro Control Center could not open the Update Center.");
        else
            status->setText("Update Center opened. Review available packages before installing.");
        dialog.raise();
        dialog.activateWindow();
    });
    QObject::connect(installButton, &QPushButton::clicked, &dialog, [&dialog, status] {
        const QString terminal = QStandardPaths::findExecutable("konsole");
        if (terminal.isEmpty() || !QProcess::startDetached(terminal,
            {"--title", "Install Redro OS", "-e", "/usr/local/bin/redro-installer-gui"}))
            status->setText("Konsole or the Redro graphical installer is unavailable.");
        else
            status->setText("The Redro Installer opened in a separate window.");
        dialog.raise();
        dialog.activateWindow();
    });
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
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
    if (app.arguments().contains("--updates")) window.openUpdatesFromCommandLine();
    window.show();
    const int result = app.exec();
    return result;
}
