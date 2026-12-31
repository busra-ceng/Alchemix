#ifndef MAGICHOMEPAGE_H
#define MAGICHOMEPAGE_H

#include <QWidget>
#include <QPixmap>
#include <QPainter>
#include <QRadialGradient>
#include <QTimer>
#include <QShowEvent>
#include <QHideEvent>
#include <QResizeEvent>
#include <QtGlobal>
#include <cmath>

// Draw the title background and particles on the page itself.
// No separate overlay widget can interfere with mouse input.
class MagicHomePage : public QWidget
{
public:
    explicit MagicHomePage(QWidget* parent = nullptr)
        : QWidget(parent), background(":/images/title_background.png")
    {
        setAttribute(Qt::WA_OpaquePaintEvent);
        timer.setInterval(40);
        connect(&timer, &QTimer::timeout, this, [this] {
            phase = std::fmod(phase + 0.04, 10000.0);
            update();
        });
    }

protected:
    void showEvent(QShowEvent* event) override {
        QWidget::showEvent(event);
        timer.start();
    }
    void hideEvent(QHideEvent* event) override {
        timer.stop();
        QWidget::hideEvent(event);
    }
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        // Rebuild the cached background only on a size or DPI change.
        const qreal dpr = devicePixelRatioF();
        const QSize target(qRound(width() * dpr), qRound(height() * dpr));
        if (!background.isNull() && !target.isEmpty() &&
            (scaledBackground.size() != target || scaledBackground.devicePixelRatio() != dpr)) {
            scaledBackground = background.scaled(target, Qt::IgnoreAspectRatio,
                                                 Qt::SmoothTransformation);
            scaledBackground.setDevicePixelRatio(dpr);
        }
        painter.fillRect(rect(), QColor("#292036"));
        if (!scaledBackground.isNull())
            painter.drawPixmap(rect(), scaledBackground, scaledBackground.rect());
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        for (int i = 0; i < 27; ++i) {
            const double x0 = ((i * 137 + 49) % 1000) / 1000.0;
            const double y0 = ((i * 283 + 97) % 1000) / 1000.0;
            const double x = x0 * width() + std::sin(phase * 0.7 + i) * 17;
            const double y = std::fmod(y0 + 1.0 - std::fmod(phase * (0.009 + i % 4 * 0.001), 1.0), 1.0) * height();
            const int alpha = qBound(18, int(90 + 72 * std::sin(phase * 1.3 + i * 2.0)), 162);
            const double radius = 6 + i % 5;
            QRadialGradient glow(QPointF(x,y), radius);
            glow.setColorAt(0, QColor(255, 222, 137, alpha));
            glow.setColorAt(0.32, QColor(236, 179, 95, alpha / 2));
            glow.setColorAt(1, QColor(236, 179, 95, 0));
            painter.setBrush(glow);
            painter.drawEllipse(QPointF(x,y), radius, radius);
            painter.setBrush(QColor(255, 240, 202, alpha));
            painter.drawEllipse(QPointF(x,y), 1.4, 1.4);
        }
    }

private:
    QPixmap background;
    QPixmap scaledBackground;
    QTimer timer;
    double phase = 0;
};

#endif
