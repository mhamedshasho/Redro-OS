#include <QApplication>
#include <QLabel>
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
#include <QListWidgetItem>
#include <cstdlib>

#include "app_catalog.h"

class RedroWindow final : public QMainWindow {
public:
    RedroWindow() {
        setWindowTitle("Redro OS");
        resize(1100, 720);

        auto *root = new QWidget(this);
        auto *layout = new QHBoxLayout(root);
        auto *sidebar = new QWidget(root);
        sidebar->setObjectName("sidebar");
        sidebar->setFixedWidth(220);
        auto *sideLayout = new QVBoxLayout(sidebar);
        auto *brand = new QLabel("REDRO");
        brand->setObjectName("brand");
        sideLayout->addWidget(brand);

        auto *overviewButton = new QPushButton("Overview");
        auto *appsButton = new QPushButton("Applications");
        overviewButton->setObjectName("navButton");
        appsButton->setObjectName("navButton");
        sideLayout->addWidget(overviewButton);
        sideLayout->addWidget(appsButton);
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
        showOverview();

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
        addMetric("Root filesystem free", storage.isValid()
            ? QString::number(storage.bytesAvailable() / (1024 * 1024)) + " MB"
            : "Unavailable");
        const char *desktop = std::getenv("XDG_CURRENT_DESKTOP");
        addMetric("Desktop environment", desktop && *desktop ? QString::fromUtf8(desktop) : "XFCE (default)");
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
    window.show();
    const int result = app.exec();
    return result;
}
