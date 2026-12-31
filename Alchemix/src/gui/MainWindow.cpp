#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "RecipeBookDialog.h"
#include "ShopDialog.h"
#include "GameOverDialog.h"
#include "UiArt.h"
#include "../exceptions/GameException.h"
#include <QApplication>
#include <QFile>
#include <QMessageBox>
#include <QPushButton>
#include <QToolButton>
#include <QIcon>
#include <QLabel>
#include <QEvent>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QSet>
#include <QStyle>
#include <QScopedValueRollback>
#include <QtGlobal>
#include <QShortcut>
#include <QKeySequence>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QHBoxLayout>
#include <QSizePolicy>
#include <QGraphicsDropShadowEffect>

namespace {
void setFittedPixmap(QLabel *label, const QPixmap& pixmap)
{
    const QSize available = label->contentsRect().size();
    if (pixmap.isNull() || available.width() < 1 || available.height() < 1) {
        label->clear();
        return;
    }
    label->setPixmap(pixmap.scaled(available, Qt::KeepAspectRatio,
                                  Qt::SmoothTransformation));
}

QString signedNumber(int value)
{
    return (value >= 0 ? QStringLiteral("+") : QString()) + QString::number(value);
}

}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->gamePage->installEventFilter(this);

    auto* titleShadow = new QGraphicsDropShadowEffect(ui->homeTitleLabel);
    titleShadow->setBlurRadius(28);
    titleShadow->setOffset(0, 4);
    titleShadow->setColor(QColor(16, 8, 28, 240));
    ui->homeTitleLabel->setGraphicsEffect(titleShadow);
    auto* fullscreen = new QShortcut(QKeySequence(Qt::Key_F11), this);
    connect(fullscreen, &QShortcut::activated, this, [this] {
        if (gameScreenMode) showWindowedMode();
        else showGameScreen();
    });
    auto* escape = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    connect(escape, &QShortcut::activated, this, [this] {
        showWindowedMode();
    });
    QFile style(":/styles/style.qss");
    if (style.open(QIODevice::ReadOnly | QIODevice::Text))
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));

    // Read the approved artwork and crop the atlas cells once, not on every click.
    loadArtwork();
    createIngredientButtons();

    ui->gamePage->setAttribute(Qt::WA_StyledBackground, true);
    ui->summaryPage->setAttribute(Qt::WA_StyledBackground, true);
    ui->homePage->setAttribute(Qt::WA_StyledBackground, true);
    ui->summaryPage->setAttribute(Qt::WA_StyledBackground, true);
    ui->shelfFrame->installEventFilter(this);
    ui->openBookFrame->installEventFilter(this);
    ui->customerPortraitLabel->installEventFilter(this);
    ui->cauldronLabel->installEventFilter(this);
    ui->leftBookIcon->installEventFilter(this);
    ui->rightBookIcon->installEventFilter(this);
    QPushButton* slotButtons[] = {ui->slot1Button, ui->slot2Button, ui->slot3Button};
    for (int i = 0; i < 3; ++i)
        connect(slotButtons[i], &QPushButton::clicked, this,
                [this, i] { removeIngredient(i); });

    connect(ui->playButton, &QPushButton::clicked, this, &MainWindow::playDay);
    connect(ui->demoButton, &QPushButton::clicked, this, &MainWindow::playDemo);
    connect(ui->helpButton, &QPushButton::clicked, this, &MainWindow::showHelp);
    connect(ui->homeButton, &QPushButton::clicked, this, &MainWindow::showHome);
    connect(ui->mixButton, &QPushButton::clicked, this, &MainWindow::brewPotion);
    connect(ui->refuseButton, &QPushButton::clicked, this, &MainWindow::refuseCustomer);
    connect(ui->nextButton, &QPushButton::clicked, this, &MainWindow::advanceCustomer);
    connect(ui->nextDayButton, &QPushButton::clicked, this, &MainWindow::advanceDay);
    connect(ui->recipeButton, &QPushButton::clicked, this, &MainWindow::openRecipeBook);
    connect(ui->shopButton, &QPushButton::clicked, this, &MainWindow::openShop);
    connect(ui->ingredientsTabButton, &QPushButton::clicked, this, &MainWindow::showIngredientPages);
    connect(ui->requestsTabButton, &QPushButton::clicked, this, &MainWindow::showRequestPages);
    connect(ui->prevPageButton, &QPushButton::clicked, this, &MainWindow::previousBookPage);
    connect(ui->nextPageButton, &QPushButton::clicked, this, &MainWindow::nextBookPage);
    refreshBook();
    showHome();
}

