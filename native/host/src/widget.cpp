#include <QApplication>
#include <QCalendarWidget>
#include <QCloseEvent>
#include <QDateTime>
#include <QFile>
#include <QFont>
#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QProgressBar>
#include <QScreen>
#include <QSettings>
#include <QStorageInfo>
#include <QTimer>
#include <QTimeZone>
#include <QVBoxLayout>
#include <QWidget>
#include <QMouseEvent>
#include <QSysInfo>
#include <QDir>
#include <QStringList>
#include <QRegularExpression>
#include <QSizePolicy>
#include <algorithm>

namespace {

QString modeName(const QString &mode) {
    if (mode == "calendar") return "calendar";
    if (mode == "system") return "system";
    return "clock";
}

class WidgetWindow final : public QWidget {
public:
    explicit WidgetWindow(const QString &mode, QWidget *parent = nullptr)
        : QWidget(parent), mode_(modeName(mode)) {
        setWindowTitle(QString("Redro %1 Widget").arg(mode_));
        setObjectName(QString("Redro%1Widget").arg(mode_.left(1).toUpper() + mode_.mid(1)));
        setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnBottomHint);
        setAttribute(Qt::WA_DeleteOnClose);
        setAttribute(Qt::WA_TranslucentBackground);
        setMinimumSize(mode_ == "system" ? QSize(310, 190) : QSize(270, 150));
        setStyleSheet(
            "QWidget#widgetRoot { background:#171719; color:#f4f4f5; "
            "border:1px solid #5a2028; border-radius:14px; }"
            "QLabel#accent { color:#ef3340; }"
            "QLabel#muted { color:#a1a1aa; }"
            "QProgressBar { border:1px solid #3b3b42; border-radius:5px; "
            "background:#25252b; height:10px; text-align:center; color:#f4f4f5; }"
            "QProgressBar::chunk { background:#ef3340; border-radius:4px; }"
            "QCalendarWidget QWidget { background:#171719; color:#f4f4f5; }"
            "QCalendarWidget QToolButton { color:#f4f4f5; background:#25252b; padding:5px; }"
            "QCalendarWidget QAbstractItemView { background:#202023; color:#f4f4f5; "
            "selection-background-color:#ef3340; selection-color:white; }"
        );

        auto *root = new QFrame(this);
        root->setObjectName("widgetRoot");
        auto *layout = new QVBoxLayout(root);
        layout->setContentsMargins(18, 14, 18, 14);
        layout->setSpacing(5);
        setLayout(new QVBoxLayout(this));
        this->layout()->setContentsMargins(0, 0, 0, 0);
        this->layout()->addWidget(root);

        if (mode_ == "clock") buildClock(layout);
        else if (mode_ == "calendar") buildCalendar(layout);
        else buildSystem(layout);

        restorePosition();
        timer_.setInterval(mode_ == "calendar" ? 60'000 : 1'000);
        connect(&timer_, &QTimer::timeout, this, [this] { refresh(); });
        timer_.start();
        refresh();
    }

protected:
    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            dragging_ = true;
            dragOffset_ = event->globalPosition().toPoint() - frameGeometry().topLeft();
            event->accept();
        } else {
            QWidget::mousePressEvent(event);
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (dragging_ && (event->buttons() & Qt::LeftButton)) {
            move(event->globalPosition().toPoint() - dragOffset_);
            event->accept();
        } else {
            QWidget::mouseMoveEvent(event);
        }
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            dragging_ = false;
            savePosition();
            event->accept();
        } else {
            QWidget::mouseReleaseEvent(event);
        }
    }

    void closeEvent(QCloseEvent *event) override {
        savePosition();
        QWidget::closeEvent(event);
    }

