#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QProcess>
#include <QSettings>
#include <QTimer>

class WelcomeWindow final : public QMainWindow {
public:
    explicit WelcomeWindow(bool force) {
        QSettings settings("Redro", "Welcome");
        if (!force && settings.value("completed", false).toBool()) {
            QTimer::singleShot(0, qApp, &QApplication::quit);
            return;
        }

        setWindowTitle("Welcome to Redro OS");
        setMinimumSize(380, 500);
        resize(820, 590);

        auto *root = new QWidget(this);
        auto *layout = new QVBoxLayout(root);
        layout->setContentsMargins(34, 30, 34, 28);
        layout->setSpacing(18);

        auto *brand = new QLabel("REDRO");
        brand->setObjectName("brand");
        auto *title = new QLabel("Welcome to Redro OS");
        title->setObjectName("title");
        auto *subtitle = new QLabel("A fresh Linux desktop, built around simplicity, control and freedom.");
        subtitle->setObjectName("subtitle");
        subtitle->setWordWrap(true);
        auto *intro = new QLabel("Your desktop is ready. Start with the essentials below, then make Redro your own.");
        intro->setWordWrap(true);
        intro->setObjectName("intro");

        layout->addWidget(brand);
        layout->addSpacing(12);
        layout->addWidget(title);
        layout->addWidget(subtitle);
        layout->addSpacing(8);
        layout->addWidget(intro);

        auto *actions = new QVBoxLayout();
        actions->setSpacing(10);
        addAction(actions, "Open Redro Control Center", "redro-shell");
        addAction(actions, "Open File Manager", "nemo");
        addAction(actions, "Display and resolution settings", "xfce4-display-settings");
        addAction(actions, "Network connections", "nm-connection-editor");
        layout->addLayout(actions);
        layout->addStretch();

        auto *bottom = new QHBoxLayout();
        auto *note = new QLabel("REDRO OS  •  Arch Linux  •  XFCE");
        note->setObjectName("note");
        auto *done = new QPushButton("Get started");
        done->setObjectName("primary");
        done->setMinimumHeight(46);
        connect(done, &QPushButton::clicked, this, [this] {
            QSettings settings("Redro", "Welcome");
            settings.setValue("completed", true);
            close();
        });
        bottom->addWidget(note);
        bottom->addStretch();
        bottom->addWidget(done);
        layout->addLayout(bottom);

        setCentralWidget(root);
        setStyleSheet(
            "QMainWindow,QWidget { background:#171719; color:#f4f4f5; }"
            "#brand { color:#ef3f4d; font-size:18px; font-weight:900; letter-spacing:5px; }"
            "#title { color:#ffffff; font-size:32px; font-weight:800; }"
            "#subtitle { color:#c7c7ce; font-size:16px; }"
            "#intro { color:#e4e4e7; font-size:15px; padding:12px 0; }"
            "#note { color:#92929b; font-size:12px; }"
            "QPushButton { background:#29292f; color:#f4f4f5; border:1px solid #414149; "
            "border-radius:10px; padding:12px 16px; text-align:left; font-size:14px; }"
            "QPushButton:hover { background:#3a2024; border-color:#ef3f4d; }"
            "QPushButton#primary { background:#d92f3d; border:0; font-weight:700; text-align:center; min-width:140px; }"
            "QPushButton#primary:hover { background:#ef3f4d; }"
        );
    }

private:
    void addAction(QVBoxLayout *layout, const QString &label, const QString &command) {
        auto *button = new QPushButton(label);
        button->setMinimumHeight(48);
        connect(button, &QPushButton::clicked, this, [command] {
            QProcess::startDetached(command, {});
        });
        layout->addWidget(button);
    }
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    app.setApplicationName("Redro Welcome");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    const bool force = app.arguments().contains("--show");
    WelcomeWindow window(force);
    if (window.centralWidget()) window.show();
    return app.exec();
}
