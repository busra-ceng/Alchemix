#include "ShopDialog.h"
#include "ui_ShopDialog.h"
#include "UiArt.h"
#include "../exceptions/GameException.h"
#include <QButtonGroup>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalBlocker>
#include <QStyle>
#include <QtGlobal>

namespace {
// Labels do not intercept mouse input; the entire card is a keyboard-accessible button.
QLabel* cardLabel(QWidget* parent, const QString& name) {
    auto* label = new QLabel(parent);
    label->setObjectName(name);
    label->setAlignment(Qt::AlignCenter);
    label->setAttribute(Qt::WA_TransparentForMouseEvents);
    return label;
}
}

ShopDialog::ShopDialog(GameManager& game, const QHash<int,QPixmap>& sprites,
                       QWidget *parent)
    : QDialog(parent), ui(new Ui::ShopDialog), game(game)
{
    ui->setupUi(this);
    if (parent) resize(qMin(1020, parent->width() - 30),
                       qMin(660, parent->height() - 30));
    createCards(sprites);
    connect(ui->quantitySpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &ShopDialog::updateCost);
    connect(ui->quantityMinusButton, &QPushButton::clicked, this,
            [this] { ui->quantitySpin->stepDown(); });
    connect(ui->quantityPlusButton, &QPushButton::clicked, this,
            [this] { ui->quantitySpin->stepUp(); });
    connect(ui->buyButton, &QPushButton::clicked, this, &ShopDialog::buyIngredient);
    connect(ui->closeButton, &QPushButton::clicked, this, &QDialog::accept);
    refreshShop();
}

ShopDialog::~ShopDialog()
{
    delete ui;
}

void ShopDialog::createCards(const QHash<int,QPixmap>& sprites)
{
    group = new QButtonGroup(this);
    group->setExclusive(true);
    const auto catalog = game.getShop().getCatalog();
    for (int column = 0; column < 4; ++column)
        ui->catalogGrid->setColumnStretch(column, 1);
    for (int i = 0; i < catalog.size(); ++i) {
        const Ingredient& ingredient = catalog[i];
        const int id = ingredient.getId();
        auto* card = new QPushButton(ui->shopCatalog);
        card->setProperty("shopCard", true);
        card->setCheckable(true);
        card->setAutoDefault(false);
        card->setMinimumSize(166, 118);
        card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        card->setAccessibleName(ingredient.getName());
        group->addButton(card, id);
        cards.insert(id, card);

        auto* layout = new QVBoxLayout(card);
        layout->setContentsMargins(8, 6, 8, 6);
        layout->setSpacing(2);
        auto* name = cardLabel(card, "merchantItemName");
        name->setText(ingredient.getName());
        name->setWordWrap(true);
        layout->addWidget(name);
        auto* art = cardLabel(card, "merchantItemArt");
        art->setFixedSize(56, 56);
        art->setPixmap(sprites.value(id).scaled(56, 56, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        layout->addWidget(art, 1, Qt::AlignHCenter);
        auto* price = cardLabel(card, "merchantItemPrice");
        UiArt::setGold(price, QString::number(ingredient.getCost()));
        layout->addWidget(price);

        auto* stocks = new QHBoxLayout;
        auto* stock = cardLabel(card, "merchantStockLabel");
        auto* owned = cardLabel(card, "merchantOwnLabel");
        stocks->addWidget(stock, 1);
        stocks->addWidget(owned, 1);
        layout->addLayout(stocks);
        storeStock.insert(id, stock);
        ownStock.insert(id, owned);
        ui->catalogGrid->addWidget(card, i / 4, i % 4);
        ui->catalogGrid->setRowStretch(i / 4, 1);
        connect(card, &QPushButton::clicked, this, [this, id] {
            if (selectedIngredientId != id) {
                selectedIngredientId = id;
                const QSignalBlocker blocker(ui->quantitySpin);
                ui->quantitySpin->setValue(1);
            }
            ui->statusLabel->clear();
            updateCost();
        });
    }
    if (!catalog.isEmpty()) {
        selectedIngredientId = catalog.first().getId();
        cards.value(selectedIngredientId)->setChecked(true);
    }
}

void ShopDialog::refreshShop()
{
    UiArt::setGold(ui->shopGoldLabel, QString::number(game.getGold()), QStringLiteral("Gold:"));
    for (const Ingredient& ingredient : game.getShop().getCatalog()) {
        const int id = ingredient.getId();
        const int available = game.getShop().getAvailableStock(id);
        const int owned = game.getInventory().getStockCount(id);
        storeStock.value(id)->setText(available > 0 ? QString("Stock: %1").arg(available)
                                                   : QStringLiteral("Sold out"));
        ownStock.value(id)->setText(QString("Yours: %1").arg(owned));
        cards.value(id)->setAccessibleDescription(
            QString("%1 gold; shop stock %2; your stock %3").arg(ingredient.getCost()).arg(available).arg(owned));
        cards.value(id)->setProperty("soldOut", available == 0);
        cards.value(id)->style()->unpolish(cards.value(id));
        cards.value(id)->style()->polish(cards.value(id));
    }
    updateCost();
}

void ShopDialog::updateCost()
{
    const int id = selectedIngredientId;
    const int available = game.getShop().getAvailableStock(id);
    const Ingredient ingredient = game.getShop().getIngredientById(id);
    ui->selectedNameLabel->setText(id ? ingredient.getName() : QStringLiteral("Select an item"));
    {
        const QSignalBlocker blocker(ui->quantitySpin);
        ui->quantitySpin->setMaximum(qMax(1, available));
    }
    const bool availableItem = id > 0 && available > 0;
    ui->quantitySpin->setEnabled(availableItem);
    ui->quantityMinusButton->setEnabled(availableItem && ui->quantitySpin->value() > 1);
    ui->quantityPlusButton->setEnabled(availableItem &&
                                       ui->quantitySpin->value() < ui->quantitySpin->maximum());
    const int total = ingredient.getCost() * ui->quantitySpin->value();
    UiArt::setGold(ui->costLabel, QString::number(total), QStringLiteral("Total:"));
    ui->buyButton->setEnabled(id > 0 && available > 0 && total <= game.getGold());
}

void ShopDialog::buyIngredient()
{
    const int id = selectedIngredientId;
    if (!id) return;
    try {
        game.purchaseIngredient(id, ui->quantitySpin->value());
        ui->statusLabel->setText("Your supplies have been replenished.");
    } catch (const GameException& error) {
        ui->statusLabel->setText(error.getMessage());
        QMessageBox::warning(this, "Purchase", error.getMessage());
    }
    refreshShop();
}
