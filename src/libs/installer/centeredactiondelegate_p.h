#ifndef CENTEREDACTIONDELEGATE_P_H
#define CENTEREDACTIONDELEGATE_P_H

#include <QApplication>
#include <QPainter>
#include <QStyle>
#include <QStyledItemDelegate>

namespace QInstaller {

class CenteredActionDelegate : public QStyledItemDelegate
{
public:
    explicit CenteredActionDelegate(QObject *parent)
        : QStyledItemDelegate(parent)
    {
    }

    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override
    {
        //Make sure the the size needed by the delegate is consistent with row height to avoid height jump
        QSize size = QStyledItemDelegate::sizeHint(option, index);
        size.setHeight(qMax(minimumRowHeight, size.height()));
        return size;
    }

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override
    {
        QStyleOptionViewItem itemOption(option);
        initStyleOption(&itemOption, index);
        if (!itemOption.text.isEmpty()) {
            const QString text = itemOption.text;
            itemOption.text.clear();
            itemOption.features &= ~QStyleOptionViewItem::HasDecoration;
            itemOption.icon = QIcon();
            QStyle *style = itemOption.widget ? itemOption.widget->style() : QApplication::style();
            style->drawControl(QStyle::CE_ItemViewItem, &itemOption, painter, itemOption.widget);

            // Determine size and position of the badge
            const int badgeHeight = qMax(actionBadgeHeight,
                itemOption.fontMetrics.height() + 2 * actionBadgeVerticalPadding);
            const QSize badgeSize = QSize(actionBadgeWidth, badgeHeight).boundedTo(itemOption.rect.size());
            QRect badgeRect(QPoint(0, 0), badgeSize);
            badgeRect.moveCenter(itemOption.rect.center());
            const QRect textRect = badgeRect.adjusted(actionBadgeHorizontalPadding,
                actionBadgeVerticalPadding, -actionBadgeHorizontalPadding, -actionBadgeVerticalPadding);
            // Draw the badge background and text
            painter->save();
            painter->setClipRect(itemOption.rect, Qt::IntersectClip);
            painter->setRenderHint(QPainter::Antialiasing);
            painter->setPen(Qt::NoPen);
            painter->setBrush(QColor(255, 255, 255, 13));
            const qreal radius = badgeRect.height() / 2.0;
            painter->drawRoundedRect(QRectF(badgeRect), radius, radius);
            if (textRect.width() > 0 && textRect.height() > 0) {
                painter->setFont(itemOption.font);
                painter->setPen(QPen(itemOption.palette.brush(QPalette::Text), 0));
                painter->drawText(textRect, Qt::AlignCenter | Qt::TextSingleLine,
                    itemOption.fontMetrics.elidedText(text, Qt::ElideRight, textRect.width()));
            }
            painter->restore();
            return;
        }

        if (!(itemOption.features & QStyleOptionViewItem::HasDecoration)) {
            QStyledItemDelegate::paint(painter, option, index);
            return;
        }
    }

private:
    static constexpr int minimumRowHeight = 48;
    static constexpr int actionBadgeWidth = 125;
    static constexpr int actionBadgeHeight = 22;
    static constexpr int actionBadgeHorizontalPadding = 8;
    static constexpr int actionBadgeVerticalPadding = 3;
};

} // namespace QInstaller

#endif // CENTEREDACTIONDELEGATE_P_H
