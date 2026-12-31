#include "RecipeBookDialog.h"
#include "ui_RecipeBookDialog.h"
#include "UiArt.h"

RecipeBookDialog::RecipeBookDialog(const PotionBook& book, QWidget *parent)
    : QDialog(parent), ui(new Ui::RecipeBookDialog), book(book)
{
    ui->setupUi(this);
    for (const Ingredient& ingredient : book.getAllIngredients())
        ui->ingredientList->addItem(ingredient.getName());
    for (const PotionRequest& request : book.getAllRequests())
        ui->requestList->addItem(request.getTitle());

    connect(ui->ingredientList, &QListWidget::currentRowChanged,
            this, &RecipeBookDialog::showIngredient);
    connect(ui->requestList, &QListWidget::currentRowChanged,
            this, &RecipeBookDialog::showRequest);
    connect(ui->closeButton, &QPushButton::clicked, this, &QDialog::accept);
    ui->ingredientList->setCurrentRow(0);
    ui->requestList->setCurrentRow(0);
}

RecipeBookDialog::~RecipeBookDialog()
{
    delete ui;
}

void RecipeBookDialog::showIngredient(int row)
{
    const auto ingredients = book.getAllIngredients();
    ui->ingredientDetails->clear();
    ui->ingredientCostLabel->clear();
    if (row < 0 || row >= ingredients.size()) return;
    const Ingredient& ingredient = ingredients[row];
    ui->ingredientDetails->setHtml(
        QString("<h3>%1</h3><p>%2</p>")
        .arg(ingredient.getName().toHtmlEscaped(), ingredient.getTraitDescription().toHtmlEscaped()));
    UiArt::setGold(ui->ingredientCostLabel, QString::number(ingredient.getCost()), QStringLiteral("Shop cost:"));
}

void RecipeBookDialog::showRequest(int row)
{
    const auto requests = book.getAllRequests();
    ui->requestDetails->clear();
    if (row < 0 || row >= requests.size()) return;
    const PotionRequest& request = requests[row];
    // Show hints/descriptions, not the underlying ingredient weight table.
    ui->requestDetails->setPlainText(
        request.getTitle() + "\n\n" + request.getDescription());
}
