#ifndef ALCHEMIX_UIART_H
#define ALCHEMIX_UIART_H

#include <QLabel>
#include <QDialog>
#include <QPoint>
#include <QString>
#include <QPainter>
#include <QPixmap>
#include <QFontMetrics>
#include <QPalette>
#include <QtMath>

namespace UiArt {
inline const QPixmap& coinPixmap() {
    static const QPixmap coin(QStringLiteral(":/images/gold_coin.png"));
    return coin;
}

// Draw one consistently sized currency icon and value on a common vertical
// center line. This avoids QTextDocument's image-vs-text baseline mismatch.
inline void setGold(QLabel* label, const QString& amount,
                    const QString& prefix = QString(),
                    const QString& suffix = QString()) {
    label->ensurePolished();
    const QFont font = label->font();
    const QFontMetrics fm(font);
    const QPixmap& coin = coinPixmap();
    const int side = coin.isNull() ? 0 : qMax(14, qRound(fm.height() * 1.12));
    const int gap = qMax(4, qRound(fm.height() * 0.25));
    const int prefixWidth = prefix.isEmpty() ? 0 : fm.horizontalAdvance(prefix) + gap;
    const int suffixWidth = suffix.isEmpty() ? 0 : gap + fm.horizontalAdvance(suffix);
    const int width = qMax(1, prefixWidth + side + (side ? gap : 0)
                          + fm.horizontalAdvance(amount) + suffixWidth + 2);
    const int height = qMax(fm.height(), side) + 2;
    const qreal dpr = label->devicePixelRatioF();
    QPixmap strip(qCeil(width * dpr), qCeil(height * dpr));
    strip.setDevicePixelRatio(dpr);
    strip.fill(Qt::transparent);
    QPainter painter(&strip);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.setRenderHint(QPainter::TextAntialiasing);
    painter.setFont(font);
    painter.setPen(label->palette().color(QPalette::WindowText));
    const qreal baseline = (height - fm.height()) / 2.0 + fm.ascent();
    int x = 1;
    if (!prefix.isEmpty()) {
        painter.drawText(QPointF(x, baseline), prefix);
        x += prefixWidth;
    }
    if (side) {
        painter.drawPixmap(QRectF(x, (height-side)/2.0, side, side),
                           coin, QRectF(coin.rect()));
        x += side + gap;
    }
    painter.drawText(QPointF(x, baseline), amount);
    x += fm.horizontalAdvance(amount);
    if (!suffix.isEmpty())
        painter.drawText(QPointF(x + gap, baseline), suffix);
    painter.end();

    label->setScaledContents(false);
    label->setPixmap(strip);
    label->setAccessibleName((prefix + QStringLiteral(" ") + amount
        + QStringLiteral(" gold ") + suffix).simplified());
}

inline void centerDialog(QDialog& dialog, const QWidget* parent) {
    if (!parent) return;
    dialog.move(parent->mapToGlobal(parent->rect().center()) -
                QPoint(dialog.width()/2, dialog.height()/2));
}
}
#endif