MainWindow::~MainWindow()
{
    ui->gamePage->removeEventFilter(this);
    ui->shelfFrame->removeEventFilter(this);
    ui->openBookFrame->removeEventFilter(this);
    ui->customerPortraitLabel->removeEventFilter(this);
    ui->cauldronLabel->removeEventFilter(this);
    ui->leftBookIcon->removeEventFilter(this);
    ui->rightBookIcon->removeEventFilter(this);
    delete ui;
}

void MainWindow::showGameScreen()
{
    if (gameScreenMode) return;

    gameScreenMode = true;
    showFullScreen();
}

void MainWindow::showWindowedMode()
{
    if (!gameScreenMode) return;

    gameScreenMode = false;
    showMaximized();
}

void MainWindow::showHome()
{
    ui->pageStack->setCurrentWidget(ui->homePage);
    refreshUI();
}

void MainWindow::showHelp()
{
    QDialog story(this);
    story.setObjectName("storyDialog");
    story.setWindowTitle("The Alchemist's Tale");
    story.setModal(true);
    auto* layout = new QVBoxLayout(&story);
    layout->setContentsMargins(24, 22, 24, 22);
    layout->setSpacing(14);

    auto* heading = new QLabel(QStringLiteral("✦  Welcome to the magical world of Alchemix  ✦"), &story);
    heading->setObjectName("storyTitle");
    heading->setWordWrap(true);
    heading->setAlignment(Qt::AlignCenter);
    layout->addWidget(heading);

    // Native image labels are used instead of emoji-font glyphs, which may
    // be missing on Linux/WSL. Every illustration comes from our game assets.
    auto* scroll = new QScrollArea(&story);
    scroll->setObjectName("storyText");
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto* body = new QWidget;
    body->setObjectName("storyBody");
    auto* paragraphs = new QVBoxLayout(body);
    paragraphs->setContentsMargins(15, 15, 15, 15);
    paragraphs->setSpacing(12);
    auto addParagraph = [body, paragraphs](const QString& words) {
        auto* text = new QLabel(words, body);
        text->setTextFormat(Qt::RichText);
        text->setWordWrap(true);
        text->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        text->setObjectName("storyParagraph");
        paragraphs->addWidget(text);
    };
    auto addChapter = [body, paragraphs](const QPixmap& image,
                                         const QString& title, const QString& words) {
        auto* row = new QHBoxLayout;
        row->setSpacing(11);
        auto* icon = new QLabel(body);
        icon->setFixedSize(43, 43);
        icon->setAlignment(Qt::AlignCenter);
        if (image.isNull())
            icon->setText(QStringLiteral("✦"));
        else
            icon->setPixmap(image.scaled(43, 43, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        auto* text = new QLabel(QStringLiteral("<b>%1</b> %2")
            .arg(title.toHtmlEscaped(), words.toHtmlEscaped()), body);
        text->setTextFormat(Qt::RichText);
        text->setWordWrap(true);
        text->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        text->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        text->setObjectName("storyParagraph");
        row->addWidget(icon, 0, Qt::AlignVCenter);
        row->addWidget(text, 1);
        paragraphs->addLayout(row);
    };

    addParagraph("Beyond the moonlit woods stands a little potion shop. "
                 "Its door is yours to open, and its fate is yours to shape. "
                 "You are its new alchemist, keeper of twelve magical ingredients and an ancient recipe book.");
    addChapter(ingredientSprites.value(1), "Listen to the traveler.",
               "Every visitor carries a story. Some seek relief from illness, others bring mysterious wishes. "
               "Read their words carefully, then turn to your book to discover which ingredients might help.");
    addChapter(cauldronSprites.value("idle"), "Brew with care.",
               "Choose three different ingredients from your shelf. Change your mind? A tap on a filled slot returns it. "
               "When the mixture is ready, stir the cauldron. A potion with at least 70% accuracy is successful.");
    addChapter(ingredientSprites.value(9), "Not all wishes are innocent.",
               "Some customers hide dangerous intentions. A clever alchemist knows when to refuse, even when the promise of gold is tempting. "
               "Pay attention to their stories: wealth means little without trust.");
    addChapter(UiArt::coinPixmap(), "A shop built on reputation.",
               "Healing potions can earn gold and trust. Malicious requests offer a greater reward but cost reputation; "
               "refusing a malicious request earns trust. Between days, visit the merchant to replenish supplies.");
    addChapter(cauldronSprites.value("success"), "Victory.",
               "Play completes five days (2, 4, 5, 6 and 8 customers). Demo Mode completes two days (2 and 4 customers). "
               "Finish the final day with at least 50% reputation to win. Falling below 50% at any time ends the game.");
    addParagraph("<i>May your cauldron glow, your shelves stay full, and your judgment be wise.</i>");
    addParagraph("<span style='font-size:11px'>F11 toggles game view; Esc returns to windowed mode.</span>");
    paragraphs->addStretch();
    scroll->setWidget(body);
    layout->addWidget(scroll, 1);
    auto* close = new QPushButton("Begin the adventure", &story);
    close->setObjectName("storyCloseButton");
    connect(close, &QPushButton::clicked, &story, &QDialog::accept);
    layout->addWidget(close, 0, Qt::AlignHCenter);
    story.resize(qMin(760, width() - 50), qMin(620, height() - 50));
    UiArt::centerDialog(story, this);
    story.exec();
}

void MainWindow::playDay()
{
    startOrResumeMode(GameManager::Mode::Normal);
}

void MainWindow::playDemo()
{
    startOrResumeMode(GameManager::Mode::Demo);
}

void MainWindow::startOrResumeMode(GameManager::Mode mode)
{
    if (game.getMode() != mode) {
        // The home screen also opens between workdays. Never silently
        // discard a campaign when the player chooses the other mode.
        const bool hasProgress = game.getCurrentDay() > 1 || game.getCustomersServedToday() > 0;
        if (hasProgress && !game.checkGameOver()) {
            QDialog confirm(this);
            confirm.setWindowTitle("Switch Game Mode");
            confirm.setObjectName("modeSwitchDialog");
            confirm.setModal(true);
            confirm.setFixedWidth(470);

            QVBoxLayout *layout = new QVBoxLayout(&confirm);
            layout->setContentsMargins(25, 25, 25, 25);
            layout->setSpacing(20);

            QLabel *title = new QLabel(
                "Start a new adventure?", &confirm);

            title->setObjectName("switchTitle");
            title->setAlignment(Qt::AlignCenter);

            QLabel *message = new QLabel(
                "Switching game modes will reset your current "
                "progress. Are you sure you want to continue?",
                &confirm);

            message->setAlignment(Qt::AlignCenter);
            message->setWordWrap(true);

            QPushButton *cancel = new QPushButton("Cancel", &confirm);
            QPushButton *accept = new QPushButton("New Game", &confirm);

            cancel->setObjectName("cancelSwitch");
            accept->setObjectName("acceptSwitch");

            cancel->setDefault(true);
            accept->setAutoDefault(false);

            connect(cancel, &QPushButton::clicked,
                    &confirm, &QDialog::reject);

            connect(accept, &QPushButton::clicked,
                    &confirm, &QDialog::accept);

            QHBoxLayout *buttons = new QHBoxLayout;
            buttons->setSpacing(12);
            buttons->addWidget(cancel);
            buttons->addWidget(accept);

            layout->addWidget(title);
            layout->addWidget(message);
            layout->addLayout(buttons);

            confirm.setStyleSheet(R"(
        QDialog#modeSwitchDialog {
            background-color: #36283f;
            border: 2px solid #bf995e;
        }

        QLabel {
            color: #e6d3bc;
            font-size: 15px;
        }

        QLabel#switchTitle {
            color: #f5d99f;
            font-family: "DejaVu Serif";
            font-size: 23px;
            font-weight: bold;
        }

        QPushButton#cancelSwitch {
            background-color: #473348;
            border: 1px solid #bd965f;
            color: #f5dcb0;
            border-radius: 6px;
            padding: 12px;
        }

        QPushButton#acceptSwitch {
            background-color: #d9ae65;
            color: #322116;
            border: 1px solid #f7d99c;
            border-radius: 6px;
            padding: 12px;
        }

        QPushButton#cancelSwitch:hover {
            background-color: #624657;
        }

        QPushButton#acceptSwitch:hover {
            background-color: #f4d197;
        }
    )");

            UiArt::centerDialog(confirm, this);

            if (confirm.exec() != QDialog::Accepted)
                return;
        }
        game.startNewGame(mode);
        showIngredientPages();
        clearCustomerResult();
    }
    if (game.checkGameOver()) {
        showGameResult();
        return;
    }
    if (game.isDayOver()) {
        advanceDay();
        return;
    }
    beginDayView();
}

