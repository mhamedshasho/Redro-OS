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
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QPixmap>
#include <QFileInfo>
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


struct RedroRegion {
    QString id;
    QString englishName;
    QString arabicName;
    QString englishDescription;
    QString arabicDescription;
    QString image;
};

static QList<RedroRegion> redroRegions() {
    return {
        {"aleppo", "Aleppo", "حلب", "Historic northern city and Redro's default home.", "مدينة الشمال العريقة، وهي الاختيار الافتراضي في Redro.", "aleppo.png"},
        {"damascus", "Damascus", "دمشق", "The historic capital, known for its old city.", "العاصمة التاريخية ومعروفة بمدينتها القديمة.", "damascus.png"},
        {"rural-damascus", "Rural Damascus", "ريف دمشق", "The governorate surrounding the capital.", "المحافظة المحيطة بالعاصمة دمشق.", ""},
        {"daraa", "Daraa", "درعا", "A southern Syrian governorate.", "محافظة سورية في الجنوب.", ""},
        {"suwayda", "As-Suwayda", "السويداء", "A southern governorate known for its mountain landscape.", "محافظة جنوبية تشتهر بطبيعتها الجبلية.", ""},
        {"quneitra", "Quneitra", "القنيطرة", "A southwestern governorate in the Golan region.", "محافظة جنوبية غربية في منطقة الجولان.", "quneitra.png"},
        {"homs", "Homs", "حمص", "A central Syrian city connecting several regions.", "مدينة سورية وسطى تصل بين عدة مناطق.", "homs.png"},
        {"hama", "Hama", "حماة", "Known for its historic water wheels.", "تشتهر بالنواعير ومعالمها التاريخية.", "hama.png"},
        {"lattakia", "Latakia", "اللاذقية", "A coastal city on the Mediterranean.", "مدينة ساحلية على البحر المتوسط.", "lattakia.png"},
        {"tartus", "Tartus", "طرطوس", "A Mediterranean coastal governorate.", "محافظة ساحلية على البحر المتوسط.", "tartus.png"},
        {"idlib", "Idlib", "إدلب", "A northwestern Syrian governorate.", "محافظة سورية في الشمال الغربي.", ""},
        {"raqqa", "Raqqa", "الرقة", "A northern city on the Euphrates.", "مدينة شمالية على نهر الفرات.", "raqqa.png"},
        {"deir-ez-zor", "Deir ez-Zor", "دير الزور", "An eastern Syrian city on the Euphrates.", "مدينة سورية شرقية على نهر الفرات.", "deir ez zor.png"},
        {"hasakah", "Hasakah", "الحسكة", "A northeastern governorate with diverse communities.", "محافظة في شمال شرق سوريا بتنوعها الثقافي.", "hasakah.png"},
        {"other", "Other region", "منطقة أخرى", "No regional artwork yet — uses the Aleppo default image.", "لا تتوفر صورة خاصة حالياً — ستُستخدم صورة حلب الافتراضية.", ""}
    };
}

static bool writeRedroGtkPalette(bool dark) {
    const QString directory = QDir::homePath() + "/.config/gtk-3.0";
    if (!QDir().mkpath(directory)) return false;
    QFile file(directory + "/gtk.css");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) return false;
    const QByteArray css = dark
        ? QByteArray("@define-color accent_color #e53945;\n@define-color accent_bg_color #b91f2b;\n@define-color accent_fg_color #ffffff;\n@define-color theme_bg_color #171719;\n@define-color theme_fg_color #f5f5f6;\n@define-color theme_base_color #202023;\n@define-color theme_text_color #f5f5f6;\n@define-color theme_selected_bg_color #b91f2b;\n@define-color theme_selected_fg_color #ffffff;\n")
        : QByteArray("@define-color accent_color #c92736;\n@define-color accent_bg_color #c92736;\n@define-color accent_fg_color #ffffff;\n@define-color theme_bg_color #ffffff;\n@define-color theme_fg_color #202024;\n@define-color theme_base_color #ffffff;\n@define-color theme_text_color #202024;\n@define-color theme_selected_bg_color #c92736;\n@define-color theme_selected_fg_color #ffffff;\n");
    return file.write(css) == css.size();
}

