#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QRect>
#include <QMap>
#include <QPixmap>
#include <QHash>
#include <QString>
#include "GameManager.h"

class QToolButton;
class QEvent;
namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void showGameScreen();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void playDay();
    void playDemo();
    void showHome();
    void showHelp();
    void brewPotion();
    void refuseCustomer();
    void advanceCustomer();
    void advanceDay();
    void openRecipeBook();
    void previousBookPage();
    void nextBookPage();
    void showIngredientPages();
    void showRequestPages();
    void openShop();

private:
    Ui::MainWindow *ui;
    bool gameScreenMode = false;
    QRect windowedGeometry;
    void showWindowedMode();
    GameManager game;
    QMap<int, QToolButton*> ingredientButtons;
    QHash<int, QPixmap> ingredientSprites;
    QHash<QString, QPixmap> portraitSprites;
    QHash<QString, QPixmap> cauldronSprites;
    int bookIngredientIds[2] = {0, 0};
    bool updatingArtwork = false;

    // UI-only presentation state. The GameManager remains the source of truth.
    int dayStartGold = 0;
    int dayStartReputation = 100;
    QString lastCustomerName;
    QString lastReaction;
    QString resultTitle;
    QString resultState;
    int lastGoldDelta = 0;
    int lastReputationDelta = 0;
    int lastAccuracy = -1;
    bool viewingRequests = false;
    int bookSpreadIndex = 0;

    void loadArtwork();
    void createIngredientButtons();
    void resizeShelf();
    void resizeBook();
    void refreshArtwork();
    void refreshBook();
    void selectIngredient(int id);
    void removeIngredient(int slotIndex);
    void clearCustomerResult();
    void startOrResumeMode(GameManager::Mode mode);
    void beginDayView();
    void showDaySummary();
    void refreshUI();
    void showGameResult();
};

#endif