void MainWindow::beginDayView()
{
    dayStartGold = game.getGold();
    dayStartReputation = game.getReputation();
    clearCustomerResult();
    ui->pageStack->setCurrentWidget(ui->gamePage);
    refreshUI();
}

void MainWindow::clearCustomerResult()
{
    lastCustomerName.clear();
    lastReaction.clear();
    resultTitle.clear();
    resultState.clear();
    lastGoldDelta = 0;
    lastReputationDelta = 0;
    lastAccuracy = -1;
}

void MainWindow::loadArtwork()
{
    QFile file(":/images/asset_map.json");
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Artwork map could not be loaded; text controls remain usable.";
        return;
    }

    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &error);
    if (error.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "Invalid artwork mapping:" << error.errorString();
        return;
    }

    const QJsonObject atlases = doc.object().value("atlases").toObject();
    for (auto it = atlases.constBegin(); it != atlases.constEnd(); ++it) {
        const QJsonObject info = it.value().toObject();
        const QPixmap sheet(QStringLiteral(":/images/") + info.value("file").toString());
        if (sheet.isNull()) {
            qWarning() << "Missing atlas" << it.key();
            continue;
        }

        const QJsonArray entries = info.value("entries").toArray();
        for (const QJsonValue& value : entries) {
            const QJsonObject entry = value.toObject();
            const QJsonObject r = entry.value("rect").toObject();
            const QRect crop(r.value("x").toInt(), r.value("y").toInt(),
                             r.value("width").toInt(), r.value("height").toInt());
            if (!crop.isValid() || !sheet.rect().contains(crop)) continue;
            const QPixmap sprite = sheet.copy(crop);
            const QString name = entry.value("name").toString();

            if (it.key() == "ingredients")
                ingredientSprites.insert(entry.value("id").toInt(), sprite);
            else if (it.key() == "villagers" || it.key() == "witches")
                portraitSprites.insert(name, sprite);
            else if (it.key() == "cauldron")
                cauldronSprites.insert(name, sprite);
        }
    }
}