static bool applyRedroFirstRun(const QString &regionId, bool dark) {
    const QString base = "/usr/share/backgrounds/redro/regions/";
    const QList<RedroRegion> regions = redroRegions();
    QString image = base + "aleppo.png";
    QString selectedName = "aleppo";
    for (const auto &region : regions) {
        if (region.id == regionId) {
            selectedName = region.id;
            if (!region.image.isEmpty()) {
                const QString candidate = base + region.image;
                if (QFileInfo::exists(candidate)) image = candidate;
            }
            break;
        }
    }

    QSettings settings("Redro", "ControlCenter");
    settings.setValue("appearance", dark ? "dark" : "light");
    settings.setValue("region", selectedName);
    settings.setValue("welcomeCompleted", true);

    bool success = writeRedroGtkPalette(dark);
    const QString xfconf = QStandardPaths::findExecutable("xfconf-query");
    if (!xfconf.isEmpty()) {
        QProcess theme;
        theme.start(xfconf, {"-c", "xsettings", "-p", "/Net/ThemeName", "--create", "-t", "string", "-s", dark ? "Adwaita-dark" : "Adwaita"});
        if (!theme.waitForFinished(3000) || theme.exitCode() != 0) success = false;

        QProcess icons;
        icons.start(xfconf, {"-c", "xsettings", "-p", "/Net/IconThemeName", "--create", "-t", "string", "-s", dark ? "Papirus-Dark" : "Papirus"});
        if (!icons.waitForFinished(3000) || icons.exitCode() != 0) success = false;

        QProcess wallpaper;
        wallpaper.start(xfconf, {"-c", "xfce4-desktop", "-p", "/backdrop/screen0/monitor0/workspace0/last-image", "--create", "-t", "string", "-s", image});
        if (!wallpaper.waitForFinished(3000) || wallpaper.exitCode() != 0) success = false;
        QProcess reload;
        reload.start(QStandardPaths::findExecutable("xfdesktop"), {"--reload"});
        reload.waitForFinished(2000);
    }
    return success;
}