private:
    QString mode_;
    QTimer timer_;
    QPoint dragOffset_;
    bool dragging_ = false;
    QLabel *timeLabel_ = nullptr;
    QLabel *dateLabel_ = nullptr;
    QLabel *timezoneLabel_ = nullptr;
    QCalendarWidget *calendar_ = nullptr;
    QLabel *cpuValue_ = nullptr;
    QLabel *memoryValue_ = nullptr;
    QLabel *diskValue_ = nullptr;
    QProgressBar *cpuBar_ = nullptr;
    QProgressBar *memoryBar_ = nullptr;
    QProgressBar *diskBar_ = nullptr;

    void buildClock(QVBoxLayout *layout) {
        auto *title = new QLabel("REDRO OS", this);
        title->setObjectName("accent");
        title->setStyleSheet("font-size:11px;font-weight:700;letter-spacing:2px;");
        timeLabel_ = new QLabel(this);
        timeLabel_->setStyleSheet("font-size:42px;font-weight:800;color:#f4f4f5;");
        dateLabel_ = new QLabel(this);
        dateLabel_->setObjectName("muted");
        dateLabel_->setStyleSheet("font-size:14px;font-weight:700;");
        timezoneLabel_ = new QLabel(this);
        timezoneLabel_->setObjectName("muted");
        layout->addWidget(title);
        layout->addWidget(timeLabel_);
        layout->addWidget(dateLabel_);
        layout->addWidget(timezoneLabel_);
    }

    void buildCalendar(QVBoxLayout *layout) {
        auto *title = new QLabel("REDRO CALENDAR", this);
        title->setObjectName("accent");
        title->setStyleSheet("font-size:11px;font-weight:700;letter-spacing:1px;");
        calendar_ = new QCalendarWidget(this);
        calendar_->setGridVisible(true);
        calendar_->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
        calendar_->setNavigationBarVisible(true);
        calendar_->setMinimumHeight(240);
        layout->addWidget(title);
        layout->addWidget(calendar_);
        resize(330, 315);
    }

    void buildSystem(QVBoxLayout *layout) {
        auto *title = new QLabel("REDRO SYSTEM", this);
        title->setObjectName("accent");
        title->setStyleSheet("font-size:11px;font-weight:700;letter-spacing:1px;");
        cpuValue_ = addResource(layout, "CPU");
        cpuBar_ = qobject_cast<QProgressBar *>(cpuValue_->property("bar").value<QObject *>());
        memoryValue_ = addResource(layout, "MEMORY");
        memoryBar_ = qobject_cast<QProgressBar *>(memoryValue_->property("bar").value<QObject *>());
        diskValue_ = addResource(layout, "ROOT STORAGE");
        diskBar_ = qobject_cast<QProgressBar *>(diskValue_->property("bar").value<QObject *>());
        layout->insertWidget(0, title);
    }

    QLabel *addResource(QVBoxLayout *layout, const QString &name) {
        auto *label = new QLabel(name + "  --", this);
        label->setStyleSheet("font-size:12px;font-weight:700;");
        auto *bar = new QProgressBar(this);
        bar->setRange(0, 100);
        bar->setTextVisible(false);
        bar->setFixedHeight(9);
        layout->addWidget(label);
        layout->addWidget(bar);
        label->setProperty("bar", QVariant::fromValue(static_cast<QObject *>(bar)));
        return label;
    }

    void refresh() {
        const auto now = QDateTime::currentDateTime();
        if (timeLabel_) timeLabel_->setText(now.toString("HH:mm"));
        if (dateLabel_) dateLabel_->setText(now.toString("dddd, d MMMM yyyy"));
        if (timezoneLabel_) timezoneLabel_->setText(now.timeZone().abbreviation(now));
        if (calendar_) calendar_->setSelectedDate(now.date());
        if (mode_ == "system") refreshSystem();
    }

    void refreshSystem() {
        QFile memFile("/proc/meminfo");
        quint64 total = 0;
        quint64 available = 0;
        if (memFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            while (!memFile.atEnd()) {
                const QString line = QString::fromUtf8(memFile.readLine());
                const QStringList fields = line.split(' ', Qt::SkipEmptyParts);
                if (fields.size() < 2) continue;
                bool ok = false;
                const quint64 value = fields[1].toULongLong(&ok);
                if (!ok) continue;
                if (fields[0] == "MemTotal:") total = value;
                if (fields[0] == "MemAvailable:") available = value;
            }
        }
        const int memoryPercent = total > 0 && available <= total
            ? static_cast<int>(((total - available) * 100) / total) : 0;
        if (memoryValue_) memoryValue_->setText(QString("MEMORY  %1% used").arg(memoryPercent));
        if (memoryBar_) memoryBar_->setValue(memoryPercent);

        const QStorageInfo storage(QDir::rootPath());
        int diskPercent = 0;
        if (storage.isValid() && storage.bytesTotal() > 0) {
            diskPercent = static_cast<int>(((storage.bytesTotal() - storage.bytesAvailable()) * 100) /
                storage.bytesTotal());
        }
        if (diskValue_) diskValue_->setText(QString("ROOT STORAGE  %1% used").arg(diskPercent));
        if (diskBar_) diskBar_->setValue(std::clamp(diskPercent, 0, 100));

        QFile statFile("/proc/stat");
        quint64 idle = 0;
        quint64 totalCpu = 0;
        if (statFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            const QString line = QString::fromUtf8(statFile.readLine());
            const QStringList fields = line.split(' ', Qt::SkipEmptyParts);
            if (fields.size() >= 5) {
                for (int i = 1; i < fields.size(); ++i) totalCpu += fields[i].toULongLong();
                idle = fields[4].toULongLong();
            }
        }
        int cpuPercent = 0;
        if (lastCpuTotal_ > 0 && totalCpu > lastCpuTotal_ && idle >= lastCpuIdle_) {
            const auto totalDelta = totalCpu - lastCpuTotal_;
            const auto idleDelta = idle - lastCpuIdle_;
            cpuPercent = static_cast<int>(totalDelta > 0 ? 100 * (totalDelta - std::min(idleDelta, totalDelta)) / totalDelta : 0);
        }
        lastCpuTotal_ = totalCpu;
        lastCpuIdle_ = idle;
        if (cpuValue_) cpuValue_->setText(QString("CPU  %1% used").arg(cpuPercent));
        if (cpuBar_) cpuBar_->setValue(cpuPercent);
    }

    void restorePosition() {
        QSettings settings("Redro", "Widgets");
        settings.beginGroup(mode_);
        const QPoint saved(settings.value("position", QPoint()).toPoint());
        settings.endGroup();
        const QScreen *screen = QGuiApplication::primaryScreen();
        const QRect area = screen ? screen->availableGeometry() : QRect(0, 0, 1280, 720);
        if (saved != QPoint() && area.adjusted(-width(), -height(), width(), height()).contains(saved)) {
            move(saved);
            return;
        }
        const int index = mode_ == "clock" ? 0 : mode_ == "calendar" ? 1 : 2;
        move(area.right() - width() - 30, area.top() + 36 + index * (height() + 16));
    }

    void savePosition() {
        QSettings settings("Redro", "Widgets");
        settings.beginGroup(mode_);
        settings.setValue("position", pos());
        settings.endGroup();
        settings.sync();
    }

    quint64 lastCpuTotal_ = 0;
    quint64 lastCpuIdle_ = 0;
};

} // namespace

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    QString mode = "clock";
    const QStringList arguments = app.arguments();
    for (const QString &argument : arguments) {
        if (argument == "--calendar") mode = "calendar";
        else if (argument == "--system") mode = "system";
        else if (argument == "--clock") mode = "clock";
    }
    WidgetWindow window(mode);
    window.show();
    return app.exec();
}