void MainWindow::createIngredientButtons()
{
    const auto ingredients = game.getShop().getCatalog();
    ui->ingredientGrid->setColumnStretch(0, 1);
    ui->ingredientGrid->setColumnStretch(1, 1);
    for (int i = 0; i < ingredients.size(); ++i) {
        const Ingredient& ingredient = ingredients[i];
        const int id = ingredient.getId();
        auto *button = new QToolButton(ui->shelfFrame);
        button->setObjectName(QString("ingredient_%1").arg(id));
        button->setProperty("ingredientButton", true);
        button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        button->setAutoRaise(true);
        button->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        button->setMinimumSize(1, 1);
        button->setIcon(QIcon(ingredientSprites.value(id)));
        button->setAccessibleName(ingredient.getName());
        ui->ingredientGrid->addWidget(button, i / 2, i % 2);
        ui->ingredientGrid->setRowStretch(i / 2, 1);
        ingredientButtons.insert(id, button);
        connect(button, &QToolButton::clicked, this,
                [this, id] { selectIngredient(id); });
    }
    resizeShelf();
}

void MainWindow::resizeShelf()
{
    // Shelf image has six equal compartments. Scale the clickable grid
    // geometrically so the icons follow the wooden shelves on window resize.
    const int w = ui->shelfFrame->width();
    const int h = ui->shelfFrame->height();
    if (w < 20 || h < 20) return;
    const int horizontal = qRound(w * 0.135);
    const int top = qRound(h * 0.074);
    const int bottom = qRound(h * 0.068);
    const int verticalGap = qMax(2, qRound(h * 0.015));
    ui->ingredientGrid->setContentsMargins(horizontal, top, horizontal, bottom);
    ui->ingredientGrid->setHorizontalSpacing(qMax(2, qRound(w * 0.025)));
    ui->ingredientGrid->setVerticalSpacing(verticalGap);

    const int slotHeight = qMax(1, (h - top - bottom - 5 * verticalGap) / 6);
    const int slotWidth = qMax(1, (w - 2 * horizontal - ui->ingredientGrid->horizontalSpacing()) / 2);
    const int iconSize = qBound(20, qMin(slotHeight - 22, slotWidth - 12), 78);
    for (QToolButton *button : ingredientButtons)
        button->setIconSize(QSize(iconSize, iconSize));
}