static bool showRedroWelcome(QWidget *parent = nullptr) {
    const bool arabic = QLocale::system().language() == QLocale::Arabic;
    QDialog dialog(parent);
    dialog.setWindowTitle(arabic ? "مرحباً بك في Redro OS" : "Welcome to Redro OS");
    dialog.setMinimumSize(620, 560);
    dialog.resize(720, 650);

    auto *layout = new QVBoxLayout(&dialog);
    auto *logo = new QLabel(&dialog);
    logo->setAlignment(Qt::AlignCenter);
    QPixmap logoImage("/usr/share/pixmaps/redro-logo.png");
    if (!logoImage.isNull()) logo->setPixmap(logoImage.scaled(112, 112, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    layout->addWidget(logo);

    auto *title = new QLabel(arabic ? "أهلاً بك في عائلة Redro" : "Welcome to the Redro family", &dialog);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size:27px;font-weight:800;color:#e53945;padding:8px;");
    layout->addWidget(title);
    auto *subtitle = new QLabel(arabic
        ? "لنخصص سطح مكتبك حسب منطقتك والمظهر الذي تفضله."
        : "Let's personalize your desktop with your region and preferred appearance.", &dialog);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setWordWrap(true);
    layout->addWidget(subtitle);

    auto *regionLabel = new QLabel(arabic ? "من أي منطقة أنت؟" : "Where are you from?", &dialog);
    regionLabel->setStyleSheet("font-size:17px;font-weight:700;padding-top:12px;");
    layout->addWidget(regionLabel);
    auto *region = new QComboBox(&dialog);
    auto *preview = new QLabel(&dialog);
    preview->setAlignment(Qt::AlignCenter);
    preview->setMinimumHeight(190);
    preview->setMaximumHeight(230);
    preview->setStyleSheet("background:#202023;border:1px solid #444;border-radius:12px;padding:8px;");
    auto *description = new QLabel(&dialog);
    description->setWordWrap(true);
    description->setAlignment(Qt::AlignCenter);
    layout->addWidget(region);
    layout->addWidget(preview);
    layout->addWidget(description);

    const auto entries = redroRegions();
    for (const auto &entry : entries) {
        region->addItem(arabic ? entry.arabicName : entry.englishName, entry.id);
    }
    region->setCurrentIndex(0);
    const auto updateRegion = [&] {
        const QString id = region->currentData().toString();
        for (const auto &entry : entries) {
            if (entry.id != id) continue;
            const QString imagePath = "/usr/share/backgrounds/redro/regions/" +
                (entry.image.isEmpty() ? QString("aleppo.png") : entry.image);
            QPixmap image(imagePath);
            if (image.isNull()) image.load("/usr/share/backgrounds/redro/regions/aleppo.png");
            preview->setPixmap(image.isNull() ? QPixmap() : image.scaled(560, 210, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            description->setText(arabic ? entry.arabicDescription : entry.englishDescription);
            break;
        }
    };
    QObject::connect(region, qOverload<int>(&QComboBox::currentIndexChanged), &dialog, updateRegion);
    updateRegion();

    auto *themeLabel = new QLabel(arabic ? "اختر مظهر النظام" : "Choose your system appearance", &dialog);
    themeLabel->setStyleSheet("font-size:17px;font-weight:700;padding-top:8px;");
    layout->addWidget(themeLabel);
    auto *themeRow = new QHBoxLayout();
    auto *dark = new QPushButton(arabic ? "داكن · أسود وأحمر" : "Dark · Black & Red", &dialog);
    auto *light = new QPushButton(arabic ? "فاتح · أبيض وأحمر" : "Light · White & Red", &dialog);
    dark->setCheckable(true);
    light->setCheckable(true);
    dark->setChecked(true);
    dark->setMinimumHeight(44);
    light->setMinimumHeight(44);
    themeRow->addWidget(dark);
    themeRow->addWidget(light);
    layout->addLayout(themeRow);
    const auto selectDark = [dark, light](bool isDark) {
        dark->setChecked(isDark);
        light->setChecked(!isDark);
        dark->setStyleSheet(isDark ? "background:#8f1722;color:white;border:2px solid #e53945;border-radius:8px;padding:10px;" : "");
        light->setStyleSheet(!isDark ? "background:#f4c9cd;color:#202024;border:2px solid #c92736;border-radius:8px;padding:10px;" : "");
    };
    QObject::connect(dark, &QPushButton::clicked, &dialog, [selectDark] { selectDark(true); });
    QObject::connect(light, &QPushButton::clicked, &dialog, [selectDark] { selectDark(false); });
    selectDark(true);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(arabic ? "ابدأ استخدام Redro" : "Start using Redro");
    buttons->button(QDialogButtonBox::Cancel)->setText(arabic ? "لاحقاً" : "Later");
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return false;
    return applyRedroFirstRun(region->currentData().toString(), dark->isChecked());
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

        content = new QWidget(mainPanel);
        contentLayout = new QVBoxLayout(content);
        mainLayout->addWidget(content);

        layout->addWidget(sidebar);
        layout->addWidget(mainPanel, 1);
        setCentralWidget(root);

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
        return file.write(bytes) == bytes.size();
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
            {"Nemo file manager", "nemo"}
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

    void showApplications() {
        clearContent();
        if (applications) g_ptr_array_unref(applications);
        applications = redro_app_catalog_list();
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
                const QString description = app->description
                    ? QString::fromUtf8(app->description) : QString();
                if (!query.isEmpty() &&
                    !name.contains(query, Qt::CaseInsensitive) &&
                    !description.contains(query, Qt::CaseInsensitive)) continue;
                auto *row = new QListWidgetItem(name, list);
                if (app->icon != nullptr && app->icon[0] != '\0') {
                    row->setIcon(QIcon::fromTheme(QString::fromUtf8(app->icon)));
                }
                row->setData(Qt::UserRole, QString::fromUtf8(app->desktop_id));
                if (!description.isEmpty()) row->setToolTip(description);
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
                const QString desktopId = item->data(Qt::UserRole).toString();
                if (desktopId.isEmpty()) return;
                const QByteArray id = desktopId.toUtf8();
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
    QApplication::setLayoutDirection(QLocale::system().textDirection());

    const QStringList arguments = app.arguments();
    QSettings settings("Redro", "ControlCenter");
    const bool welcomeOnly = arguments.contains("--welcome-only");
    const bool welcomeCompleted = settings.value("welcomeCompleted", false).toBool();
    if (arguments.contains("--welcome") || !welcomeCompleted) {
        showRedroWelcome();
    }
    if (welcomeOnly) return 0;

    RedroWindow window;
    window.show();
    return app.exec();
}
