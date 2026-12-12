#include <QApplication>
#include <QButtonGroup>
#include <QDateTime>
#include <QDir>
#include <QFrame>
#include <QGridLayout>
#include <QGuiApplication>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QMenu>
#include <QProcess>
#include <QPushButton>
#include <QScreen>
#include <QScrollArea>
#include <QSettings>
#include <QSizePolicy>
#include <QShowEvent>
#include <QStandardPaths>
#include <QToolButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <algorithm>

#include "app_catalog.h"

class RedroStart final : public QWidget {
public:
    RedroStart() : QWidget(nullptr, Qt::Popup | Qt::FramelessWindowHint) {
        setObjectName("redroStart");
        setWindowTitle("Redro Start");
        setMinimumSize(720, 520);
        setMaximumSize(980, 720);
        setAttribute(Qt::WA_DeleteOnClose, false);
        setFocusPolicy(Qt::StrongFocus);

        const QString language = qEnvironmentVariable("LANG").toLower();
        if (language.startsWith("ar")) setLayoutDirection(Qt::RightToLeft);

        auto *outer = new QVBoxLayout(this);
        outer->setContentsMargins(0, 0, 0, 0);
        outer->setSpacing(0);

        auto *header = new QFrame(this);
        header->setObjectName("header");
        auto *headerLayout = new QHBoxLayout(header);
        headerLayout->setContentsMargins(22, 16, 22, 12);

        auto *brand = new QLabel("REDRO", header);
        brand->setObjectName("brand");
        auto *edition = new QLabel("START", header);
        edition->setObjectName("edition");
        auto *closeButton = new QPushButton(QString::fromUtf8("×"), header);
        closeButton->setObjectName("closeButton");
        closeButton->setFixedSize(34, 34);
        connect(closeButton, &QPushButton::clicked, this, &QWidget::hide);

        headerLayout->addWidget(brand);
        headerLayout->addWidget(edition);
        headerLayout->addStretch();
        headerLayout->addWidget(closeButton);
        outer->addWidget(header);

        auto *body = new QWidget(this);
        auto *bodyLayout = new QHBoxLayout(body);
        bodyLayout->setContentsMargins(14, 8, 14, 14);
        bodyLayout->setSpacing(12);

        auto *sidebar = new QFrame(body);
        sidebar->setObjectName("sidebar");
        sidebar->setFixedWidth(190);
        auto *sideLayout = new QVBoxLayout(sidebar);
        sideLayout->setContentsMargins(10, 12, 10, 12);
        sideLayout->setSpacing(7);

        auto *user = new QLabel(qEnvironmentVariable("USER", "Redro User"), sidebar);
        user->setObjectName("user");
        user->setWordWrap(true);
        sideLayout->addWidget(user);

        navigationGroup_ = new QButtonGroup(this);
        navigationGroup_->setExclusive(true);
        addNavigation(sideLayout, text("All apps", "كل التطبيقات"), "");
        addNavigation(sideLayout, text("Internet", "الإنترنت"), "internet");
        addNavigation(sideLayout, text("Office", "المكتب"), "office");
        addNavigation(sideLayout, text("Graphics", "التصميم"), "graphics");
        addNavigation(sideLayout, text("Multimedia", "الوسائط"), "media");
        addNavigation(sideLayout, text("System", "النظام"), "system");
        sideLayout->addStretch();

        auto *controlCenter = new QPushButton(text("Redro Control Center", "مركز تحكم Redro"), sidebar);
        controlCenter->setObjectName("sideAction");
        connect(controlCenter, &QPushButton::clicked, this, [] {
            launchProgram("redro-shell");
        });
        sideLayout->addWidget(controlCenter);

        auto *powerRow = new QHBoxLayout();
        auto *lockButton = new QPushButton(text("Lock", "قفل"), sidebar);
        auto *restartButton = new QPushButton(text("Restart", "إعادة التشغيل"), sidebar);
        auto *powerButton = new QPushButton(text("Shut down", "إيقاف التشغيل"), sidebar);
        lockButton->setObjectName("powerButton");
        restartButton->setObjectName("powerButton");
        powerButton->setObjectName("powerButton");
        connect(lockButton, &QPushButton::clicked, this, [] {
            launchProgram("loginctl", {"lock-session"});
        });
        connect(restartButton, &QPushButton::clicked, this, [this] {
            if (QMessageBox::question(this, "Redro OS", text("Restart this computer?", "هل تريد إعادة تشغيل الحاسوب؟"),
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes)
                launchProgram("systemctl", {"reboot"});
        });
        connect(powerButton, &QPushButton::clicked, this, [this] {
            if (QMessageBox::question(this, "Redro OS", text("Shut down this computer?", "هل تريد إيقاف تشغيل الحاسوب؟"),
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes)
                launchProgram("systemctl", {"poweroff"});
        });
        powerRow->addWidget(lockButton);
        powerRow->addWidget(restartButton);
        powerRow->addWidget(powerButton);
        sideLayout->addLayout(powerRow);

        auto *content = new QWidget(body);
        auto *contentLayout = new QVBoxLayout(content);
        contentLayout->setContentsMargins(4, 8, 4, 4);
        contentLayout->setSpacing(10);

        auto *searchTitle = new QLabel(text("Find apps and settings", "ابحث عن التطبيقات والإعدادات"), content);
        searchTitle->setObjectName("sectionTitle");
        contentLayout->addWidget(searchTitle);

        search_ = new QLineEdit(content);
        search_->setObjectName("search");
        search_->setPlaceholderText(text("Type to search...", "اكتب للبحث..."));
        search_->setClearButtonEnabled(true);
        contentLayout->addWidget(search_);

        auto *pinnedTitle = new QLabel(text("Pinned", "المثبتة"), content);
        pinnedTitle->setObjectName("sectionTitle");
        contentLayout->addWidget(pinnedTitle);

        pinnedLayout_ = new QGridLayout();
        pinnedLayout_->setContentsMargins(0, 0, 0, 0);
        pinnedLayout_->setHorizontalSpacing(8);
        pinnedLayout_->setVerticalSpacing(8);
        auto *pinnedFrame = new QWidget(content);
        pinnedFrame->setLayout(pinnedLayout_);
        contentLayout->addWidget(pinnedFrame);

        auto *allTitle = new QLabel(text("All applications", "كل التطبيقات"), content);
        allTitle->setObjectName("sectionTitle");
        contentLayout->addWidget(allTitle);

        auto *scroll = new QScrollArea(content);
        scroll->setObjectName("appScroll");
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto *appContainer = new QWidget(scroll);
        appsLayout_ = new QGridLayout(appContainer);
        appsLayout_->setContentsMargins(4, 4, 4, 4);
        appsLayout_->setHorizontalSpacing(8);
        appsLayout_->setVerticalSpacing(8);
        scroll->setWidget(appContainer);
        contentLayout->addWidget(scroll, 1);

        bodyLayout->addWidget(sidebar);
        bodyLayout->addWidget(content, 1);
        outer->addWidget(body, 1);

        applications_ = redro_app_catalog_list();
        buildPinned();
        renderApps();
        connect(search_, &QLineEdit::textChanged, this, [this] {
            if (!search_->text().trimmed().isEmpty()) {
                category_.clear();
                for (auto *button : navigationGroup_->buttons()) {
                    if (button->property("category").toString().isEmpty()) {
                        button->setChecked(true);
                        break;
                    }
                }
            }
            renderApps();
        });

        QSettings settings("Redro", "ControlCenter");
        applyStyle(settings.value("appearance", "dark").toString() != "light");
        positionAtPanel();
    }

    ~RedroStart() override {
        if (applications_) g_ptr_array_unref(applications_);
    }

protected:
    void showEvent(QShowEvent *event) override {
        QWidget::showEvent(event);
        search_->setFocus();
    }

private:
    GPtrArray *applications_ = nullptr;
    QLineEdit *search_ = nullptr;
    QGridLayout *appsLayout_ = nullptr;
    QGridLayout *pinnedLayout_ = nullptr;
    QString category_;
    QButtonGroup *navigationGroup_ = nullptr;

    static QString text(const QString &english, const QString &arabic) {
        const QString locale = qEnvironmentVariable("LANG").toLower();
        return locale.startsWith("ar") ? arabic : english;
    }

    static bool launchProgram(const QString &program, const QStringList &arguments = {}) {
        const QString executable = QStandardPaths::findExecutable(program);
        return !executable.isEmpty() && QProcess::startDetached(executable, arguments);
    }

    static QString appText(const RedroAppInfo *app) {
        return (QString::fromUtf8(app->name) + " " +
            QString::fromUtf8(app->desktop_id)).toCaseFolded();
    }

    static bool matchesCategory(const RedroAppInfo *app, const QString &category) {
        if (category.isEmpty()) return true;
        const QString text = appText(app);
        if (category == "internet")
            return text.contains("firefox") || text.contains("browser") ||
                text.contains("thunderbird") || text.contains("network");
        if (category == "office")
            return text.contains("libreoffice") || text.contains("writer") ||
                text.contains("calc") || text.contains("impress") ||
                text.contains("document") || text.contains("evince");
        if (category == "graphics")
            return text.contains("gimp") || text.contains("krita") ||
                text.contains("inkscape") || text.contains("image") ||
                text.contains("photo");
        if (category == "media")
            return text.contains("vlc") || text.contains("mpv") ||
                text.contains("music") || text.contains("video") ||
                text.contains("audio");
        if (category == "system")
            return text.contains("system") || text.contains("settings") ||
                text.contains("terminal") || text.contains("dolphin") ||
                text.contains("konsole") || text.contains("redro");
        return true;
    }

    void addNavigation(QVBoxLayout *layout, const QString &label, const QString &category) {
        auto *button = new QPushButton(label, this);
        button->setObjectName("navButton");
        button->setProperty("category", category);
        button->setCheckable(true);
        button->setChecked(category.isEmpty());
        button->setMinimumHeight(40);
        button->setIcon(QIcon::fromTheme(category.isEmpty() ? "applications-all" :
            category == "internet" ? "applications-internet" :
            category == "office" ? "applications-office" :
            category == "graphics" ? "applications-graphics" :
            category == "media" ? "applications-multimedia" : "preferences-system"));
        button->setIconSize(QSize(18, 18));
        navigationGroup_->addButton(button);
        connect(button, &QPushButton::clicked, this, [this, category] {
            category_ = category;
            renderApps();
        });
        layout->addWidget(button);
    }

    void clearGrid(QGridLayout *layout) {
        while (auto *item = layout->takeAt(0)) {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
    }

    QToolButton *makeAppButton(const RedroAppInfo *app, bool pinned) {
        auto *button = new QToolButton(this);
        button->setObjectName(pinned ? "pinnedApp" : "appButton");
        button->setContextMenuPolicy(Qt::CustomContextMenu);
        button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        button->setIcon(QIcon::fromTheme(QString::fromUtf8(app->icon ? app->icon : "")));
        if (button->icon().isNull()) button->setIcon(QIcon::fromTheme("application-x-executable"));
        button->setIconSize(pinned ? QSize(30, 30) : QSize(25, 25));
        button->setText(QString::fromUtf8(app->name));
        button->setToolTip(QString::fromUtf8(app->name));
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        button->setMinimumHeight(pinned ? 74 : 66);
        const QString id = QString::fromUtf8(app->desktop_id);
        connect(button, &QWidget::customContextMenuRequested, this, [this, button, id, pinned](const QPoint &position) {
            QMenu menu(button);
            QAction *pinAction = menu.addAction(pinned
                ? text("Remove from pinned", "إزالة من المثبتة")
                : text("Pin to Start", "تثبيت في ابدأ"));
            QAction *chosen = menu.exec(button->mapToGlobal(position));
            if (chosen != pinAction) return;
            QSettings settings("Redro", "Start");
            QStringList ids = settings.value("pinnedApps").toStringList();
            if (ids.isEmpty() && !settings.contains("pinnedApps")) {
                ids = {"firefox.desktop", "org.kde.dolphin.desktop",
                    "konsole.desktop", "redro.desktop", "systemsettings.desktop"};
            }
            if (pinned) ids.removeAll(id);
            else if (!ids.contains(id)) ids.append(id);
            settings.setValue("pinnedApps", ids);
            buildPinned();
        });
        connect(button, &QToolButton::clicked, this, [this, id] {
            GError *error = nullptr;
            if (!redro_app_catalog_launch(id.toUtf8().constData(), &error)) {
                const QString message = error ? QString::fromUtf8(error->message) :
                    QString("The application could not be started.");
                if (error) g_error_free(error);
                QMessageBox::warning(this, "Redro Start", message);
                return;
            }
            hide();
        });
        return button;
    }

    void buildPinned() {
        clearGrid(pinnedLayout_);
        QSettings settings("Redro", "Start");
        QStringList preferred = settings.value("pinnedApps").toStringList();
        if (preferred.isEmpty() && !settings.contains("pinnedApps")) {
            preferred = {"firefox.desktop", "org.kde.dolphin.desktop",
                "konsole.desktop", "redro.desktop", "systemsettings.desktop"};
        }
        int column = 0;
        int row = 0;
        for (const QString &wanted : preferred) {
            for (guint i = 0; applications_ && i < applications_->len; ++i) {
                auto *app = static_cast<RedroAppInfo *>(g_ptr_array_index(applications_, i));
                if (QString::fromUtf8(app->desktop_id) != wanted) continue;
                pinnedLayout_->addWidget(makeAppButton(app, true), row, column);
                if (++column == 3) {
                    column = 0;
                    ++row;
                }
                break;
            }
        }
        if (preferred.isEmpty() || (column == 0 && row == 0)) {
            auto *empty = new QLabel(text("Right-click an app and choose Pin to Start.",
                "انقر بزر الفأرة الأيمن على تطبيق واختر تثبيت في ابدأ."), this);
            empty->setObjectName("emptyState");
            pinnedLayout_->addWidget(empty, 0, 0, 1, 3);
        }
    }

    void renderApps() {
        clearGrid(appsLayout_);
        const QString query = search_ ? search_->text().trimmed().toCaseFolded() : QString();
        int row = 0;
        int column = 0;
        int shown = 0;
        for (guint i = 0; applications_ && i < applications_->len; ++i) {
            auto *app = static_cast<RedroAppInfo *>(g_ptr_array_index(applications_, i));
            if (!matchesCategory(app, category_)) continue;
            if (!query.isEmpty() && !appText(app).contains(query)) continue;
            appsLayout_->addWidget(makeAppButton(app, false), row, column);
            ++shown;
            if (++column == 3) {
                column = 0;
                ++row;
            }
        }
        if (shown == 0) {
            auto *empty = new QLabel(text("No matching applications", "لا توجد تطبيقات مطابقة"), this);
            empty->setObjectName("emptyState");
            appsLayout_->addWidget(empty, 0, 0, 1, 3);
        }
    }

    void positionAtPanel() {
        const QScreen *screen = QGuiApplication::primaryScreen();
        const QRect area = screen ? screen->availableGeometry() : QRect(0, 0, 1280, 720);
        const int width = std::clamp(area.width() - 24, 720, 940);
        const int height = std::clamp(area.height() - 100, 520, 640);
        resize(width, height);
        const int x = layoutDirection() == Qt::RightToLeft
            ? area.right() - width - 8 : area.left() + 8;
        const int y = area.bottom() - height - 8;
        move(std::max(area.left(), x), std::max(area.top(), y));
    }

    void applyStyle(bool dark) {
        if (dark) {
            setStyleSheet(
                "QWidget#redroStart { background:#171719; color:#f4f4f5; border:1px solid #4a252a; border-radius:12px; }"
                "#header { background:#202023; border-top-left-radius:12px; border-top-right-radius:12px; border-bottom:1px solid #38383e; }"
                "#brand { color:#ef3f4d; font-size:24px; font-weight:900; letter-spacing:3px; }"
                "#edition { color:#9999a2; font-size:10px; font-weight:800; padding-left:8px; }"
                "#closeButton { color:#eeeeef; background:transparent; border:0; font-size:23px; border-radius:6px; }"
                "#closeButton:hover { background:#8d202c; }"
                "#sidebar { background:#202023; border-radius:9px; }"
                "#user { color:#f4f4f5; font-size:15px; font-weight:700; padding:12px 8px; border-bottom:1px solid #38383e; }"
                "#navButton,#sideAction,#powerButton { color:#dedee2; background:transparent; border:0; border-radius:6px; padding:8px; text-align:left; }"
                "#navButton:hover,#sideAction:hover { color:white; background:#70232b; }"
                "#navButton:checked { color:white; background:#70232b; border-left:3px solid #ef3f4d; }"
                "#powerButton { background:#303036; font-size:11px; padding:7px 3px; }"
                "#powerButton:hover { background:#8d202c; }"
                "#sectionTitle { color:#ef5964; font-size:13px; font-weight:800; padding:3px 2px; }"
                "#search { color:#f4f4f5; background:#29292f; border:1px solid #414149; border-radius:7px; padding:11px; selection-background-color:#a92b37; }"
                "#search:focus { border:1px solid #ef3f4d; }"
                "#pinnedApp,#appButton { color:#eeeeef; background:transparent; border:1px solid transparent; border-radius:7px; padding:7px; }"
                "#pinnedApp:hover,#appButton:hover { background:#302327; border:1px solid #8e3039; }"
                "#appScroll { background:transparent; }"
                "#emptyState { color:#a1a1aa; padding:20px; }"
            );
        } else {
            setStyleSheet(
                "QWidget#redroStart { background:#f4f4f6; color:#202024; border:1px solid #d0c4c6; border-radius:12px; }"
                "#header { background:#ffffff; border-top-left-radius:12px; border-top-right-radius:12px; border-bottom:1px solid #dedee2; }"
                "#brand { color:#c92736; font-size:24px; font-weight:900; letter-spacing:3px; }"
                "#edition { color:#777780; font-size:10px; font-weight:800; padding-left:8px; }"
                "#closeButton { color:#202024; background:transparent; border:0; font-size:23px; border-radius:6px; }"
                "#closeButton:hover { color:white; background:#c92736; }"
                "#sidebar { background:#e9e9ed; border-radius:9px; }"
                "#user { color:#202024; font-size:15px; font-weight:700; padding:12px 8px; border-bottom:1px solid #d5d5da; }"
                "#navButton,#sideAction,#powerButton { color:#303038; background:transparent; border:0; border-radius:6px; padding:8px; text-align:left; }"
                "#navButton:hover,#sideAction:hover { color:#9d1724; background:#f2d8db; }"
                "#navButton:checked { color:#9d1724; background:#f2d8db; border-left:3px solid #c92736; }"
                "#powerButton { background:#dcdce1; font-size:11px; padding:7px 3px; }"
                "#powerButton:hover { color:white; background:#c92736; }"
                "#sectionTitle { color:#bd2634; font-size:13px; font-weight:800; padding:3px 2px; }"
                "#search { color:#202024; background:#ffffff; border:1px solid #d1d1d7; border-radius:7px; padding:11px; selection-background-color:#d94b57; }"
                "#search:focus { border:1px solid #c92736; }"
                "#pinnedApp,#appButton { color:#202024; background:transparent; border:1px solid transparent; border-radius:7px; padding:7px; }"
                "#pinnedApp:hover,#appButton:hover { background:#f6e5e7; border:1px solid #d77b83; }"
                "#appScroll { background:transparent; }"
                "#emptyState { color:#777780; padding:20px; }"
            );
        }
    }
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    app.setApplicationName("Redro Start");
    app.setOrganizationName("Redro");
    app.setWindowIcon(QIcon::fromTheme("redro-start-logo"));
    RedroStart launcher;
    launcher.show();
    return app.exec();
}
