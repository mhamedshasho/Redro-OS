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
#include <QPalette>
#include <QColor>
#include <QFrame>
#include <QList>
#include <QMap>
#include <QSet>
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
#include <QSharedPointer>
#include <QScreen>
#include <QScrollArea>
#include <QGuiApplication>
#include <QDesktopServices>
#include <QUrl>
#include <QLocale>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QPixmap>
#include <QFileInfo>
#include <QResizeEvent>
#include <cstdlib>
#include <functional>

#include "app_catalog.h"

static bool redroArabic() {
    QSettings settings("Redro", "ControlCenter");
    const QString language = settings.value("language", "ar").toString();
    return language == "ar";
}

static QString redroText(const char *english, const char *arabic) {
    return QString::fromUtf8(redroArabic() ? arabic : english);
}

static QString redroCategoryText(const QString &category) {
    static const QMap<QString, QString> arabic = {
        {"All categories", "كل التصنيفات"}, {"Favorites", "المفضلة"},
        {"Internet", "الإنترنت"}, {"Office", "المكتب"},
        {"Graphics", "الرسوم والتصميم"}, {"Multimedia", "الوسائط"},
        {"Development", "التطوير"}, {"Games", "الألعاب"},
        {"Windows compatibility", "توافق تطبيقات Windows"},
        {"Education", "التعليم"}, {"System", "النظام"},
        {"Utilities", "الأدوات"}, {"Other", "أخرى"}
    };
    return redroArabic() ? arabic.value(category, category) : category;
}

static QString readCpuModel() {
    QFile file("/proc/cpuinfo");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return redroText("Unavailable", "غير متاح");
    while (!file.atEnd()) {
        const QString line = QString::fromUtf8(file.readLine()).trimmed();
        if (line.startsWith("model name") || line.startsWith("Hardware")) {
            const qsizetype separator = line.indexOf(':');
            if (separator >= 0) return line.mid(separator + 1).trimmed();
        }
    }
    return redroText("Unavailable", "غير متاح");
}

static QString readMemorySummary() {
    QFile file("/proc/meminfo");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return redroText("Unavailable", "غير متاح");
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
    if (total == 0 || available > total) return redroText("Unavailable", "غير متاح");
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
        if (!capacity.open(QIODevice::ReadOnly | QIODevice::Text)) return redroText("Battery detected", "تم اكتشاف بطارية");
        const QString value = QString::fromUtf8(capacity.readAll()).trimmed();
        bool ok = false;
        const int percent = value.toInt(&ok);
        return ok && percent >= 0 && percent <= 100 ? QString::number(percent) + "%" : redroText("Battery detected", "تم اكتشاف بطارية");
    }
    return redroText("Not available", "غير متوفر");
}

static void runRedroCommand(QObject *context, const QString &program, const QStringList &args,
                             std::function<void(const QString &, bool)> callback) {
    const QString executable = QStandardPaths::findExecutable(program);
    if (executable.isEmpty()) {
        callback(QString(), false);
        return;
    }
    auto *process = new QProcess(context);
    QObject::connect(process, qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
        process, [process, callback, program](int code, QProcess::ExitStatus status) {
            const QString output = QString::fromUtf8(process->readAllStandardOutput()).trimmed();
            const bool success = status == QProcess::NormalExit &&
                (code == 0 || (program == "checkupdates" && code == 2 && output.isEmpty()));
            callback(output, success);
            process->deleteLater();
        });
    QObject::connect(process, &QProcess::errorOccurred, process,
        [process, callback](QProcess::ProcessError error) {
            if (error != QProcess::FailedToStart) return;
            callback(QString(), false);
            process->deleteLater();
        });
    process->start(executable, args);
}

static QString readSystemUptime() {
    QFile file("/proc/uptime");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return redroText("Unavailable", "غير متاح");
    const QStringList fields = QString::fromUtf8(file.readAll()).split(' ', Qt::SkipEmptyParts);
    if (fields.isEmpty()) return redroText("Unavailable", "غير متاح");
    bool ok = false;
    const quint64 seconds = static_cast<quint64>(fields[0].toDouble(&ok));
    if (!ok) return redroText("Unavailable", "غير متاح");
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
        {"rural-damascus", "Rural Damascus", "ريف دمشق", "The mountain landscapes and orchards surrounding the capital.", "الجبال والبساتين المحيطة بالعاصمة دمشق.", "rural-damascus.svg"},
        {"daraa", "Daraa", "درعا", "Southern Syria and the historic Hauran plain.", "جنوب سوريا وسهل حوران التاريخي.", "daraa.svg"},
        {"suwayda", "As-Suwayda", "السويداء", "The southern highlands and distinctive basalt mountains.", "مرتفعات الجنوب وجبالها البازلتية المميزة.", "suwayda.svg"},
        {"quneitra", "Quneitra", "القنيطرة", "A southwestern governorate in the Golan region.", "محافظة جنوبية غربية في منطقة الجولان.", "quneitra.png"},
        {"homs", "Homs", "حمص", "A central Syrian city connecting several regions.", "مدينة سورية وسطى تصل بين عدة مناطق.", "homs.png"},
        {"hama", "Hama", "حماة", "Known for its historic water wheels.", "تشتهر بالنواعير ومعالمها التاريخية.", "hama.png"},
        {"lattakia", "Latakia", "اللاذقية", "A coastal city on the Mediterranean.", "مدينة ساحلية على البحر المتوسط.", "lattakia.png"},
        {"tartus", "Tartus", "طرطوس", "A Mediterranean coastal governorate.", "محافظة ساحلية على البحر المتوسط.", "tartus.png"},
        {"idlib", "Idlib", "إدلب", "Northwestern landscapes and traditional olive groves.", "طبيعة الشمال الغربي وبساتين الزيتون.", "idlib.svg"},
        {"raqqa", "Raqqa", "الرقة", "A northern city on the Euphrates.", "مدينة شمالية على نهر الفرات.", "raqqa.png"},
        {"deir-ez-zor", "Deir ez-Zor", "دير الزور", "An eastern Syrian city on the Euphrates.", "مدينة سورية شرقية على نهر الفرات.", "deir ez zor.png"},
        {"hasakah", "Hasakah", "الحسكة", "A northeastern governorate with diverse communities.", "محافظة في شمال شرق سوريا بتنوعها الثقافي.", "hasakah.png"},
        {"other", "Other region", "منطقة أخرى", "No regional artwork yet — uses the Aleppo default image.", "لا تتوفر صورة خاصة حالياً — ستُستخدم صورة حلب الافتراضية.", ""}
    };
}

static bool applyRedroAppearance(bool dark) {
    const QString executable = QStandardPaths::findExecutable("redro-appearance");
    if (executable.isEmpty()) return false;
    QProcess process;
    process.start(executable, {dark ? "dark" : "light"});
    return process.waitForFinished(5000) &&
        process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
}

static bool applyRedroFirstRun(const QString &regionId, bool dark, const QString &fileManager, const QString &browser, const QString &textEditor, const QString &iconChoice, const QString &wallpaperChoice, bool clockWidget, bool calendarWidget, bool systemWidget) {
    const QString base = "/usr/share/backgrounds/redro/regions/";
    const QList<RedroRegion> regions = redroRegions();
    QString image = "/usr/share/backgrounds/redro/redro-wallpaper.png";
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
    settings.setValue("fileManager", fileManager);
    settings.setValue("browser", browser);
    settings.setValue("textEditor", textEditor);
    settings.setValue("iconTheme", iconChoice);
    settings.setValue("wallpaper", wallpaperChoice);
    settings.setValue("widgets/clock", clockWidget);
    settings.setValue("widgets/calendar", calendarWidget);
    settings.setValue("widgets/system", systemWidget);

    bool success = applyRedroAppearance(dark);
    const QString iconTheme = iconChoice == "papirus" ? (dark ? "Papirus-Dark" : "Papirus") :
        (dark ? "Redro-Papirus-Dark" : "Redro-Papirus");
    const QString fileManagerDesktop = fileManager == "thunar" ? "thunar.desktop" : "nemo.desktop";
    QProcess mime;
    mime.start(QStandardPaths::findExecutable("xdg-mime"), {"default", fileManagerDesktop, "inode/directory", "application/x-gnome-saved-search"});
    if (!mime.waitForFinished(3000) || mime.exitCode() != 0) success = false;
    QProcess browserMime;
    browserMime.start(QStandardPaths::findExecutable("xdg-mime"), {"default", "firefox.desktop", "text/html", "x-scheme-handler/http", "x-scheme-handler/https"});
    if (!browserMime.waitForFinished(3000) || browserMime.exitCode() != 0) success = false;
    QProcess editorMime;
    editorMime.start(QStandardPaths::findExecutable("xdg-mime"), {"default", "mousepad.desktop", "text/plain"});
    if (!editorMime.waitForFinished(3000) || editorMime.exitCode() != 0) success = false;
    QDir().mkpath(QDir::homePath() + "/.config");
    QFile widgetFile(QDir::homePath() + "/.config/redro-widgets.conf");
    if (widgetFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        widgetFile.write(QString("clock=%1\ncalendar=%2\nsystem=%3\n")
            .arg(clockWidget ? "true" : "false", calendarWidget ? "true" : "false", systemWidget ? "true" : "false").toUtf8());
        widgetFile.close();
    } else success = false;
    const QString xfconf = QStandardPaths::findExecutable("xfconf-query");
    if (!xfconf.isEmpty()) {
        QProcess theme;
        theme.start(xfconf, {"-c", "xsettings", "-p", "/Net/ThemeName", "--create", "-t", "string", "-s", dark ? "Adwaita-dark" : "Adwaita"});
        if (!theme.waitForFinished(3000) || theme.exitCode() != 0) success = false;

        QProcess icons;
        icons.start(xfconf, {"-c", "xsettings", "-p", "/Net/IconThemeName", "--create", "-t", "string", "-s", iconTheme});
        if (!icons.waitForFinished(3000) || icons.exitCode() != 0) success = false;

        QProcess wallpaper;
        if (wallpaperChoice == "region") {
            for (const auto &region : regions) {
                if (region.id == regionId && !region.image.isEmpty()) {
                    const QString candidate = base + region.image;
                    if (QFileInfo::exists(candidate)) image = candidate;
                    break;
                }
            }
        }
        wallpaper.start(xfconf, {"-c", "xfce4-desktop", "-p", "/backdrop/screen0/monitor0/workspace0/last-image", "--create", "-t", "string", "-s", image});
        if (!wallpaper.waitForFinished(3000) || wallpaper.exitCode() != 0) success = false;
        QProcess reload;
        reload.start(QStandardPaths::findExecutable("xfdesktop"), {"--reload"});
        reload.waitForFinished(2000);
    }
    return success;
}