void MainWindow::resizeBook()
{
    const int w = ui->openBookFrame->width();
    const int h = ui->openBookFrame->height();
    if (w < 30 || h < 30) return;
    const int sides = qRound(w * 0.068);
    const int vertical = qRound(h * 0.075);
    ui->bookSpreadLayout->setContentsMargins(sides, vertical, sides, vertical);
    ui->bookSpreadLayout->setSpacing(qMax(16, qRound(w * 0.07)));
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::Resize) {
        if (watched == ui->gamePage) {
            // The cauldron feet sit on the raised counter, not on the floor.
            ui->brewLayout->setContentsMargins(6, 3, 6,
                qBound(24, qRound(ui->gamePage->height() * 0.09), 110));
        } else if (watched == ui->shelfFrame)
            resizeShelf();
        else if (watched == ui->openBookFrame)
            resizeBook();
        else if (watched == ui->customerPortraitLabel ||
                 watched == ui->cauldronLabel ||
                 watched == ui->leftBookIcon ||
                 watched == ui->rightBookIcon)
            refreshArtwork();
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::refreshArtwork()
{
    if (updatingArtwork) return;
    QScopedValueRollback<bool> guard(updatingArtwork, true);
    const Customer *customer = game.getCurrentCustomer();
    const QString name = customer ? customer->getName() : lastCustomerName;
    setFittedPixmap(ui->customerPortraitLabel, portraitSprites.value(name));

    QString state = QStringLiteral("idle");
    if (resultState == "success" || resultState == "failure")
        state = resultState;
    setFittedPixmap(ui->cauldronLabel, cauldronSprites.value(state));

    setFittedPixmap(ui->leftBookIcon, ingredientSprites.value(bookIngredientIds[0]));
    setFittedPixmap(ui->rightBookIcon, ingredientSprites.value(bookIngredientIds[1]));
}

void MainWindow::refreshUI()
{
    const bool ended = game.checkGameOver();
    const bool dayOver = game.isDayOver();
    const bool playing = ui->pageStack->currentWidget() == ui->gamePage;
    const Customer* customer = game.getCurrentCustomer();
    const bool active = playing && customer && !ended && !dayOver;
    const bool showingResult = !customer && !resultTitle.isEmpty();

    UiArt::setGold(ui->goldLabel, QString::number(game.getGold()), QStringLiteral("Gold:"));
    ui->brandLabel->setVisible(ui->pageStack->currentWidget() != ui->homePage);
    ui->reputationBar->setValue(game.getReputation());
    const bool demo = game.getMode() == GameManager::Mode::Demo;
    const QString dayText = game.isFinalDay()
        ? QString("Final Day (%1/%2)").arg(game.getCurrentDay()).arg(game.getDayLimit())
        : QString("Day %1/%2").arg(game.getCurrentDay()).arg(game.getDayLimit());
    ui->dayLabel->setText(QString("%1%2  |  Customers %3/%4")
        .arg(demo ? "Demo · " : "").arg(dayText)
        .arg(game.getCustomersServedToday()).arg(game.getDailyCustomerQuota()));
    ui->dayLabel->setVisible(playing);
    const int upcomingDay = qMin(game.getDayLimit(), game.getCurrentDay() + (dayOver ? 1 : 0));
    const QString upcomingText = upcomingDay == game.getDayLimit()
        ? QString("Final Day (%1/%2)").arg(upcomingDay).arg(game.getDayLimit())
        : QString("Day %1/%2").arg(upcomingDay).arg(game.getDayLimit());
    ui->homeDayLabel->setText(ended
        ? QStringLiteral("Game finished")
        : (demo ? QStringLiteral("Demo · ") : QString()) + upcomingText);
    ui->playButton->setText(demo ? "Normal Game" : (ended ? "View results" : "Play"));
    ui->demoButton->setText(demo ? (ended ? "View demo results" : "Continue Demo") : "Demo Mode");

    if (customer) {
        ui->customerNameLabel->setText(customer->getName());
        ui->dialogueLabel->setText(customer->getDialogue());
    } else if (showingResult) {
        // The backend deletes the served customer. Use only saved text.
        ui->customerNameLabel->setText(lastCustomerName);
        ui->dialogueLabel->setText(lastReaction);
    } else {
        ui->customerNameLabel->setText("Workday finished");
        ui->dialogueLabel->clear();
    }

    ui->customerResultLabel->setVisible(showingResult);
    ui->customerResultLabel->setText(resultTitle);
    ui->customerResultLabel->setProperty("resultState", resultState);
    ui->customerResultLabel->style()->unpolish(ui->customerResultLabel);
    ui->customerResultLabel->style()->polish(ui->customerResultLabel);
    ui->feedbackLabel->setVisible(showingResult);
    if (showingResult) {
        UiArt::setGold(ui->feedbackLabel, signedNumber(lastGoldDelta),
                       QString(), QString("| Reputation %1").arg(signedNumber(lastReputationDelta)));
    } else {
        ui->feedbackLabel->clear();
    }
    ui->accuracyLabel->setVisible(showingResult && lastAccuracy >= 0);
    ui->accuracyBar->setVisible(showingResult && lastAccuracy >= 0);
    ui->accuracyBar->setValue(qMax(0, lastAccuracy));

    const auto selected = game.getActivePotion().getIngredients();
    QSet<int> selectedIds;
    for (const Ingredient& ingredient : selected)
        selectedIds.insert(ingredient.getId());

    for (const Ingredient& ingredient : game.getShop().getCatalog()) {
        const int id = ingredient.getId();
        const int stock = game.getInventory().getStockCount(id);
        auto *button = ingredientButtons.value(id, nullptr);
        if (!button) continue;
        button->setText(ingredientSprites.contains(id)
            ? QString("×%1").arg(stock)
            : QString("%1\n×%2").arg(ingredient.getName()).arg(stock));
        button->setToolTip(QString("%1 · Stock: %2\n%3")
            .arg(ingredient.getName()).arg(stock).arg(ingredient.getTraitDescription()));
        button->setAccessibleDescription(button->toolTip());
        button->setEnabled(active && stock > 0 && selected.size() < 3 && !selectedIds.contains(id));
    }

    QPushButton* slotButtons[] = {ui->slot1Button, ui->slot2Button, ui->slot3Button};
    for (int i = 0; i < 3; ++i) {
        const bool filled = i < selected.size();
        if (filled) {
            const Ingredient& ingredient = selected[i];
            const QPixmap sprite = ingredientSprites.value(ingredient.getId());
            slotButtons[i]->setIcon(QIcon(sprite));
            slotButtons[i]->setIconSize(QSize(46, 46));
            slotButtons[i]->setText(sprite.isNull() ? ingredient.getName() : QString());
            slotButtons[i]->setToolTip(ingredient.getName() + " · Click to return");
            slotButtons[i]->setAccessibleName(ingredient.getName());
        } else {
            slotButtons[i]->setIcon(QIcon());
            slotButtons[i]->setText(QString("Slot %1").arg(i + 1));
            slotButtons[i]->setToolTip("Empty ingredient slot");
            slotButtons[i]->setAccessibleName(QString("Empty slot %1").arg(i + 1));
        }
        slotButtons[i]->setEnabled(active && filled);
    }

    ui->mixButton->setEnabled(active && game.getActivePotion().isReady());
    ui->refuseButton->setVisible(active);
    ui->refuseButton->setEnabled(active);
    ui->nextButton->setVisible(showingResult);
    ui->nextButton->setEnabled(playing && showingResult);
    ui->nextButton->setText(game.hasLost() ? "View results"
        : (dayOver ? "Day summary" : "Next customer"));
    ui->shopButton->setEnabled(dayOver && !ended);
    ui->shopButton->setVisible(!game.isFinalDay());
    ui->nextDayButton->setEnabled(dayOver || ended);
    ui->nextDayButton->setText(game.hasWon() ? "View victory"
        : (ended ? "View results" : "Next day"));
    refreshArtwork();
}

void MainWindow::selectIngredient(int id)
{
    try {
        game.selectIngredientForSlot(id);
    } catch (const GameException& error) {
        QMessageBox::warning(this, "Ingredient", error.getMessage());
    }
    refreshUI();
}

void MainWindow::removeIngredient(int slotIndex)
{
    try {
        game.removeIngredientFromSlot(slotIndex);
    } catch (const GameException& error) {
        QMessageBox::warning(this, "Ingredient", error.getMessage());
    }
    refreshUI();
}

void MainWindow::brewPotion()
{
    const Customer *customer = game.getCurrentCustomer();
    if (!customer) return;
    const int oldGold = game.getGold();
    const int oldRep = game.getReputation();

    // Save all customer information before GameManager deletes the customer.
    const QString name = customer->getName();
    const int accuracy = qRound(customer->evaluateAccuracy(game.getActivePotion()));
    const bool satisfied = customer->isSatisfiedBy(game.getActivePotion());
    const QString reaction = customer->getReactionDialogue(satisfied);

    try {
        game.brewAndServePotion();
        lastCustomerName = name;
        lastReaction = reaction;
        lastAccuracy = accuracy;
        resultTitle = satisfied ? "Potion successful" : "Potion failed";
        resultState = satisfied ? "success" : "failure";
        lastGoldDelta = game.getGold() - oldGold;
        lastReputationDelta = game.getReputation() - oldRep;
    } catch (const GameException& error) {
        QMessageBox::warning(this, "Potion", error.getMessage());
    }
    refreshUI();
}

void MainWindow::refuseCustomer()
{
    const Customer *customer = game.getCurrentCustomer();
    if (!customer) return;
    const int oldGold = game.getGold();
    const int oldRep = game.getReputation();
    const QString name = customer->getName();
    try {
        game.refuseCurrentCustomer();
        lastCustomerName = name;
        lastReaction = "You refused this customer's request.";
        lastAccuracy = -1;
        resultTitle = "Request refused";
        resultState = "refused";
        lastGoldDelta = game.getGold() - oldGold;
        lastReputationDelta = game.getReputation() - oldRep;
    } catch (const GameException& error) {
        QMessageBox::warning(this, "Customer", error.getMessage());
    }
    refreshUI();
}

void MainWindow::advanceCustomer()
{
    if (game.getCurrentCustomer() || resultTitle.isEmpty()) return;

    // A reputation failure takes precedence over a completed workday.
    if (game.hasLost()) {
        showGameResult();
        return;
    }

    try {
        if (game.isDayOver()) {
            game.endWorkDay();
            showDaySummary();
        } else if (game.checkGameOver()) {
            showGameResult();
        } else {
            game.nextCustomer();
            clearCustomerResult();
            refreshUI();
        }
    } catch (const GameException& error) {
        QMessageBox::warning(this, "Customer", error.getMessage());
    }
}

void MainWindow::showDaySummary()
{
    // Capture the day's totals once, before the player shops.
    // Refreshing the live HUD after a purchase does not change these labels.
    ui->summaryTitleLabel->setText(game.isFinalDay()
        ? QStringLiteral("Final Day completed!")
        : QString("Day %1 completed!").arg(game.getCurrentDay()));
    UiArt::setGold(ui->earnedGoldLabel, signedNumber(game.getGold() - dayStartGold));
    UiArt::setGold(ui->endGoldLabel, QString::number(game.getGold()), QStringLiteral("Total at day end:"));
    ui->endReputationLabel->setText(QString("%1%").arg(game.getReputation()));
    ui->reputationChangeLabel->setText(
        QString("Change: %1 percentage points").arg(signedNumber(game.getReputation() - dayStartReputation)));
    ui->pageStack->setCurrentWidget(ui->summaryPage);
    refreshUI();
}

void MainWindow::advanceDay()
{
    if (game.checkGameOver()) {
        showGameResult();
        return;
    }
    if (!game.isDayOver()) return;

    try {
        game.startNextDay();
        beginDayView();
    } catch (const GameException& error) {
        QMessageBox::warning(this, "Workday", error.getMessage());
        refreshUI();
    }
}

void MainWindow::showIngredientPages()
{
    viewingRequests = false;
    bookSpreadIndex = 0;
    refreshBook();
}

void MainWindow::showRequestPages()
{
    viewingRequests = true;
    bookSpreadIndex = 0;
    refreshBook();
}

void MainWindow::previousBookPage()
{
    if (bookSpreadIndex > 0) bookSpreadIndex -= 2;
    refreshBook();
}

void MainWindow::nextBookPage()
{
    const PotionBook* book = game.getPotionBook();
    const int count = viewingRequests ? book->getAllRequests().size()
                                      : book->getAllIngredients().size();
    if (bookSpreadIndex + 2 < count) bookSpreadIndex += 2;
    refreshBook();
}

void MainWindow::refreshBook()
{
    const PotionBook* book = game.getPotionBook();
    const auto ingredients = book->getAllIngredients();
    const auto requests = book->getAllRequests();
    const int count = viewingRequests ? requests.size() : ingredients.size();
    const int maximumSpread = count > 0 ? ((count - 1) / 2) * 2 : 0;
    bookSpreadIndex = qBound(0, bookSpreadIndex, maximumSpread);

    QLabel* headings[] = {ui->leftBookTitle, ui->rightBookTitle};
    QLabel* descriptions[] = {ui->leftBookText, ui->rightBookText};
    QLabel* costs[] = {ui->leftBookCost, ui->rightBookCost};
    QLabel* icons[] = {ui->leftBookIcon, ui->rightBookIcon};
    for (int side = 0; side < 2; ++side) {
        const int index = bookSpreadIndex + side;
        const bool available = index < count;
        headings[side]->clear();
        descriptions[side]->clear();
        costs[side]->clear();
        bookIngredientIds[side] = 0;
        icons[side]->setVisible(available && !viewingRequests);
        costs[side]->setVisible(available && !viewingRequests);
        if (!available) continue;

        if (viewingRequests) {
            const PotionRequest& request = requests[index];
            headings[side]->setText(request.getTitle());
            descriptions[side]->setText(request.getDescription());
        } else {
            const Ingredient& ingredient = ingredients[index];
            bookIngredientIds[side] = ingredient.getId();
            headings[side]->setText(ingredient.getName());
            descriptions[side]->setText(ingredient.getTraitDescription());
            UiArt::setGold(costs[side], QString::number(ingredient.getCost()));
        }
    }

    ui->ingredientsTabButton->setChecked(!viewingRequests);
    ui->requestsTabButton->setChecked(viewingRequests);
    ui->prevPageButton->setEnabled(bookSpreadIndex > 0);
    ui->nextPageButton->setEnabled(bookSpreadIndex + 2 < count);
    ui->bookPageLabel->setText(count == 0 ? QStringLiteral("0 / 0")
        : QString("%1–%2 / %3").arg(bookSpreadIndex + 1)
                              .arg(qMin(bookSpreadIndex + 2, count))
                              .arg(count));
    refreshArtwork();
}

void MainWindow::openRecipeBook()
{
    RecipeBookDialog dialog(*game.getPotionBook(), this);
    UiArt::centerDialog(dialog, this);
    dialog.exec();
}

void MainWindow::openShop()
{
    // No shop entry point on the home page or during the workday.
    if (ui->pageStack->currentWidget() != ui->summaryPage
        || !game.isDayOver() || game.checkGameOver()) return;

    ShopDialog dialog(game, ingredientSprites, this);
    UiArt::centerDialog(dialog, this);
    dialog.exec();
    refreshUI();
}

void MainWindow::showGameResult()
{
    const bool completed = game.hasWon();
    GameOverDialog dialog(game.getCurrentDay(), game.getGold(),
                          game.getReputation(), completed,
                          cauldronSprites.value(completed ? "success" : "failure"), this);
    UiArt::centerDialog(dialog, this);
    if (dialog.exec() == QDialog::Accepted) {
        game.startNewGame();
        showIngredientPages();
        clearCustomerResult();
        showHome();
    } else {
        close();
    }
}