static bool showRedroWelcome(QWidget *parent = nullptr) {
    const bool arabic = redroArabic();
    QSettings settings("Redro", "ControlCenter");
    QDialog dialog(parent);
    dialog.setObjectName("welcomeDialog");
    dialog.setWindowTitle(arabic ? "مرحباً بك في Redro OS" : "Welcome to Redro OS");
    dialog.setLayoutDirection(arabic ? Qt::RightToLeft : Qt::LeftToRight);
    dialog.setMinimumSize(420, 500);
    dialog.resize(760, 760);
    dialog.setStyleSheet(
        "QDialog#welcomeDialog { background:#151518; color:#f6f6f7; }"
        "QLabel#eyebrow { color:#ef4652; font-size:11px; font-weight:800; letter-spacing:2px; }"
        "QLabel#heroTitle { color:#ffffff; font-size:30px; font-weight:800; }"
        "QLabel#muted { color:#b8b8c0; font-size:13px; }"
        "QFrame#section { background:#202025; border:1px solid #37373e; border-radius:16px; }"
        "QComboBox { background:#2a2a30; color:white; border:1px solid #484850; border-radius:9px; padding:12px; min-height:22px; }"
        "QComboBox QAbstractItemView { background:#242429; color:white; selection-background-color:#a91f2b; }"
        "QPushButton { background:#2b2b32; color:#f5f5f6; border:1px solid #45454d; border-radius:10px; padding:12px 16px; font-weight:700; }"
        "QPushButton:hover { border:1px solid #e53945; background:#382329; }"
        "QPushButton:checked { background:#791d27; border:2px solid #ef4652; color:white; }"
        "QPushButton#primary { background:#c92736; border:0; color:white; padding:14px 22px; }"
        "QPushButton#primary:hover { background:#e13947; }"
        "QPushButton#secondary { background:transparent; border:0; color:#b8b8c0; }"
        "QLabel#preview { background:#111114; border:1px solid #414149; border-radius:14px; }"
        "QLabel#regionName { color:#ffffff; font-size:21px; font-weight:800; }"
        "QLabel#description { color:#c6c6ce; font-size:13px; }"
    );

    auto *outer = new QVBoxLayout(&dialog);
    outer->setContentsMargins(16, 14, 16, 14);
    outer->setSpacing(10);
    auto *scroll = new QScrollArea(&dialog);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    auto *scrollContent = new QWidget(scroll);
    auto *contentLayout = new QVBoxLayout(scrollContent);
    contentLayout->setContentsMargins(6, 6, 6, 12);
    contentLayout->setSpacing(12);
    scroll->setWidget(scrollContent);
    contentLayout->addWidget(scroll, 1);

    auto *brandRow = new QHBoxLayout();
    auto *logo = new QLabel(&dialog);
    QPixmap logoImage("/usr/share/pixmaps/redro-logo.png");
    if (!logoImage.isNull()) logo->setPixmap(logoImage.scaled(54, 54, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    brandRow->addWidget(logo);
    auto *brandText = new QVBoxLayout();
    auto *eyebrow = new QLabel("REDRO OS  /  PERSONAL SETUP", &dialog);
    eyebrow->setObjectName("eyebrow");
    auto *brandName = new QLabel("REDRO", &dialog);
    brandName->setStyleSheet("font-size:20px;font-weight:900;letter-spacing:3px;color:#ffffff;");
    brandText->addWidget(eyebrow);
    brandText->addWidget(brandName);
    brandRow->addLayout(brandText);
    brandRow->addStretch();
    auto *step = new QLabel(arabic ? "الإعداد الأول · 01 / 01" : "FIRST-RUN SETUP  ·  01 / 01", &dialog);
    step->setObjectName("muted");
    brandRow->addWidget(step);
    contentLayout->addLayout(brandRow);

    auto *heroTitle = new QLabel(arabic ? "أهلاً بك. هذا سطح مكتبك." : "Welcome home. Make it yours.", &dialog);
    heroTitle->setObjectName("heroTitle");
    auto *subtitle = new QLabel(arabic
        ? "اختر منطقتك ومظهرك المفضل لنجهّز تجربة Redro الخاصة بك."
        : "Choose your region and preferred look. We'll prepare your Redro desktop.", &dialog);
    subtitle->setObjectName("muted");
    subtitle->setWordWrap(true);
    contentLayout->addWidget(heroTitle);
    contentLayout->addWidget(subtitle);

    auto *regionSection = new QFrame(&dialog);
    regionSection->setObjectName("section");
    auto *regionLayout = new QVBoxLayout(regionSection);
    regionLayout->setContentsMargins(16, 15, 16, 16);
    regionLayout->setSpacing(10);
    auto *regionHeading = new QLabel(arabic ? "من أي منطقة أنت؟" : "Where are you from?", regionSection);
    regionHeading->setStyleSheet("font-size:16px;font-weight:800;color:#ffffff;");
    auto *region = new QComboBox(regionSection);
    auto *preview = new QLabel(regionSection);
    preview->setObjectName("preview");
    preview->setAlignment(Qt::AlignCenter);
    preview->setMinimumHeight(145);
    preview->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    auto *regionName = new QLabel(regionSection);
    regionName->setObjectName("regionName");
    auto *description = new QLabel(regionSection);
    description->setObjectName("description");
    description->setWordWrap(true);
    regionLayout->addWidget(regionHeading);
    regionLayout->addWidget(region);
    regionLayout->addWidget(preview, 1);
    regionLayout->addWidget(regionName);
    regionLayout->addWidget(description);
    contentLayout->addWidget(regionSection, 1);

    const auto entries = redroRegions();
    for (const auto &entry : entries) region->addItem(arabic ? entry.arabicName : entry.englishName, entry.id);
    const QString savedRegion = settings.value("region", "aleppo").toString();
    const int savedIndex = region->findData(savedRegion);
    region->setCurrentIndex(savedIndex >= 0 ? savedIndex : 0);

    const auto updateRegion = [&] {
        const QString id = region->currentData().toString();
        for (const auto &entry : entries) {
            if (entry.id != id) continue;
            const QString fallback = "/usr/share/backgrounds/redro/regions/aleppo.png";
            const QString candidate = entry.image.isEmpty()
                ? fallback : "/usr/share/backgrounds/redro/regions/" + entry.image;
            QPixmap image(candidate);
            if (image.isNull()) image.load(fallback);
            preview->setPixmap(image.isNull() ? QPixmap() : image.scaled(
                preview->size() * preview->devicePixelRatioF(),
                Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
            regionName->setText(arabic ? entry.arabicName : entry.englishName);
            const QString fallbackNote = entry.image.isEmpty()
                ? (arabic ? "صورة حلب الافتراضية مؤقتاً لهذه المنطقة." : "Using the Aleppo default artwork for now.")
                : QString();
            description->setText((arabic ? entry.arabicDescription : entry.englishDescription) +
                (fallbackNote.isEmpty() ? QString() : "\n" + fallbackNote));
            break;
        }
    };
    QObject::connect(region, qOverload<int>(&QComboBox::currentIndexChanged), &dialog, updateRegion);
    updateRegion();

    auto *appearanceSection = new QFrame(&dialog);
    appearanceSection->setObjectName("section");
    auto *appearanceLayout = new QVBoxLayout(appearanceSection);
    appearanceLayout->setContentsMargins(16, 13, 16, 14);
    auto *appearanceTitle = new QLabel(arabic ? "اختر هوية سطح المكتب" : "Choose your desktop style", appearanceSection);
    appearanceTitle->setStyleSheet("font-size:15px;font-weight:800;color:#ffffff;");
    auto *themeRow = new QHBoxLayout();
    auto *dark = new QPushButton(arabic ? "داكن\nأسود + أحمر" : "DARK\nBlack + Red", appearanceSection);
    auto *light = new QPushButton(arabic ? "فاتح\nأبيض + أحمر" : "LIGHT\nWhite + Red", appearanceSection);
    dark->setCheckable(true);
    light->setCheckable(true);
    dark->setMinimumHeight(62);
    light->setMinimumHeight(62);
    themeRow->addWidget(dark);
    themeRow->addWidget(light);
    appearanceLayout->addWidget(appearanceTitle);
    appearanceLayout->addLayout(themeRow);
    contentLayout->addWidget(appearanceSection);

    auto *defaultsSection = new QFrame(&dialog);
    defaultsSection->setObjectName("section");
    auto *defaultsLayout = new QVBoxLayout(defaultsSection);
    defaultsLayout->setContentsMargins(16, 13, 16, 14);
    defaultsLayout->setSpacing(9);
    auto *defaultsTitle = new QLabel(arabic ? "إعدادات سطح المكتب الافتراضية" : "Desktop defaults", defaultsSection);
    defaultsTitle->setStyleSheet("font-size:15px;font-weight:800;color:#ffffff;");
    auto *fileManagerLabel = new QLabel(arabic ? "مدير الملفات" : "File manager", defaultsSection);
    auto *fileManager = new QComboBox(defaultsSection);
    fileManager->addItem("Nemo", "nemo");
    fileManager->addItem("Thunar", "thunar");
    fileManager->setCurrentIndex(fileManager->findData(settings.value("fileManager", "nemo").toString()));
    auto *browserLabel = new QLabel(arabic ? "متصفح الإنترنت" : "Web browser", defaultsSection);
    auto *browser = new QComboBox(defaultsSection);
    browser->addItem("Firefox", "firefox");
    browser->setCurrentIndex(browser->findData(settings.value("browser", "firefox").toString()));
    auto *editorLabel = new QLabel(arabic ? "محرر النصوص" : "Text editor", defaultsSection);
    auto *textEditor = new QComboBox(defaultsSection);
    textEditor->addItem("Mousepad", "mousepad");
    textEditor->setCurrentIndex(textEditor->findData(settings.value("textEditor", "mousepad").toString()));
    auto *iconsLabel = new QLabel(arabic ? "حزمة الأيقونات" : "Icon theme", defaultsSection);
    auto *icons = new QComboBox(defaultsSection);
    icons->addItem("Redro Papirus", "redro");
    icons->addItem("Papirus", "papirus");
    icons->setCurrentIndex(icons->findData(settings.value("iconTheme", "redro").toString()));
    auto *wallpaperLabel = new QLabel(arabic ? "الخلفية" : "Wallpaper", defaultsSection);
    auto *wallpaper = new QComboBox(defaultsSection);
    wallpaper->addItem(arabic ? "خلفية Redro الافتراضية" : "Redro default wallpaper", "redro");
    wallpaper->addItem(arabic ? "صورة المنطقة المختارة (عند توفرها)" : "Selected region artwork (when installed)", "region");
    wallpaper->setCurrentIndex(wallpaper->findData(settings.value("wallpaper", "redro").toString()));
    defaultsLayout->addWidget(defaultsTitle);
    defaultsLayout->addWidget(fileManagerLabel);
    defaultsLayout->addWidget(fileManager);
    defaultsLayout->addWidget(browserLabel);
    defaultsLayout->addWidget(browser);
    defaultsLayout->addWidget(editorLabel);
    defaultsLayout->addWidget(textEditor);
    defaultsLayout->addWidget(iconsLabel);
    defaultsLayout->addWidget(icons);
    defaultsLayout->addWidget(wallpaperLabel);
    defaultsLayout->addWidget(wallpaper);
    auto *widgetsTitle = new QLabel(arabic ? "ودجات سطح المكتب" : "Desktop widgets", defaultsSection);
    widgetsTitle->setStyleSheet("font-size:14px;font-weight:800;color:#ffffff;padding-top:5px;");
    auto *clockWidget = new QCheckBox(arabic ? "الساعة" : "Clock", defaultsSection);
    auto *calendarWidget = new QCheckBox(arabic ? "التقويم" : "Calendar", defaultsSection);
    auto *systemWidget = new QCheckBox(arabic ? "مراقبة النظام" : "System monitor", defaultsSection);
    clockWidget->setChecked(settings.value("widgets/clock", true).toBool());
    calendarWidget->setChecked(settings.value("widgets/calendar", true).toBool());
    systemWidget->setChecked(settings.value("widgets/system", true).toBool());
    defaultsLayout->addWidget(widgetsTitle);
    defaultsLayout->addWidget(clockWidget);
    defaultsLayout->addWidget(calendarWidget);
    defaultsLayout->addWidget(systemWidget);
    contentLayout->addWidget(defaultsSection);

    const auto selectDark = [dark, light](bool value) {
        dark->setChecked(value);
        light->setChecked(!value);
        dark->setStyleSheet(value
            ? "background:#351b20;border:2px solid #ef4652;color:white;border-radius:10px;font-weight:800;"
            : "background:#242429;border:1px solid #45454d;color:#eeeeef;border-radius:10px;");
        light->setStyleSheet(!value
            ? "background:#fff0f1;border:2px solid #c92736;color:#242429;border-radius:10px;font-weight:800;"
            : "background:#242429;border:1px solid #45454d;color:#eeeeef;border-radius:10px;");
    };
    QObject::connect(dark, &QPushButton::clicked, &dialog, [selectDark] { selectDark(true); });
    QObject::connect(light, &QPushButton::clicked, &dialog, [selectDark] { selectDark(false); });
    const bool savedDark = settings.value("appearance", "dark").toString() == "dark";
    selectDark(savedDark);

    auto *footer = new QHBoxLayout();
    auto *cancel = new QPushButton(arabic ? "لاحقاً" : "Not now", &dialog);
    cancel->setObjectName("secondary");
    auto *finish = new QPushButton(arabic ? "ابدأ استخدام Redro  →" : "Start using Redro  →", &dialog);
    finish->setObjectName("primary");
    footer->addWidget(cancel);
    footer->addStretch();
    footer->addWidget(finish);
    outer->addLayout(footer);
    QObject::connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);
    QObject::connect(finish, &QPushButton::clicked, &dialog, &QDialog::accept);

    if (dialog.exec() != QDialog::Accepted) return false;
    return applyRedroFirstRun(region->currentData().toString(), dark->isChecked(), fileManager->currentData().toString(), browser->currentData().toString(), textEditor->currentData().toString(), icons->currentData().toString(), wallpaper->currentData().toString(), clockWidget->isChecked(), calendarWidget->isChecked(), systemWidget->isChecked());
}

class RedroWindow final : public QMainWindow {
public:
    RedroWindow() {
        setWindowTitle("Redro OS Control Center");
        resize(1120, 760);
        setMinimumSize(360, 480);
        auto *root = new QWidget(this);
        auto *layout = new QHBoxLayout(root);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        sidebarPanel = new QWidget(root);
        auto *sidebar = sidebarPanel;
        sidebar->setObjectName("sidebar");
        sidebar->setMinimumWidth(172);
        sidebar->setMaximumWidth(228);
        auto *sideLayout = new QVBoxLayout(sidebar);
        sideLayout->setContentsMargins(14, 20, 14, 18);
        sideLayout->setSpacing(8);
        auto *brand = new QLabel("REDRO");
        brand->setObjectName("brand");
        sideLayout->addWidget(brand);
        auto *tagline = new QLabel("CONTROL CENTER");
        tagline->setStyleSheet("color:#92929b;font-size:10px;font-weight:800;letter-spacing:2px;padding:0 8px 14px;");
        sideLayout->addWidget(tagline);
        const QList<QPair<QString, QString>> navigation = {
            {redroText("Overview", "نظرة عامة"), "overview"}, {redroText("System updates", "تحديث النظام"), "updates"},
            {redroText("Personalization", "التخصيص"), "appearance"}, {redroText("Devices", "الأجهزة"), "devices"},
            {redroText("Bluetooth", "بلوتوث"), "bluetooth"}, {redroText("Network", "الشبكة"), "network"}, {redroText("Sound", "الصوت"), "sound"},
            {redroText("Applications", "التطبيقات"), "applications"}, {redroText("Desktop Widgets", "ودجات سطح المكتب"), "widgets"},
            {redroText("More settings", "إعدادات إضافية"), "settings"},
            {redroText("System", "النظام"), "system"}, {redroText("About Redro", "حول Redro"), "about"}
        };
        for (const auto &item : navigation) {
            auto *button = new QPushButton(item.first, sidebar);
            button->setObjectName("navButton");
            button->setMinimumHeight(42);
            sideLayout->addWidget(button);
            connect(button, &QPushButton::clicked, this, [this, page = item.second] {
                showPage(page);
                if (mobileNavigation) {
                    const int index = mobileNavigation->findData(page);
                    if (index >= 0) mobileNavigation->setCurrentIndex(index);
                }
            });
        }
        sideLayout->addStretch();
        auto *version = new QLabel(redroText("REDRO OS  ·  DESKTOP", "ريدرو OS  ·  سطح المكتب"));
        version->setStyleSheet("color:#92929b;font-size:10px;padding:8px;");
        sideLayout->addWidget(version);
        auto *mainPanel = new QWidget(root);
        auto *mainLayout = new QVBoxLayout(mainPanel);
        mainLayout->setContentsMargins(24, 22, 24, 20);
        mainLayout->setSpacing(14);
        mobileNavigation = new QComboBox(mainPanel);
        for (const auto &item : navigation) mobileNavigation->addItem(item.first, item.second);
        mobileNavigation->hide();
        mainLayout->addWidget(mobileNavigation);
        connect(mobileNavigation, qOverload<int>(&QComboBox::currentIndexChanged), this,
            [this](int) { showPage(mobileNavigation->currentData().toString()); });
        auto *heading = new QLabel(redroText("Redro Control Center", "مركز تحكم Redro"));
        heading->setObjectName("heading");
        mainLayout->addWidget(heading);
        auto *scroll = new QScrollArea(mainPanel);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        content = new QWidget(scroll);
        contentLayout = new QVBoxLayout(content);
        contentLayout->setContentsMargins(8, 8, 8, 18);
        contentLayout->setSpacing(12);
        scroll->setWidget(content);
        mainLayout->addWidget(scroll, 1);
        layout->addWidget(sidebar);
        layout->addWidget(mainPanel, 1);
        setCentralWidget(root);
        showOverview();
        QSettings settings("Redro", "ControlCenter");
        applyRedroStyle(settings.value("appearance", "dark").toString() == "dark");
    }

~RedroWindow() override {
        if (applications) g_ptr_array_unref(applications);
    }

protected:
    void resizeEvent(QResizeEvent *event) override {
        QMainWindow::resizeEvent(event);
        const bool compact = width() < 760;
        if (sidebarPanel) sidebarPanel->setVisible(!compact);
        if (mobileNavigation) mobileNavigation->setVisible(compact);
    }

private:
    QWidget *sidebarPanel{};
    QComboBox *mobileNavigation{};
    QWidget *content{};
    QVBoxLayout *contentLayout{};
    GPtrArray *applications{redro_app_catalog_list()};
    quint64 contentGeneration{0};

    void showPage(const QString &page) {
        if (page == "overview") showOverview();
        else if (page == "appearance") showAppearance();
        else if (page == "devices") showDevices();
        else if (page == "bluetooth") showBluetooth();
        else if (page == "network") showNetwork();
        else if (page == "sound") showSound();
        else if (page == "applications") showApplications();
        else if (page == "widgets") showWidgets();
        else if (page == "settings") showMoreSettings();
        else if (page == "updates") showSystemUpdates();
        else if (page == "system") showSystem();
        else if (page == "about") showAbout();
    }

    void clearContent() {
        ++contentGeneration;
        while (auto *item = contentLayout->takeAt(0)) {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
    }

    QLabel *addMetric(const QString &label, const QString &value) {
        auto *card = new QFrame(content);
        card->setObjectName("metric");
        auto *box = new QVBoxLayout(card);
        auto *name = new QLabel(label);
        auto *number = new QLabel(value);
        number->setStyleSheet("font-size:22px;font-weight:700;color:#ef3f4d;");
        box->addWidget(name);
        box->addWidget(number);
        contentLayout->addWidget(card);
        return number;
    }

    void showOverview() {
        clearContent();
        QStorageInfo storage(QDir::rootPath());
        addMetric(redroText("Operating system", "نظام التشغيل"), QSysInfo::prettyProductName().isEmpty()
            ? "Linux" : QSysInfo::prettyProductName());
        addMetric(redroText("Kernel", "النواة"), QSysInfo::kernelVersion());
        addMetric(redroText("Processor", "المعالج"), readCpuModel());
        addMetric(redroText("Memory", "الذاكرة"), readMemorySummary());
        addMetric(redroText("System uptime", "مدة تشغيل النظام"), readSystemUptime());
        addMetric(redroText("Root filesystem free", "المساحة الحرة في قسم النظام"), storage.isValid()
            ? QString::number(storage.bytesAvailable() / (1024 * 1024)) + " MB"
            : redroText("Unavailable", "غير متاح"));
        const char *desktop = std::getenv("XDG_CURRENT_DESKTOP");
        addMetric(redroText("Desktop environment", "بيئة سطح المكتب"), desktop && *desktop ? QString::fromUtf8(desktop) : "XFCE (default)");
        addMetric(redroText("Battery", "البطارية"), readBatterySummary());
        auto *networkMetric = addMetric(redroText("Network", "الشبكة"),
            redroText("Loading…", "جارٍ التحميل…"));
        auto *audioMetric = addMetric(redroText("Audio output", "مخرج الصوت"),
            redroText("Loading…", "جارٍ التحميل…"));
        const quint64 overviewGeneration = contentGeneration;
        runRedroCommand(this, "nmcli", {"-t", "-f", "STATE,CONNECTIVITY", "general"},
            [this, networkMetric, overviewGeneration](const QString &value, bool ok) {
                if (overviewGeneration != contentGeneration) return;
                networkMetric->setText(ok && !value.isEmpty() ? value :
                    redroText("Status unavailable", "الحالة غير متاحة"));
            });
        runRedroCommand(this, "wpctl", {"get-volume", "@DEFAULT_AUDIO_SINK@"},
            [this, audioMetric, overviewGeneration](const QString &value, bool ok) {
                if (overviewGeneration != contentGeneration) return;
                audioMetric->setText(ok && !value.isEmpty() ? value :
                    redroText("Audio status unavailable", "حالة الصوت غير متاحة"));
            });
        auto *quickControls = new QFrame(content);
        quickControls->setObjectName("metric");
        auto *quickLayout = new QHBoxLayout(quickControls);
        auto *networkButton = new QPushButton(redroText("Open network settings", "فتح إعدادات الشبكة"), quickControls);
        auto *audioButton = new QPushButton(redroText("Open audio mixer", "فتح خالط الصوت"), quickControls);
        connect(networkButton, &QPushButton::clicked, this, [this] { showNetwork(); });
        connect(audioButton, &QPushButton::clicked, this, [this] { showSound(); });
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
        auto *intro = new QLabel(redroText("Manage Redro desktop gadgets. Startup changes take effect at your next login.", "إدارة أدوات سطح مكتب Redro. تسري تغييرات بدء التشغيل عند تسجيل الدخول التالي."));
        intro->setWordWrap(true);
        contentLayout->addWidget(intro);

        const QList<QPair<QString, QString>> widgets = {
            {"clock", redroText("Clock and date", "الساعة والتاريخ")},
            {"system", redroText("CPU, memory and disk monitor", "مراقبة المعالج والذاكرة والقرص")},
            {"calendar", redroText("Calendar", "التقويم")}
        };

        for (const auto &widget : widgets) {
            auto *toggle = new QCheckBox(widget.second, content);
            toggle->setChecked(widgetEnabled(widget.first));
            toggle->setStyleSheet("QCheckBox { padding:12px; font-size:16px; }");
            connect(toggle, &QCheckBox::toggled, this,
                [this, id = widget.first, toggle](bool enabled) {
                    if (!setWidgetEnabled(id, enabled)) {
                        QMessageBox::warning(this, "Redro OS", redroText("Could not update this widget's startup setting.", "تعذر تحديث إعداد بدء تشغيل هذه الأداة."));
                        toggle->blockSignals(true);
                        toggle->setChecked(!enabled);
                        toggle->blockSignals(false);
                    }
                });
            contentLayout->addWidget(toggle);
        }

        auto *note = new QLabel(redroText("To reposition a gadget, drag its window on the desktop. Use XFCE window controls to minimize or close it.", "لنقل أداة، اسحب نافذتها على سطح المكتب. استخدم أزرار النوافذ في XFCE لتصغيرها أو إغلاقها."));
        note->setWordWrap(true);
        contentLayout->addWidget(note);
        contentLayout->addStretch();
    }


    void launchSettingsTool(const QString &tool, const QString &label) {
        const QString executable = QStandardPaths::findExecutable(tool);
        if (executable.isEmpty() || !QProcess::startDetached(executable, {})) {
            QMessageBox::warning(this, redroText("Redro OS", "ريدرو OS"),
                redroText("%1 is not available in this installation.", "الخيار %1 غير متوفر في هذا التثبيت.").arg(label));
        }
    }

    void applyRedroStyle(bool dark) {
        const QColor window = dark ? QColor("#171719") : QColor("#f5f5f6");
        const QColor surface = dark ? QColor("#202024") : QColor("#ffffff");
        const QColor raised = dark ? QColor("#2b2b30") : QColor("#eeeeF1");
        const QColor foreground = dark ? QColor("#f4f4f5") : QColor("#202024");
        const QColor muted = dark ? QColor("#b8b8c0") : QColor("#666670");
        const QColor border = dark ? QColor("#3b3b43") : QColor("#d6d6dc");
        const QColor accent = dark ? QColor("#d52d3b") : QColor("#c92736");
        const QColor hover = dark ? QColor("#791c24") : QColor("#f3c5ca");
        QPalette palette;
        palette.setColor(QPalette::Window, window);
        palette.setColor(QPalette::WindowText, foreground);
        palette.setColor(QPalette::Base, surface);
        palette.setColor(QPalette::AlternateBase, raised);
        palette.setColor(QPalette::Text, foreground);
        palette.setColor(QPalette::Button, raised);
        palette.setColor(QPalette::ButtonText, foreground);
        palette.setColor(QPalette::Highlight, accent);
        palette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
        palette.setColor(QPalette::PlaceholderText, muted);
        setPalette(palette);
        const QString bg = window.name();
        const QString panel = surface.name();
        const QString button = raised.name();
        const QString text = foreground.name();
        const QString secondary = muted.name();
        const QString line = border.name();
        const QString red = accent.name();
        const QString over = hover.name();
        setStyleSheet(
            "QMainWindow,QWidget { background:" + bg + "; color:" + text + "; }"
            "QWidget#sidebar { background:" + panel + "; border-right:1px solid " + line + "; }"
            "QLabel#brand { background:transparent; color:" + red + "; font-size:26px; font-weight:900; padding:18px 8px; }"
            "QLabel#heading { background:transparent; color:" + red + "; font-size:25px; font-weight:800; padding:8px; }"
            "QLabel { background:transparent; }"
            "QPushButton { background:" + button + "; color:" + text + "; border:1px solid " + line + "; border-radius:8px; padding:11px; }"
            "QPushButton:hover { background:" + over + "; border-color:" + red + "; }"
            "QPushButton:checked { background:" + red + "; color:#ffffff; }"
            "QPushButton#navButton { text-align:left; border:0; }"
            "QFrame#metric { background:" + panel + "; border:1px solid " + line + "; border-radius:10px; padding:18px; }"
            "QLineEdit,QListWidget,QTreeWidget,QTableWidget,QPlainTextEdit,QTextEdit,QComboBox { background:" + panel + "; color:" + text + "; border:1px solid " + line + "; border-radius:8px; padding:8px; selection-background-color:" + red + "; selection-color:#ffffff; }"
            "QComboBox QAbstractItemView,QMenu { background:" + panel + "; color:" + text + "; border:1px solid " + line + "; selection-background-color:" + red + "; }"
            "QCheckBox,QRadioButton { background:transparent; color:" + text + "; spacing:8px; }"
            "QHeaderView::section { background:" + button + "; color:" + text + "; border:0; padding:7px; }"
            "QScrollBar:vertical { background:" + bg + "; width:10px; margin:0; }"
            "QScrollBar::handle:vertical { background:" + secondary + "; border-radius:5px; min-height:24px; }"
            "QToolTip { background:" + panel + "; color:" + text + "; border:1px solid " + line + "; padding:5px; }"
            "QMessageBox,QDialog { background:" + bg + "; color:" + text + "; }"
        );
    }

    void setRedroTheme(bool dark) {
        QSettings settings("Redro", "ControlCenter");
        settings.setValue("appearance", dark ? "dark" : "light");
        if (!applyRedroAppearance(dark)) {
            QMessageBox::warning(this, "Redro OS",
                "The Redro appearance helper could not apply the GTK and XFCE theme.");
        }
        applyRedroStyle(dark);
    }

    void showDesktopSettings() {
        clearContent();
        auto *intro = new QLabel(
            redroText("Open the native XFCE settings panels. These tools change the actual Linux desktop, not a web preview.", "افتح لوحات إعدادات XFCE الأصلية. هذه الأدوات تغيّر إعدادات سطح مكتب Linux الفعلية."));
        intro->setWordWrap(true);
        contentLayout->addWidget(intro);

        auto *appearanceTitle = new QLabel(redroText("REDRO APPEARANCE", "مظهر REDRO"), content);
        appearanceTitle->setStyleSheet("color:#ef3f4d;font-weight:700;padding-top:12px;");
        contentLayout->addWidget(appearanceTitle);

        auto *darkButton = new QPushButton(redroText("Redro Dark", "ريدرو الداكن"), content);
        auto *lightButton = new QPushButton(redroText("Redro Light", "ريدرو الفاتح"), content);
        darkButton->setMinimumHeight(44);
        lightButton->setMinimumHeight(44);
        connect(darkButton, &QPushButton::clicked, this, [this] { setRedroTheme(true); });
        connect(lightButton, &QPushButton::clicked, this, [this] { setRedroTheme(false); });
        contentLayout->addWidget(darkButton);
        contentLayout->addWidget(lightButton);

        auto *xfceTitle = new QLabel(redroText("XFCE SETTINGS", "إعدادات XFCE"), content);
        xfceTitle->setStyleSheet("color:#ef3f4d;font-weight:700;padding-top:12px;");
        contentLayout->addWidget(xfceTitle);

        const QList<QPair<QString, QString>> panels = {
            {redroText("Desktop background", "خلفية سطح المكتب"), "xfdesktop-settings"},
            {"Appearance and themes", "xfce4-appearance-settings"},
            {redroText("Display and monitors", "الشاشة والشاشات"), "xfce4-display-settings"},
            {"Window manager", "xfwm4-settings"},
            {redroText("Panel preferences", "تفضيلات اللوحة"), "xfce4-panel --preferences"},
            {redroText("Window manager tweaks", "تحسينات مدير النوافذ"), "xfwm4-tweaks-settings"},
            {"Keyboard", "xfce4-keyboard-settings"},
            {redroText("Mouse and touchpad", "الفأرة ولوحة اللمس"), "xfce4-mouse-settings"},
            {redroText("Power management", "إدارة الطاقة"), "xfce4-power-manager-settings"},
            {redroText("Notifications", "الإشعارات"), "xfce4-notifyd-config"},
            {redroText("Preferred applications", "التطبيقات المفضلة"), "exo-preferred-applications"},
            {redroText("Session and startup", "الجلسة وبدء التشغيل"), "xfce4-session-settings"},
            {redroText("Accessibility", "إمكانية الوصول"), "xfce4-accessibility-settings"},
            {redroText("Nemo file manager", "مدير الملفات Nemo"), "nemo"}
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
            redroText("Redro keeps XFCE's native configuration tools so wallpaper, theme, display, and panel changes remain compatible with the desktop environment.", "يحافظ Redro على أدوات إعداد XFCE الأصلية لضمان توافق تغييرات الخلفية والسمات والشاشة واللوحة مع بيئة سطح المكتب."));
        note->setWordWrap(true);
        contentLayout->addWidget(note);
        contentLayout->addStretch();
    }

    void addSectionTitle(const QString &title, const QString &description) {
        auto *heading = new QLabel(title, content);
        heading->setStyleSheet("font-size:21px;font-weight:800;padding:6px 2px 0;");
        contentLayout->addWidget(heading);
        auto *subtitle = new QLabel(description, content);
        subtitle->setWordWrap(true);
        subtitle->setStyleSheet("color:#92929b;padding:0 2px 8px;");
        contentLayout->addWidget(subtitle);
    }

    void addActionCard(const QString &title, const QString &description,
                       const QString &tool, const QString &label) {
        auto *card = new QFrame(content);
        card->setObjectName("metric");
        auto *row = new QHBoxLayout(card);
        auto *texts = new QVBoxLayout();
        auto *name = new QLabel(title, card);
        name->setStyleSheet("font-size:15px;font-weight:800;");
        auto *detail = new QLabel(description, card);
        detail->setWordWrap(true);
        detail->setStyleSheet("color:#92929b;");
        texts->addWidget(name);
        texts->addWidget(detail);
        auto *button = new QPushButton(redroText("Open", "فتح"), card);
        button->setMinimumWidth(90);
        connect(button, &QPushButton::clicked, this, [this, tool, label] {
            launchSettingsTool(tool, label);
        });
        row->addLayout(texts, 1);
        row->addWidget(button);
        contentLayout->addWidget(card);
    }

    void showAppearance() {
        clearContent();
        addSectionTitle(redroText("Personalization", "التخصيص"), redroText("Make Redro feel consistent across your desktop.", "خصص مظهر Redro ووحّد التجربة عبر سطح المكتب."));
        auto *languageCard = new QFrame(content);
        languageCard->setObjectName("metric");
        auto *languageLayout = new QVBoxLayout(languageCard);
        auto *languageTitle = new QLabel(redroText("Interface language", "لغة الواجهة"), languageCard);
        auto *languageSelect = new QComboBox(languageCard);
        languageSelect->addItem("العربية", "ar");
        languageSelect->addItem("English", "en");
        QSettings languageSettings("Redro", "ControlCenter");
        const QString savedLanguage = languageSettings.value("language", "ar").toString();
        languageSelect->setCurrentIndex(languageSelect->findData(savedLanguage));
        auto *languageNote = new QLabel(redroText("Choose the language used across Redro Control Center.", "اختر لغة جميع صفحات مركز تحكم Redro. سيُعاد فتح المركز لتطبيق التغيير."), languageCard);
        languageNote->setWordWrap(true);
        languageLayout->addWidget(languageTitle);
        languageLayout->addWidget(languageSelect);
        languageLayout->addWidget(languageNote);
        contentLayout->addWidget(languageCard);
        connect(languageSelect, qOverload<int>(&QComboBox::currentIndexChanged), this,
            [this, languageSelect](int) {
                QSettings("Redro", "ControlCenter").setValue("language", languageSelect->currentData().toString());
                QMessageBox::information(this, redroText("Language updated", "تم تحديث اللغة"),
                    redroText("Restart Control Center to apply the new language.", "أعد فتح مركز التحكم لتطبيق اللغة الجديدة."));
            });
        auto *card = new QFrame(content);
        card->setObjectName("metric");
        auto *box = new QVBoxLayout(card);
        auto *title = new QLabel(redroText("Redro appearance", "مظهر Redro"), card);
        title->setStyleSheet("font-size:17px;font-weight:800;");
        auto *description = new QLabel(redroText("Choose charcoal and red dark mode or white and red light mode. GTK applications and the Control Center follow the selected mode.", "اختر الوضع الداكن بالفحمي والأحمر أو الوضع الفاتح بالأبيض والأحمر. ستتبع تطبيقات GTK ومركز التحكم الوضع المحدد."), card);
        description->setWordWrap(true);
        auto *buttons = new QHBoxLayout();
        auto *dark = new QPushButton(redroText("Redro Dark", "ريدرو الداكن"), card);
        auto *light = new QPushButton(redroText("Redro Light", "ريدرو الفاتح"), card);
        dark->setMinimumHeight(48);
        light->setMinimumHeight(48);
        buttons->addWidget(dark);
        buttons->addWidget(light);
        connect(dark, &QPushButton::clicked, this, [this] { setRedroTheme(true); });
        connect(light, &QPushButton::clicked, this, [this] { setRedroTheme(false); });
        box->addWidget(title);
        box->addWidget(description);
        box->addLayout(buttons);
        contentLayout->addWidget(card);
        addActionCard(redroText("GTK appearance", "مظهر GTK"), redroText("Open XFCE theme and icon settings.", "فتح إعدادات السمات والأيقونات في XFCE."), "xfce4-appearance-settings", "Appearance settings");
        addActionCard(redroText("Window decorations", "زخارف النوافذ"), redroText("Configure title bars, buttons and focus behavior.", "ضبط أشرطة العناوين والأزرار وسلوك التركيز."), "xfwm4-settings", "Window manager");
        addActionCard(redroText("Desktop background", "خلفية سطح المكتب"), redroText("Choose wallpaper and desktop icon behavior.", "اختيار الخلفية وسلوك أيقونات سطح المكتب."), "xfdesktop-settings", "Desktop settings");
        contentLayout->addStretch();
    }

    void showMoreSettings() {
        clearContent();
        addSectionTitle(
            redroText("More settings", "إعدادات إضافية"),
            redroText("Familiar XFCE tools, organized with clear descriptions. These open the original system settings dialogs.",
                      "أدوات XFCE الأصلية مرتبة مع شرح واضح. يفتح كل خيار نافذة الإعدادات المعروفة دون اختراع بدائل جديدة.")
        );

        addSectionTitle(redroText("Desktop and appearance", "سطح المكتب والمظهر"),
                        redroText("Change how your desktop looks and behaves.", "تحكم بشكل سطح المكتب وطريقة عمله."));
        addActionCard(redroText("Appearance and themes", "المظهر والسمات"),
                      redroText("GTK themes, icons, fonts and interface styling.", "سمات GTK والأيقونات والخطوط ومظهر الواجهة."),
                      "xfce4-appearance-settings", redroText("Appearance settings", "إعدادات المظهر"));
        addActionCard(redroText("Desktop background and icons", "خلفية سطح المكتب والأيقونات"),
                      redroText("Wallpaper, desktop icons and behavior.", "الخلفية وأيقونات سطح المكتب وسلوكها."),
                      "xfdesktop-settings", redroText("Desktop settings", "إعدادات سطح المكتب"));
        addActionCard(redroText("Window manager", "مدير النوافذ"),
                      redroText("Window borders, title bars, focus and workspaces.", "إطارات النوافذ وأشرطة العناوين والتركيز ومساحات العمل."),
                      "xfwm4-settings", redroText("Window manager settings", "إعدادات مدير النوافذ"));
        addActionCard(redroText("Session and startup", "الجلسة وبدء التشغيل"),
                      redroText("Choose startup applications and session behavior.", "اختر تطبيقات بدء التشغيل وسلوك جلسة سطح المكتب."),
                      "xfce4-session-settings", redroText("Session settings", "إعدادات الجلسة"));

        addSectionTitle(redroText("Applications and input", "التطبيقات والإدخال"),
                        redroText("Choose default applications and configure accessibility.", "حدد التطبيقات الافتراضية واضبط خيارات تسهيل الاستخدام."));
        addActionCard(redroText("Default applications", "التطبيقات الافتراضية"),
                      redroText("Choose your preferred web browser, mail client and file manager.", "اختر متصفح الويب وبرنامج البريد ومدير الملفات المفضل."),
                      "exo-preferred-applications", redroText("Default applications", "التطبيقات الافتراضية"));
        addActionCard(redroText("Accessibility", "تسهيل الاستخدام"),
                      redroText("Assistive features for keyboard and interface interaction.", "ميزات مساعدة للتعامل مع لوحة المفاتيح والواجهة."),
                      "xfce4-accessibility-settings", redroText("Accessibility settings", "إعدادات تسهيل الاستخدام"));
        addActionCard(redroText("XFCE settings manager", "مدير إعدادات XFCE"),
                      redroText("Open the complete collection of native XFCE settings.", "افتح مجموعة إعدادات XFCE الأصلية كاملة."),
                      "xfce4-settings-manager", redroText("XFCE settings manager", "مدير إعدادات XFCE"));
        contentLayout->addStretch();
    }

    void showDevices() {
        clearContent();
        addSectionTitle(redroText("Devices", "الأجهزة"), redroText("Manage connected hardware and input/display preferences.", "إدارة الأجهزة المتصلة وتفضيلات الإدخال والشاشة."));
        addActionCard(redroText("Display and monitors", "الشاشة والشاشات"), redroText("Resolution, refresh rate and monitor arrangement.", "الدقة ومعدل التحديث وترتيب الشاشات."), "xfce4-display-settings", redroText("Display settings", "إعدادات الشاشة"));
        addActionCard("Keyboard", redroText("Keyboard layout, shortcuts and repeat behavior.", "تخطيط لوحة المفاتيح والاختصارات وسلوك تكرار المفاتيح."), "xfce4-keyboard-settings", redroText("Keyboard settings", "إعدادات لوحة المفاتيح"));
        addActionCard(redroText("Mouse and touchpad", "الفأرة ولوحة اللمس"), redroText("Pointer speed, buttons and touchpad behavior.", "سرعة المؤشر والأزرار وسلوك لوحة اللمس."), "xfce4-mouse-settings", redroText("Mouse settings", "إعدادات الفأرة"));
        addActionCard(redroText("Power management", "إدارة الطاقة"), redroText("Screen blanking, power profile and battery behavior.", "إطفاء الشاشة ووضع الطاقة وسلوك البطارية."), "xfce4-power-manager-settings", redroText("Power settings", "إعدادات الطاقة"));
        addActionCard(redroText("File manager", "مدير الملفات"), redroText("Browse disks, removable media and mounted devices.", "استعراض الأقراص والوسائط القابلة للإزالة والأجهزة الموصولة."), "nemo", "Nemo");
        contentLayout->addStretch();
    }

    void showBluetooth() {
        clearContent();
        addSectionTitle(redroText("Bluetooth", "بلوتوث"),
            redroText("Manage Bluetooth power, discover nearby devices and connect paired devices.",
                      "إدارة تشغيل البلوتوث واكتشاف الأجهزة القريبة والاتصال بالأجهزة المقترنة."));

        auto *statusCard = new QFrame(content);
        statusCard->setObjectName("metric");
        auto *statusLayout = new QVBoxLayout(statusCard);
        auto *statusTitle = new QLabel(redroText("Bluetooth status", "حالة البلوتوث"), statusCard);
        statusTitle->setStyleSheet("font-weight:800;font-size:15px;");
        auto *status = new QLabel(redroText("Loading Bluetooth status…", "جارٍ تحميل حالة البلوتوث…"), statusCard);
        status->setWordWrap(true);
        statusLayout->addWidget(statusTitle);
        statusLayout->addWidget(status);
        contentLayout->addWidget(statusCard);

        auto *powerRow = new QHBoxLayout();
        auto *powerOn = new QPushButton(redroText("Power on", "تشغيل"), content);
        auto *powerOff = new QPushButton(redroText("Power off", "إيقاف"), content);
        auto *serviceButton = new QPushButton(redroText("Enable Bluetooth service", "تفعيل خدمة البلوتوث"), content);
        powerRow->addWidget(powerOn);
        powerRow->addWidget(powerOff);
        powerRow->addWidget(serviceButton);
        contentLayout->addLayout(powerRow);

        auto *devicesCard = new QFrame(content);
        devicesCard->setObjectName("metric");
        auto *devicesLayout = new QVBoxLayout(devicesCard);
        auto *devicesTitle = new QLabel(redroText("Available devices", "الأجهزة المتاحة"), devicesCard);
        devicesTitle->setStyleSheet("font-weight:800;font-size:15px;");
        auto *devices = new QComboBox(devicesCard);
        auto *scanRow = new QHBoxLayout();
        auto *scanStart = new QPushButton(redroText("Start scan", "بدء البحث"), devicesCard);
        auto *scanStop = new QPushButton(redroText("Stop scan", "إيقاف البحث"), devicesCard);
        auto *refresh = new QPushButton(redroText("Refresh", "تحديث"), devicesCard);
        scanRow->addWidget(scanStart);
        scanRow->addWidget(scanStop);
        scanRow->addWidget(refresh);
        auto *actions = new QHBoxLayout();
        auto *agent = new QPushButton(redroText("Enable pairing agent", "تفعيل وكيل الاقتران"), devicesCard);
        auto *pair = new QPushButton(redroText("Pair", "اقتران"), devicesCard);
        auto *trust = new QPushButton(redroText("Trust", "وثوق"), devicesCard);
        auto *connectDevice = new QPushButton(redroText("Connect", "اتصال"), devicesCard);
        auto *disconnectDevice = new QPushButton(redroText("Disconnect", "قطع الاتصال"), devicesCard);
        actions->addWidget(agent);
        actions->addWidget(pair);
        actions->addWidget(trust);
        actions->addWidget(connectDevice);
        actions->addWidget(disconnectDevice);
        auto *feedback = new QLabel(redroText("Ready", "جاهز"), devicesCard);
        feedback->setWordWrap(true);
        devicesLayout->addWidget(devicesTitle);
        devicesLayout->addWidget(devices);
        devicesLayout->addLayout(scanRow);
        devicesLayout->addLayout(actions);
        devicesLayout->addWidget(feedback);
        contentLayout->addWidget(devicesCard);

        const quint64 generation = contentGeneration;
        const auto refreshState = [this, status, devices, generation] {
            status->setText(redroText("Loading Bluetooth status…", "جارٍ تحميل حالة البلوتوث…"));
            runRedroCommand(this, "bluetoothctl", {"show"},
                [this, status, devices, generation](const QString &info, bool ok) {
                    if (generation != contentGeneration) return;
                    QString state = info;
                    if (!ok) state = redroText("Bluetooth service unavailable. Enable the service and try again.",
                                               "خدمة البلوتوث غير متاحة. فعّل الخدمة ثم حاول مجدداً.");
                    else {
                        state.replace("Powered: yes", redroText("Powered: yes", "التشغيل: نعم"));
                        state.replace("Powered: no", redroText("Powered: no", "التشغيل: لا"));
                        state.replace("Discovering: yes", redroText("Discovering: yes", "البحث: نشط"));
                        state.replace("Discovering: no", redroText("Discovering: no", "البحث: متوقف"));
                    }
                    status->setText(state);
                    runRedroCommand(this, "bluetoothctl", {"devices"},
                        [devices, generation, this](const QString &rows, bool devicesOk) {
                            if (generation != contentGeneration) return;
                            const QString selected = devices->currentData().toString();
                            devices->clear();
                            if (devicesOk) {
                                for (const QString &line : rows.split('\n', Qt::SkipEmptyParts)) {
                                    const QRegularExpression match("^Device\\s+([0-9A-Fa-f:]{17})\\s+(.+)$");
                                    const auto result = match.match(line.trimmed());
                                    if (result.hasMatch())
                                        devices->addItem(result.captured(2), result.captured(1));
                                }
                            }
                            const int index = devices->findData(selected);
                            if (index >= 0) devices->setCurrentIndex(index);
                            if (devices->count() == 0)
                                devices->addItem(redroText("No devices found yet", "لم يتم العثور على أجهزة بعد"), QString());
                        });
                });
        };
        const auto selectedAddress = [devices] { return devices->currentData().toString(); };
        const auto runBluetooth = [this, refreshState, feedback, generation](const QStringList &args, const QString &action) {
            feedback->setText(redroText("Working…", "جارٍ التنفيذ…"));
            runRedroCommand(this, "bluetoothctl", args,
                [refreshState, feedback, generation, this, action](const QString &output, bool ok) {
                    if (generation != contentGeneration) return;
                    const QString detail = output.trimmed();
                    feedback->setText(ok
                        ? redroText("Completed: ", "اكتمل: ") + action + (detail.isEmpty() ? QString() : "\n" + detail)
                        : redroText("Could not complete: ", "تعذر التنفيذ: ") + action + (detail.isEmpty() ? QString() : "\n" + detail));
                    refreshState();
                });
        };
        connect(powerOn, &QPushButton::clicked, this, [runBluetooth] { runBluetooth({"power", "on"}, redroText("Power on", "تشغيل البلوتوث")); });
        connect(powerOff, &QPushButton::clicked, this, [runBluetooth] { runBluetooth({"power", "off"}, redroText("Power off", "إيقاف البلوتوث")); });
        connect(serviceButton, &QPushButton::clicked, this, [this, refreshState, feedback, generation] {
            feedback->setText(redroText("Requesting administrator permission…", "بانتظار صلاحية المسؤول…"));
            runRedroCommand(this, "pkexec", {"systemctl", "enable", "--now", "bluetooth.service"},
                [refreshState, feedback, generation, this](const QString &output, bool ok) {
                    if (generation != contentGeneration) return;
                    feedback->setText(ok ? redroText("Bluetooth service enabled.", "تم تفعيل خدمة البلوتوث.")
                                         : redroText("Could not enable Bluetooth service.", "تعذر تفعيل خدمة البلوتوث."));
                    if (!output.trimmed().isEmpty()) feedback->setText(feedback->text() + "\n" + output.trimmed());
                    refreshState();
                });
        });
        connect(agent, &QPushButton::clicked, this, [this, feedback, refreshState, generation] {
            feedback->setText(redroText("Enabling pairing agent…", "جارٍ تفعيل وكيل الاقتران…"));
            runRedroCommand(this, "bluetoothctl", {"agent", "on"},
                [this, feedback, refreshState, generation](const QString &, bool agentOk) {
                    if (generation != contentGeneration) return;
                    if (!agentOk) {
                        feedback->setText(redroText("Could not enable pairing agent.", "تعذر تفعيل وكيل الاقتران."));
                        return;
                    }
                    runRedroCommand(this, "bluetoothctl", {"default-agent"},
                        [this, feedback, refreshState, generation](const QString &, bool defaultOk) {
                            if (generation != contentGeneration) return;
                            feedback->setText(defaultOk
                                ? redroText("Pairing agent is active and set as default.", "وكيل الاقتران نشط وتم تعيينه افتراضياً.")
                                : redroText("Agent enabled, but could not set it as default.", "تم تفعيل الوكيل لكن تعذر تعيينه افتراضياً."));
                            refreshState();
                        });
                });
        });
        connect(scanStart, &QPushButton::clicked, this, [runBluetooth] { runBluetooth({"scan", "on"}, redroText("Discovery started", "بدأ البحث")); });
        connect(scanStop, &QPushButton::clicked, this, [runBluetooth] { runBluetooth({"scan", "off"}, redroText("Discovery stopped", "توقف البحث")); });
        connect(refresh, &QPushButton::clicked, this, refreshState);
        connect(pair, &QPushButton::clicked, this, [runBluetooth, selectedAddress] {
            const QString address = selectedAddress();
            if (!address.isEmpty()) runBluetooth({"pair", address}, redroText("Pairing", "الاقتران"));
        });
        connect(trust, &QPushButton::clicked, this, [runBluetooth, selectedAddress] {
            const QString address = selectedAddress();
            if (!address.isEmpty()) runBluetooth({"trust", address}, redroText("Trust device", "منح الثقة للجهاز"));
        });
        connect(connectDevice, &QPushButton::clicked, this, [runBluetooth, selectedAddress] {
            const QString address = selectedAddress();
            if (!address.isEmpty()) runBluetooth({"connect", address}, redroText("Connect device", "الاتصال بالجهاز"));
        });
        connect(disconnectDevice, &QPushButton::clicked, this, [runBluetooth, selectedAddress] {
            const QString address = selectedAddress();
            if (!address.isEmpty()) runBluetooth({"disconnect", address}, redroText("Disconnect device", "قطع الاتصال بالجهاز"));
        });
        refreshState();
        contentLayout->addStretch();
    }

    void showNetwork() {
        clearContent();
        addSectionTitle(redroText("Network", "الشبكة"),
            redroText("Redro connection controls for Wi-Fi, Ethernet and saved profiles.",
                      "إدارة اتصالات Wi-Fi وEthernet والملفات المحفوظة من واجهة Redro."));

        auto *statusCard = new QFrame(content);
        statusCard->setObjectName("metric");
        auto *statusLayout = new QVBoxLayout(statusCard);
        auto *statusTitle = new QLabel(redroText("Connection status", "حالة الاتصال"), statusCard);
        statusTitle->setStyleSheet("font-weight:800;font-size:15px;");
        auto *status = new QLabel(redroText("Loading network status…", "جارٍ تحميل حالة الشبكة…"), statusCard);
        status->setWordWrap(true);
        status->setMinimumHeight(58);
        statusLayout->addWidget(statusTitle);
        statusLayout->addWidget(status);
        contentLayout->addWidget(statusCard);

        auto *wifiRow = new QHBoxLayout();
        auto *wifiOn = new QPushButton(redroText("Turn Wi-Fi on", "تشغيل Wi-Fi"), content);
        auto *wifiOff = new QPushButton(redroText("Turn Wi-Fi off", "إيقاف Wi-Fi"), content);
        wifiOn->setMinimumHeight(44);
        wifiOff->setMinimumHeight(44);
        wifiRow->addWidget(wifiOn);
        wifiRow->addWidget(wifiOff);
        contentLayout->addLayout(wifiRow);

        auto *nearbyCard = new QFrame(content);
        nearbyCard->setObjectName("metric");
        auto *nearbyLayout = new QVBoxLayout(nearbyCard);
        auto *nearbyTitle = new QLabel(redroText("Nearby Wi-Fi networks", "شبكات Wi-Fi القريبة"), nearbyCard);
        nearbyTitle->setStyleSheet("font-weight:800;font-size:15px;");
        auto *nearbyNetworks = new QComboBox(nearbyCard);
        auto *scanWifi = new QPushButton(redroText("Scan networks", "البحث عن الشبكات"), nearbyCard);
        auto *joinWifi = new QPushButton(redroText("Connect to selected network", "الاتصال بالشبكة المحددة"), nearbyCard);
        auto *wifiFeedback = new QLabel(redroText("Scan to find nearby networks.", "ابحث عن الشبكات القريبة أولاً."), nearbyCard);
        wifiFeedback->setWordWrap(true);
        nearbyLayout->addWidget(nearbyTitle);
        nearbyLayout->addWidget(nearbyNetworks);
        nearbyLayout->addWidget(scanWifi);
        nearbyLayout->addWidget(joinWifi);
        nearbyLayout->addWidget(wifiFeedback);
        contentLayout->addWidget(nearbyCard);

        auto *profilesCard = new QFrame(content);
        profilesCard->setObjectName("metric");
        auto *profilesLayout = new QVBoxLayout(profilesCard);
        auto *profilesTitle = new QLabel(redroText("Saved connections", "الاتصالات المحفوظة"), profilesCard);
        profilesTitle->setStyleSheet("font-weight:800;font-size:15px;");
        auto *profiles = new QComboBox(profilesCard);
        auto *profileActions = new QHBoxLayout();
        auto *connectButton = new QPushButton(redroText("Connect", "اتصال"), profilesCard);
        auto *disconnectButton = new QPushButton(redroText("Disconnect", "قطع الاتصال"), profilesCard);
        auto *refreshButton = new QPushButton(redroText("Refresh", "تحديث"), profilesCard);
        profileActions->addWidget(connectButton);
        profileActions->addWidget(disconnectButton);
        profileActions->addWidget(refreshButton);
        profilesLayout->addWidget(profilesTitle);
        profilesLayout->addWidget(profiles);
        profilesLayout->addLayout(profileActions);
        contentLayout->addWidget(profilesCard);

        const quint64 generation = contentGeneration;
        const auto refresh = [this, status, profiles, generation] {
            status->setText(redroText("Loading network status…", "جارٍ تحميل حالة الشبكة…"));
            runRedroCommand(this, "nmcli", {"-t", "-f", "STATE,CONNECTIVITY", "general"},
                [this, status, profiles, generation](const QString &state, bool ok) {
                    if (generation != contentGeneration) return;
                    QString displayState = state;
                    displayState.replace("disconnected", redroText("Disconnected", "غير متصل"));
                    displayState.replace("connected", redroText("Connected", "متصل"));
                    status->setText(ok && !state.isEmpty() ? displayState :
                        redroText("NetworkManager is unavailable or not responding.", "NetworkManager غير متاح أو لا يستجيب."));
                    runRedroCommand(this, "nmcli", {"-t", "-f", "NAME,TYPE", "connection", "show"},
                        [this, profiles, generation](const QString &rows, bool profilesOk) {
                            if (generation != contentGeneration) return;
                            profiles->clear();
                            if (profilesOk) {
                                for (const QString &line : rows.split('\n', Qt::SkipEmptyParts)) {
                                    const int split = line.lastIndexOf(':');
                                    if (split <= 0) continue;
                                    const QString name = line.left(split).replace("\\:", ":");
                                    const QString type = line.mid(split + 1);
                                    profiles->addItem(name, name);
                                    profiles->setItemData(profiles->count() - 1, type, Qt::ToolTipRole);
                                }
                            }
                            if (profiles->count() == 0)
                                profiles->addItem(redroText("No saved connections", "لا توجد اتصالات محفوظة"), QString());
                        });
                });
        };
        const auto runAndRefresh = [this, refresh](const QStringList &args) {
            runRedroCommand(this, "nmcli", args, [refresh](const QString &, bool) { refresh(); });
        };
        connect(wifiOn, &QPushButton::clicked, this, [runAndRefresh] {
            runAndRefresh({"radio", "wifi", "on"});
        });
        connect(wifiOff, &QPushButton::clicked, this, [runAndRefresh] {
            runAndRefresh({"radio", "wifi", "off"});
        });
        connect(connectButton, &QPushButton::clicked, this, [this, profiles, refresh] {
            const QString name = profiles->currentData().toString();
            if (name.isEmpty()) return;
            runRedroCommand(this, "nmcli", {"connection", "up", "id", name},
                [refresh](const QString &, bool) { refresh(); });
        });
        connect(disconnectButton, &QPushButton::clicked, this, [this, profiles, refresh] {
            const QString name = profiles->currentData().toString();
            if (name.isEmpty()) return;
            runRedroCommand(this, "nmcli", {"connection", "down", "id", name},
                [refresh](const QString &, bool) { refresh(); });
        });
        connect(scanWifi, &QPushButton::clicked, this, [this, nearbyNetworks, wifiFeedback, generation] {
            wifiFeedback->setText(redroText("Scanning nearby networks…", "جارٍ البحث عن الشبكات القريبة…"));
            runRedroCommand(this, "nmcli", {"-t", "-f", "SSID,SIGNAL,SECURITY", "device", "wifi", "list"},
                [this, nearbyNetworks, wifiFeedback, generation](const QString &rows, bool ok) {
                    if (generation != contentGeneration) return;
                    nearbyNetworks->clear();
                    if (ok) {
                        QSet<QString> seen;
                        for (const QString &line : rows.split('\n', Qt::SkipEmptyParts)) {
                            const QStringList fields = line.split(':');
                            if (fields.size() < 3) continue;
                            const QString ssid = fields.mid(0, fields.size() - 2).join(":").replace("\\:", ":").trimmed();
                            const QString signal = fields.at(fields.size() - 2);
                            const QString security = fields.last();
                            if (ssid.isEmpty() || seen.contains(ssid)) continue;
                            seen.insert(ssid);
                            nearbyNetworks->addItem(QString("%1  ·  %2%  ·  %3")
                                .arg(ssid, signal, security.isEmpty() ? redroText("Open", "مفتوحة") : security), ssid);
                            nearbyNetworks->setItemData(nearbyNetworks->count() - 1, security, Qt::ToolTipRole);
                        }
                    }
                    wifiFeedback->setText(!ok
                        ? redroText("Could not scan. Check that Wi-Fi is enabled and NetworkManager is running.", "تعذر البحث. تحقق من تشغيل Wi-Fi وخدمة NetworkManager.")
                        : nearbyNetworks->count() == 0
                            ? redroText("No visible networks found.", "لم يتم العثور على شبكات ظاهرة.")
                            : redroText("Select a network, then connect.", "اختر شبكة ثم اضغط اتصال."));
                });
        });
        connect(joinWifi, &QPushButton::clicked, this, [this, nearbyNetworks, wifiFeedback, generation] {
            const QString ssid = nearbyNetworks->currentData().toString();
            if (ssid.isEmpty()) {
                wifiFeedback->setText(redroText("Select a Wi-Fi network first.", "اختر شبكة Wi-Fi أولاً."));
                return;
            }
            QDialog dialog(this);
            dialog.setWindowTitle(redroText("Connect to Wi-Fi", "الاتصال بشبكة Wi-Fi"));
            dialog.setLayoutDirection(redroArabic() ? Qt::RightToLeft : Qt::LeftToRight);
            auto *layout = new QVBoxLayout(&dialog);
            auto *name = new QLabel(ssid, &dialog);
            auto *password = new QLineEdit(&dialog);
            password->setEchoMode(QLineEdit::Password);
            password->setPlaceholderText(redroText("Wi-Fi password (leave empty for open networks)", "كلمة مرور Wi-Fi (اتركها فارغة للشبكات المفتوحة)"));
            auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
            layout->addWidget(name);
            layout->addWidget(password);
            layout->addWidget(buttons);
            connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
            connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
            if (dialog.exec() != QDialog::Accepted) return;
            const QString secret = password->text();
            const QString security = nearbyNetworks->currentData(Qt::ToolTipRole).toString();
            if (!security.isEmpty() && secret.isEmpty()) {
                wifiFeedback->setText(redroText("Enter the password for this secured network.", "أدخل كلمة مرور هذه الشبكة المحمية."));
                return;
            }
            QStringList args{"device", "wifi", "connect", ssid};
            if (!secret.isEmpty()) args << "password" << secret;
            wifiFeedback->setText(redroText("Connecting…", "جارٍ الاتصال…"));
            runRedroCommand(this, "nmcli", args,
                [this, wifiFeedback, generation](const QString &output, bool ok) {
                    if (generation != contentGeneration) return;
                    wifiFeedback->setText(ok
                        ? redroText("Wi-Fi connected.", "تم الاتصال بشبكة Wi-Fi.")
                        : redroText("Connection failed. Check the password and try again.", "فشل الاتصال. تحقق من كلمة المرور وحاول مجدداً."));
                    if (!output.trimmed().isEmpty()) wifiFeedback->setText(wifiFeedback->text() + "\\n" + output.trimmed());
                });
        });
        connect(refreshButton, &QPushButton::clicked, this, refresh);
        refresh();
        contentLayout->addStretch();
    }

    void showSound() {
        clearContent();
        addSectionTitle(redroText("Sound", "الصوت"),
            redroText("Redro audio controls for output devices, volume and microphone.",
                      "التحكم بمخارج الصوت ومستوى الصوت والميكروفون من واجهة Redro."));

        auto *outputCard = new QFrame(content);
        outputCard->setObjectName("metric");
        auto *outputLayout = new QVBoxLayout(outputCard);
        auto *outputTitle = new QLabel(redroText("Output device", "جهاز الإخراج"), outputCard);
        outputTitle->setStyleSheet("font-weight:800;font-size:15px;");
        auto *outputs = new QComboBox(outputCard);
        auto *volumeLabel = new QLabel(redroText("Loading audio devices…", "جارٍ تحميل أجهزة الصوت…"), outputCard);
        volumeLabel->setWordWrap(true);
        auto *volumeButtons = new QHBoxLayout();
        auto *volumeDown = new QPushButton(redroText("− 5%", "− ٥٪"), outputCard);
        auto *volumeUp = new QPushButton(redroText("+ 5%", "+ ٥٪"), outputCard);
        auto *muteOutput = new QPushButton(redroText("Mute / Unmute", "كتم / إلغاء الكتم"), outputCard);
        volumeButtons->addWidget(volumeDown);
        volumeButtons->addWidget(volumeUp);
        volumeButtons->addWidget(muteOutput);
        outputLayout->addWidget(outputTitle);
        outputLayout->addWidget(outputs);
        outputLayout->addWidget(volumeLabel);
        outputLayout->addLayout(volumeButtons);
        contentLayout->addWidget(outputCard);

        auto *inputCard = new QFrame(content);
        inputCard->setObjectName("metric");
        auto *inputLayout = new QVBoxLayout(inputCard);
        auto *inputTitle = new QLabel(redroText("Input device", "جهاز الإدخال"), inputCard);
        inputTitle->setStyleSheet("font-weight:800;font-size:15px;");
        auto *inputs = new QComboBox(inputCard);
        auto *muteInput = new QPushButton(redroText("Mute / Unmute microphone", "كتم / إلغاء كتم الميكروفون"), inputCard);
        inputLayout->addWidget(inputTitle);
        inputLayout->addWidget(inputs);
        inputLayout->addWidget(muteInput);
        contentLayout->addWidget(inputCard);

        const quint64 generation = contentGeneration;
        const auto refresh = [this, outputs, inputs, volumeLabel, generation] {
            volumeLabel->setText(redroText("Loading audio devices…", "جارٍ تحميل أجهزة الصوت…"));
            outputs->clear();
            inputs->clear();
            runRedroCommand(this, "pactl", {"list", "short", "sinks"},
                [this, outputs, inputs, volumeLabel, generation](const QString &sinkRows, bool sinksOk) {
                    if (generation != contentGeneration) return;
                    if (sinksOk) {
                        for (const QString &line : sinkRows.split('\n', Qt::SkipEmptyParts)) {
                            const QStringList fields = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
                            if (fields.size() >= 2) outputs->addItem(fields[1], fields[1]);
                        }
                    }
                    runRedroCommand(this, "pactl", {"get-default-sink"},
                        [this, outputs, inputs, volumeLabel, generation](const QString &defaultSink, bool) {
                            if (generation != contentGeneration) return;
                            const int sinkIndex = outputs->findData(defaultSink);
                            if (sinkIndex >= 0) outputs->setCurrentIndex(sinkIndex);
                            if (outputs->count() == 0)
                                outputs->addItem(redroText("No output devices found", "لم يتم العثور على أجهزة إخراج"), QString());
                            runRedroCommand(this, "pactl", {"list", "short", "sources"},
                                [this, outputs, inputs, volumeLabel, generation](const QString &sourceRows, bool sourcesOk) {
                                    if (generation != contentGeneration) return;
                                    if (sourcesOk) {
                                        for (const QString &line : sourceRows.split('\n', Qt::SkipEmptyParts)) {
                                            const QStringList fields = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
                                            if (fields.size() >= 2 && !fields[1].endsWith(".monitor"))
                                                inputs->addItem(fields[1], fields[1]);
                                        }
                                    }
                                    runRedroCommand(this, "pactl", {"get-default-source"},
                                        [this, outputs, inputs, volumeLabel, generation](const QString &defaultSource, bool) {
                                            if (generation != contentGeneration) return;
                                            const int sourceIndex = inputs->findData(defaultSource);
                                            if (sourceIndex >= 0) inputs->setCurrentIndex(sourceIndex);
                                            if (inputs->count() == 0)
                                                inputs->addItem(redroText("No input devices found", "لم يتم العثور على أجهزة إدخال"), QString());
                                            runRedroCommand(this, "wpctl", {"get-volume", "@DEFAULT_AUDIO_SINK@"},
                                                [volumeLabel](const QString &volume, bool ok) {
                                                    volumeLabel->setText(ok && !volume.isEmpty() ? volume :
                                                        redroText("Audio service unavailable.", "خدمة الصوت غير متاحة."));
                                                });
                                        });
                                });
                        });
                });
        };
        const auto runAndRefresh = [this, refresh](const QString &program, const QStringList &args) {
            runRedroCommand(this, program, args, [refresh](const QString &, bool) { refresh(); });
        };
        connect(outputs, qOverload<int>(&QComboBox::activated), this, [outputs, runAndRefresh](int) {
            const QString name = outputs->currentData().toString();
            if (!name.isEmpty()) runAndRefresh("pactl", {"set-default-sink", name});
        });
        connect(inputs, qOverload<int>(&QComboBox::activated), this, [inputs, runAndRefresh](int) {
            const QString name = inputs->currentData().toString();
            if (!name.isEmpty()) runAndRefresh("pactl", {"set-default-source", name});
        });
        connect(volumeDown, &QPushButton::clicked, this, [runAndRefresh] {
            runAndRefresh("wpctl", {"set-volume", "@DEFAULT_AUDIO_SINK@", "5%-"});
        });
        connect(volumeUp, &QPushButton::clicked, this, [runAndRefresh] {
            runAndRefresh("wpctl", {"set-volume", "@DEFAULT_AUDIO_SINK@", "5%+"});
        });
        connect(muteOutput, &QPushButton::clicked, this, [runAndRefresh] {
            runAndRefresh("wpctl", {"set-mute", "@DEFAULT_AUDIO_SINK@", "toggle"});
        });
        connect(muteInput, &QPushButton::clicked, this, [runAndRefresh] {
            runAndRefresh("wpctl", {"set-mute", "@DEFAULT_AUDIO_SOURCE@", "toggle"});
        });
        refresh();
        contentLayout->addStretch();
    }

    void showSystemUpdates() {
        clearContent();
        const quint64 generation = contentGeneration;
        addSectionTitle(
            redroText("System updates", "تحديث النظام"),
            redroText("Check each software source separately. A clean result from one source never means every source is up to date.", "افحص كل مصدر برامج بشكل مستقل. عدم وجود تحديثات في مصدر واحد لا يعني أن جميع مصادر النظام محدّثة.")
        );

        auto addSource = [this, generation](const QString &title, const QString &description, const QString &checkProgram,
                                const QStringList &checkArgs, const QString &updateProgram,
                                const QStringList &updateArgs, bool supported) {
            auto *card = new QFrame(content);
            card->setObjectName("metric");
            auto *layout = new QVBoxLayout(card);
            auto *heading = new QLabel(title, card);
            heading->setStyleSheet("font-size:15px;font-weight:800;");
            auto *detail = new QLabel(description, card);
            detail->setWordWrap(true);
            auto *status = new QLabel(redroText("Not checked yet.", "لم يتم الفحص بعد."), card);
            status->setWordWrap(true);
            auto *buttons = new QHBoxLayout();
            auto *check = new QPushButton(redroText("Check", "افحص"), card);
            auto *update = new QPushButton(redroText("Update", "تحديث"), card);
            update->setEnabled(false);
            check->setEnabled(supported);
            update->setVisible(supported && !updateProgram.isEmpty());
            buttons->addWidget(check);
            buttons->addWidget(update);
            layout->addWidget(heading);
            layout->addWidget(detail);
            layout->addWidget(status);
            layout->addLayout(buttons);
            contentLayout->addWidget(card);

            if (!supported) {
                status->setText(redroText("Not installed or not configured. This source is not included in the system-wide update result.", "غير مثبت أو غير مهيأ. لن يُحتسب هذا المصدر ضمن نتيجة تحديث النظام."));
            }

            QObject::connect(check, &QPushButton::clicked, this,
                [this, status, check, update, checkProgram, checkArgs, updateProgram, updateArgs, generation] {
                    check->setEnabled(false);
                    update->setEnabled(false);
                    status->setText(redroText("Checking this source…", "جارٍ فحص هذا المصدر…"));
                    runRedroCommand(this, checkProgram, checkArgs,
                        [this, status, check, update, updateProgram, updateArgs, generation](const QString &output, bool success) {
                            if (generation != contentGeneration) return;
                            check->setEnabled(true);
                            if (!success) {
                                status->setText(redroText("Check failed. This source is not verified as up to date.", "فشل الفحص. لا يمكن اعتبار هذا المصدر محدّثاً أو آمناً."));
                                return;
                            }
                            const QString result = output.trimmed();
                            const bool hasUpdates = !result.isEmpty();
                            status->setText(hasUpdates
                                ? redroText("Updates reported by this source:\\n%1", "تحديثات أبلغ عنها هذا المصدر:\\n%1").arg(result)
                                : redroText("No updates were reported by this source. This does not cover other sources.", "لم يبلغ هذا المصدر عن تحديثات. هذه النتيجة لا تشمل بقية المصادر."));
                            update->setEnabled(hasUpdates && !updateProgram.isEmpty());
                        });
                });

            QObject::connect(update, &QPushButton::clicked, this,
                [this, status, updateProgram, updateArgs, generation] {
                    if (generation != contentGeneration) return;
                    const QString terminal = QStandardPaths::findExecutable("xfce4-terminal");
                    const QString command = updateProgram + (updateArgs.isEmpty() ? QString() : " " + updateArgs.join(" "));
                    if (terminal.isEmpty() || !QProcess::startDetached(terminal, {"--hold", "--command", command})) {
                        status->setText(redroText("Could not open the update terminal.", "تعذّر فتح نافذة التحديث."));
                        return;
                    }
                    status->setText(redroText("Review the package transaction in the terminal. The source must confirm completion.", "راجع تفاصيل التحديث في الطرفية وتأكد من اكتمال العملية."));
                });
        };

        auto *notice = new QFrame(content);
        notice->setObjectName("metric");
        auto *noticeLayout = new QVBoxLayout(notice);
        auto *noticeText = new QLabel(
            redroText("Security rule: a failed, unavailable or unchecked source is UNKNOWN, not UP TO DATE. Redro's own signed package repository is not published yet, so Redro component updates are not currently delivered through pacman.", "قاعدة أمنية: المصدر الذي فشل فحصه أو لم يُفحص حالته مجهولة، وليس محدّثاً. لم يُنشر مستودع Redro مستقل وموقّع بعد، لذلك لا تصل تحديثات مكونات Redro حالياً عبر pacman."),
            notice);
        noticeText->setWordWrap(true);
        noticeLayout->addWidget(noticeText);
        contentLayout->addWidget(notice);

        const bool hasArch = !QStandardPaths::findExecutable("checkupdates").isEmpty();
        addSource(
            redroText("Arch Linux packages", "حزم Arch Linux"),
            redroText("Official signed pacman repositories. Includes the base system and packages installed from these repositories.", "مستودعات pacman الرسمية الموقّعة. تشمل النظام والحزم المثبتة منها."),
            "checkupdates", {}, "pkexec", {"pacman", "-Syu"}, hasArch);

        const bool hasFlatpak = !QStandardPaths::findExecutable("flatpak").isEmpty();
        addSource(
            "Flatpak / Flathub",
            redroText("Independent applications and runtimes installed through Flatpak. Only configured remotes can be checked.", "تطبيقات وبيئات تشغيل مستقلة عبر Flatpak. يمكن فحص المستودعات المضافة فقط."),
            "flatpak", {"remote-ls", "--updates"}, "flatpak", {"update"}, hasFlatpak);

        if (hasFlatpak) {
            auto *flatpakCard = new QFrame(content);
            flatpakCard->setObjectName("metric");
            auto *flatpakLayout = new QVBoxLayout(flatpakCard);
            auto *flatpakInfo = new QLabel(
                redroText("Enable the official Flathub remote to browse and install thousands of Linux desktop applications. This is a separate source from Arch packages.", "فعّل مستودع Flathub الرسمي لاستعراض وتثبيت آلاف تطبيقات لينكس. هذا مصدر مستقل عن حزم Arch."),
                flatpakCard);
            flatpakInfo->setWordWrap(true);
            auto *enableFlathub = new QPushButton(redroText("Enable Flathub", "تفعيل Flathub"), flatpakCard);
            auto *openFlathub = new QPushButton(redroText("Browse Flathub", "استعراض Flathub"), flatpakCard);
            flatpakLayout->addWidget(flatpakInfo);
            flatpakLayout->addWidget(enableFlathub);
            flatpakLayout->addWidget(openFlathub);
            contentLayout->addWidget(flatpakCard);
            QObject::connect(enableFlathub, &QPushButton::clicked, this, [this, flatpakInfo, generation] {
                if (generation != contentGeneration) return;
                const QString terminal = QStandardPaths::findExecutable("xfce4-terminal");
                const QString command = "pkexec flatpak remote-add --if-not-exists --system flathub https://dl.flathub.org/repo/flathub.flatpakrepo";
                if (terminal.isEmpty() || !QProcess::startDetached(terminal, {"--hold", "--command", command})) {
                    flatpakInfo->setText(redroText("Could not open the Flathub setup terminal.", "تعذّر فتح نافذة إعداد Flathub."));
                    return;
                }
                flatpakInfo->setText(redroText("Review the Flathub source setup in the terminal and confirm the system authorization.", "راجع إعداد مصدر Flathub في الطرفية وأكّد صلاحيات النظام."));
            });
            QObject::connect(openFlathub, &QPushButton::clicked, this, [] {
                QDesktopServices::openUrl(QUrl("https://flathub.org/apps"));
            });
        }

        const bool hasSnap = !QStandardPaths::findExecutable("snap").isEmpty();
        addSource(
            "Snap",
            redroText("Optional Snap packages. Snap support requires snapd to be installed and its service configured.", "حزم Snap اختيارية. يتطلب دعمها تثبيت snapd وتهيئة خدمته."),
            "snap", {"refresh", "--list"}, "snap", {"refresh"}, hasSnap);

        const QString aurHelper = !QStandardPaths::findExecutable("paru").isEmpty() ? "paru" :
                                  (!QStandardPaths::findExecutable("yay").isEmpty() ? "yay" : QString());
        addSource(
            "AUR",
            redroText("Community build recipes are not official signed binary packages. Review PKGBUILDs and build scripts before upgrading; do not treat AUR as a trusted system repository.", "وصفات بناء مجتمعية وليست حزمًا ثنائية رسمية موقّعة. راجع PKGBUILD وسكربتات البناء قبل التحديث، ولا تعامل AUR كمستودع نظام موثوق."),
            aurHelper, aurHelper.isEmpty() ? QStringList() : QStringList{"-Qua"}, aurHelper, {"-Sua"}, !aurHelper.isEmpty());

        addSource(
            "AppImage",
            redroText("Portable AppImages do not have one shared update service. Update each image through its publisher or a verified updater embedded by that publisher.", "ملفات AppImage المحمولة لا تملك خدمة تحديث موحدة. حدّث كل ملف من ناشره أو عبر أداة تحديث موثوقة يوفرها الناشر."),
            QString(), {}, QString(), {}, false);

        auto *redroCard = new QFrame(content);
        redroCard->setObjectName("metric");
        auto *redroLayout = new QVBoxLayout(redroCard);
        auto *redroTitle = new QLabel(redroText("Redro OS components", "مكونات Redro OS"), redroCard);
        redroTitle->setStyleSheet("font-size:15px;font-weight:800;");
        auto *redroStatus = new QLabel(redroText("GitHub source is available, but a signed binary update channel is not configured. Do not interpret the Arch result as a Redro release check.", "الشيفرة متاحة على GitHub، لكن قناة تحديث ثنائية موقّعة غير مهيأة. لا تعتبر نتيجة Arch فحصاً لإصدارات Redro."), redroCard);
        redroStatus->setWordWrap(true);
        auto *repositoryButton = new QPushButton(redroText("Open Redro GitHub repository", "فتح مستودع Redro على GitHub"), redroCard);
        redroLayout->addWidget(redroTitle);
        redroLayout->addWidget(redroStatus);
        redroLayout->addWidget(repositoryButton);
        contentLayout->addWidget(redroCard);
        QObject::connect(repositoryButton, &QPushButton::clicked, this, [] {
            QDesktopServices::openUrl(QUrl("https://github.com/mhamedshasho/Redro-OS"));
        });
        contentLayout->addStretch();
    }

    void showSystem() {
        clearContent();
        addSectionTitle(redroText("System", "النظام"), redroText("Hardware, operating system and resource information.", "معلومات العتاد ونظام التشغيل وموارد الجهاز."));
        QStorageInfo root(QDir::rootPath());
        addMetric(redroText("Operating system", "نظام التشغيل"), QSysInfo::prettyProductName().isEmpty() ? "Linux" : QSysInfo::prettyProductName());
        addMetric(redroText("Kernel", "النواة"), QSysInfo::kernelVersion());
        addMetric(redroText("Architecture", "المعمارية"), QSysInfo::currentCpuArchitecture());
        addMetric(redroText("Processor", "المعالج"), readCpuModel());
        addMetric(redroText("Memory", "الذاكرة"), readMemorySummary());
        addMetric(redroText("Root filesystem", "قسم النظام"), root.isValid()
            ? QString::number(root.bytesTotal() / (1024 * 1024 * 1024)) + " GB total · " +
              QString::number(root.bytesAvailable() / (1024 * 1024 * 1024)) + " GB free"
            : redroText("Unavailable", "غير متاح"));
        addMetric(redroText("Uptime", "مدة التشغيل"), readSystemUptime());
        addMetric(redroText("Battery", "البطارية"), readBatterySummary());
        contentLayout->addStretch();
    }

    void showAbout() {
        clearContent();
        addSectionTitle(redroText("About Redro OS", "حول Redro OS"), redroText("A community-driven Arch Linux desktop built around XFCE and Redro's native tools.", "توزيعة سطح مكتب مبنية على Arch Linux وXFCE، وتضم أدوات Redro الأصلية."));
        auto *card = new QFrame(content);
        card->setObjectName("metric");
        auto *box = new QVBoxLayout(card);
        auto *brand = new QLabel("REDRO OS", card);
        brand->setStyleSheet("font-size:28px;font-weight:900;color:#d52d3b;letter-spacing:2px;");
        auto *summary = new QLabel(redroText("Redro combines XFCE, Nemo, Papirus icons and a native Qt 6 Control Center. Its modular core is designed for desktop, hardware and industrial integrations.", "يجمع Redro بين XFCE وNemo وأيقونات Papirus ومركز تحكم أصلي مبني بـ Qt 6. صُممت نواته المعيارية لدعم سطح المكتب والعتاد والتكاملات الصناعية."), card);
        summary->setWordWrap(true);
        auto *details = new QLabel(redroText("Desktop: XFCE\nFile manager: Nemo\nControl Center: Qt 6\nBase: Arch Linux", "سطح المكتب: XFCE\nمدير الملفات: Nemo\nمركز التحكم: Qt 6\nالأساس: Arch Linux"), card);
        details->setWordWrap(true);
        box->addWidget(brand);
        box->addWidget(summary);
        box->addWidget(details);
        contentLayout->addWidget(card);
        contentLayout->addStretch();
    }

    QString applicationCategory(const RedroAppInfo *app) const {
        const QString haystack = (QString::fromUtf8(app->desktop_id) + " " +
            QString::fromUtf8(app->name) + " " +
            (app->description ? QString::fromUtf8(app->description) : QString())).toLower();
        const QList<QPair<QString, QStringList>> rules = {
            {"Internet", {"browser", "firefox", "chrom", "web", "mail", "telegram", "discord", "network", "internet"}},
            {"Office", {"office", "writer", "calc", "spreadsheet", "document", "libreoffice", "pdf", "calendar"}},
            {"Graphics", {"graphics", "image", "photo", "paint", "draw", "gimp", "inkscape", "krita", "camera", "screenshot"}},
            {"Multimedia", {"audio", "video", "music", "media", "vlc", "player", "sound", "obs", "record"}},
            {"Development", {"code", "ide", "developer", "development", "git", "terminal", "qt", "editor", "programming"}},
            {"Games", {"game", "steam", "lutris", "minecraft", "play", "chess", "mines", "aisleriot", "solitaire", "supertuxkart"}},
            {"Windows compatibility", {"wine", "bottles", "windows application", "windows program"}},
            {"Education", {"education", "learning", "school", "study", "science", "dictionary"}},
            {"System", {"system", "settings", "disk", "partition", "monitor", "manager", "package", "hardware", "file manager"}},
            {"Utilities", {"utility", "calculator", "archive", "compress", "clipboard", "text editor", "notes"}}
        };
        for (const auto &rule : rules) {
            for (const QString &keyword : rule.second) {
                if (haystack.contains(keyword)) return rule.first;
            }
        }
        return "Other";
    }

    void showApplications() {
        clearContent();
        if (applications) g_ptr_array_unref(applications);
        applications = redro_app_catalog_list();

        QSettings settings("Redro", "ControlCenter");
        auto favorites = QSharedPointer<QStringList>::create(settings.value("favoriteApplications").toStringList());

        addSectionTitle(redroText("Applications", "التطبيقات"), redroText("Browse installed software, organize it by category and keep your daily apps close.", "استعرض البرامج المثبتة ونظّمها حسب التصنيف وأضف تطبيقاتك اليومية إلى المفضلة."));
        auto *toolbar = new QFrame(content);
        toolbar->setObjectName("metric");
        auto *toolbarLayout = new QVBoxLayout(toolbar);
        auto *search = new QLineEdit(toolbar);
        search->setPlaceholderText(redroText("Search installed applications", "ابحث في التطبيقات المثبتة"));
        auto *filters = new QHBoxLayout();
        auto *category = new QComboBox(toolbar);
        const QStringList categoryKeys = {"All categories", "Favorites", "Internet", "Office", "Graphics", "Multimedia", "Development", "Games", "Windows compatibility", "Education", "System", "Utilities", "Other"};
        for (const QString &key : categoryKeys) category->addItem(redroCategoryText(key), key);
        auto *favoriteOnly = new QCheckBox(redroText("Favorites only", "المفضلة فقط"), toolbar);
        filters->addWidget(category, 1);
        filters->addWidget(favoriteOnly);
        toolbarLayout->addWidget(search);
        toolbarLayout->addLayout(filters);
        contentLayout->addWidget(toolbar);

        auto *list = new QListWidget(content);
        list->setSpacing(5);
        list->setSelectionMode(QAbstractItemView::SingleSelection);
        list->setMinimumHeight(260);
        contentLayout->addWidget(list, 1);

        auto *details = new QFrame(content);
        details->setObjectName("metric");
        auto *detailsLayout = new QVBoxLayout(details);
        auto *selectedName = new QLabel(redroText("Select an application", "اختر تطبيقاً"), details);
        selectedName->setStyleSheet("font-size:18px;font-weight:800;");
        auto *selectedDescription = new QLabel(redroText("Application details will appear here.", "ستظهر تفاصيل التطبيق هنا."), details);
        selectedDescription->setWordWrap(true);
        selectedDescription->setStyleSheet("color:#92929b;");
        auto *actions = new QHBoxLayout();
        auto *launch = new QPushButton(redroText("Launch", "تشغيل"), details);
        auto *favorite = new QPushButton(redroText("☆ Add to favorites", "☆ إضافة إلى المفضلة"), details);
        launch->setMinimumHeight(42);
        favorite->setMinimumHeight(42);
        actions->addWidget(launch, 1);
        actions->addWidget(favorite, 1);
        detailsLayout->addWidget(selectedName);
        detailsLayout->addWidget(selectedDescription);
        detailsLayout->addLayout(actions);
        contentLayout->addWidget(details);

        const auto selectedDesktopId = [list]() {
            const auto *item = list->currentItem();
            return item ? item->data(Qt::UserRole).toString() : QString();
        };
        const auto updateDetails = [this, list, selectedName, selectedDescription,
                                    favorite, launch, favorites]() {
            const QString desktopId = list->currentItem()
                ? list->currentItem()->data(Qt::UserRole).toString() : QString();
            if (desktopId.isEmpty() || !applications) {
                selectedName->setText(redroText("Select an application", "اختر تطبيقاً"));
                selectedDescription->setText(redroText("Application details will appear here.", "ستظهر تفاصيل التطبيق هنا."));
                favorite->setEnabled(false);
                launch->setEnabled(false);
                return;
            }
            for (guint i = 0; i < applications->len; ++i) {
                auto *app = static_cast<RedroAppInfo *>(g_ptr_array_index(applications, i));
                if (QString::fromUtf8(app->desktop_id) != desktopId) continue;
                selectedName->setText(QString::fromUtf8(app->name));
                const QString description = app->description
                    ? QString::fromUtf8(app->description) : QString(redroText("Installed application", "تطبيق مثبت"));
                selectedDescription->setText(redroCategoryText(applicationCategory(app)) + "  ·  " + description);
                const bool isFavorite = favorites->contains(desktopId);
                favorite->setText(isFavorite ? redroText("★ Remove favorite", "★ إزالة من المفضلة") : redroText("☆ Add to favorites", "☆ إضافة إلى المفضلة"));
                favorite->setEnabled(true);
                launch->setEnabled(true);
                return;
            }
        };
        const auto populate = [this, list, search, category, favoriteOnly,
                               favorites, updateDetails](const QString &) {
            list->clear();
            if (!applications) return;
            const QString query = search->text().trimmed();
            const QString selectedCategory = category->currentData().toString();
            const bool onlyFavorites = favoriteOnly->isChecked() || selectedCategory == "Favorites";
            for (guint i = 0; i < applications->len; ++i) {
                auto *app = static_cast<RedroAppInfo *>(g_ptr_array_index(applications, i));
                const QString name = QString::fromUtf8(app->name);
                const QString description = app->description
                    ? QString::fromUtf8(app->description) : QString();
                const QString desktopId = QString::fromUtf8(app->desktop_id);
                const QString appCategory = applicationCategory(app);
                if (!query.isEmpty() &&
                    !name.contains(query, Qt::CaseInsensitive) &&
                    !description.contains(query, Qt::CaseInsensitive) &&
                    !desktopId.contains(query, Qt::CaseInsensitive)) continue;
                if (selectedCategory != "All categories" && selectedCategory != "Favorites" &&
                    appCategory != selectedCategory) continue;
                if (onlyFavorites && !favorites->contains(desktopId)) continue;
                auto *row = new QListWidgetItem(
                    (favorites->contains(desktopId) ? "★  " : "") + name +
                    "    ·    " + redroCategoryText(appCategory), list);
                if (app->icon != nullptr && app->icon[0] != '\0')
                    row->setIcon(QIcon::fromTheme(QString::fromUtf8(app->icon)));
                row->setData(Qt::UserRole, desktopId);
                row->setToolTip(description);
            }
            if (list->count() == 0) {
                auto *empty = new QListWidgetItem(redroText("No applications match these filters", "لا توجد تطبيقات تطابق عوامل التصفية"), list);
                empty->setFlags(Qt::NoItemFlags);
            }
            updateDetails();
        };
        connect(search, &QLineEdit::textChanged, this, [populate](const QString &value) { populate(value); });
        connect(category, qOverload<int>(&QComboBox::currentIndexChanged), this,
                [populate](int) { populate({}); });
        connect(favoriteOnly, &QCheckBox::toggled, this,
                [populate](bool) { populate({}); });
        connect(list, &QListWidget::currentItemChanged, this,
                [updateDetails](QListWidgetItem *, QListWidgetItem *) { updateDetails(); });
        connect(favorite, &QPushButton::clicked, this, [this, selectedDesktopId, favorites, populate] {
            const QString desktopId = selectedDesktopId();
            if (desktopId.isEmpty()) return;
            if (favorites->contains(desktopId)) favorites->removeAll(desktopId);
            else favorites->append(desktopId);
            favorites->removeDuplicates();
            QSettings("Redro", "ControlCenter").setValue("favoriteApplications", *favorites);
            populate({});
        });
        connect(launch, &QPushButton::clicked, this, [this, selectedDesktopId] {
            const QString desktopId = selectedDesktopId();
            if (desktopId.isEmpty()) return;
            const QByteArray id = desktopId.toUtf8();
            GError *error = nullptr;
            if (!redro_app_catalog_launch(id.constData(), &error)) {
                QMessageBox::warning(this, "Redro OS",
                    error ? QString::fromUtf8(error->message) : redroText("Unable to launch application", "تعذر تشغيل التطبيق"));
                if (error) g_error_free(error);
            }
        });
        connect(list, &QListWidget::itemDoubleClicked, launch, &QPushButton::click);
        populate({});
        if (list->count() > 0) list->setCurrentRow(0);
    }
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    app.setApplicationName("Redro OS");
    QSettings languageSettings("Redro", "ControlCenter");
    const QString interfaceLanguage = languageSettings.value("language", "ar").toString();
    QApplication::setLayoutDirection(interfaceLanguage == "ar" ? Qt::RightToLeft : Qt::LeftToRight);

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
