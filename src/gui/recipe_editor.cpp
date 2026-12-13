/** @file recipe_editor.cpp
 * @brief Builds and validates the recipe editing form.
 */
#include "recipe_editor.h"
#include "gui_common.h"
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPlainTextEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QDialogButtonBox>

namespace mealplanner {
    std::optional<Recipe> editRecipe(QWidget* owner, const std::optional<Recipe>& original, const RecipeManager& manager) {
        QDialog dialog(owner);
        dialog.setWindowTitle(original ? QStringLiteral("Изменить рецепт") : QStringLiteral("Новый рецепт"));
        dialog.resize(850, 730);
        auto* layout = new QVBoxLayout(&dialog);
        layout->setContentsMargins(26, 22, 26, 22);
        layout->setSpacing(14);
        auto* heading = new QLabel(dialog.windowTitle());
        heading->setObjectName("sectionTitle");
        layout->addWidget(heading);
        auto* form = new QFormLayout;
        form->setSpacing(12);
        auto* name = new QLineEdit;
        name->setPlaceholderText(QStringLiteral("Например, овощной салат"));
        name->setMaxLength(500);
        auto* category = new QComboBox;
        for (int i = 0; i <= 4; ++i) category->addItem(gui::qstr(getCategoryName(static_cast<RecipeCategory>(i))));
        auto* portions = new QSpinBox;
        portions->setRange(0, 100000);
        portions->setSpecialValueText(QStringLiteral("Не указано"));
        form->addRow(QStringLiteral("Название"), name);
        auto* row = new QHBoxLayout;
        row->addWidget(category, 2);
        row->addWidget(new QLabel(QStringLiteral("Порций")));
        row->addWidget(portions, 1);
        form->addRow(QStringLiteral("Категория"), row);
        layout->addLayout(form);
        auto* ingredientHeading = new QLabel(QStringLiteral("Ингредиенты"));
        ingredientHeading->setObjectName("subheading");
        layout->addWidget(ingredientHeading);
        auto* table = new QTableWidget(0, 4);
        table->setHorizontalHeaderLabels({QStringLiteral("Ингредиент"), QStringLiteral("Количество"), QStringLiteral("Единица"), QStringLiteral("Примечание")});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setVisible(false);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setMinimumHeight(155);
        table->setAlternatingRowColors(true);
        auto addIngredient = [&](const Ingredient* ingredient) {
            const int index = table->rowCount();
            table->insertRow(index);
            QString values[4];
            if (ingredient) {
                values[0] = gui::qstr(ingredient->getIngredientName());
                if (auto amount = ingredient->getIngredientAmount()) values[1] = QString::number(*amount, 'g', 17);
                values[2] = gui::qstr(ingredient->getMeasurementUnit());
                values[3] = gui::qstr(ingredient->getAmountNote());
            }
            for (int column = 0; column < 4; ++column) table->setItem(index, column, new QTableWidgetItem(values[column]));
            table->setRowHeight(index, 38);
        };
        layout->addWidget(table, 2);
        auto* ingredientButtons = new QHBoxLayout;
        auto* add = new QPushButton(QStringLiteral("+ Добавить ингредиент"));
        auto* remove = new QPushButton(QStringLiteral("Убрать строку"));
        remove->setObjectName("quietButton");
        ingredientButtons->addWidget(add);
        ingredientButtons->addWidget(remove);
        ingredientButtons->addStretch();
        layout->addLayout(ingredientButtons);
        auto* help = new QLabel(QStringLiteral("Количество: 0,5 или 1/3. Для «по вкусу» оставьте количество пустым и заполните примечание."));
        help->setObjectName("muted");
        help->setWordWrap(true);
        layout->addWidget(help);
        auto* instructionHeading = new QLabel(QStringLiteral("Приготовление"));
        instructionHeading->setObjectName("subheading");
        layout->addWidget(instructionHeading);
        auto* instruction = new QPlainTextEdit;
        instruction->setPlaceholderText(QStringLiteral("Запишите шаги приготовления, каждый с новой строки."));
        instruction->setMinimumHeight(140);
        layout->addWidget(instruction, 2);
        auto* buttons = new QDialogButtonBox;
        auto* save = buttons->addButton(QStringLiteral("Сохранить рецепт"), QDialogButtonBox::AcceptRole);
        save->setObjectName("primaryButton");
        buttons->addButton(QStringLiteral("Отмена"), QDialogButtonBox::RejectRole);
        layout->addWidget(buttons);
        std::optional<Recipe> result;
        QObject::connect(add, &QPushButton::clicked, &dialog, [&] { addIngredient(nullptr); table->setCurrentCell(table->rowCount() - 1, 0); table->editItem(table->currentItem()); });
        QObject::connect(remove, &QPushButton::clicked, &dialog, [&] { if (table->currentRow() >= 0) table->removeRow(table->currentRow()); });
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, [&] {
            try {
                // commit the active table cell before reading ingredient values
                save->setFocus();
                Recipe recipe(gui::utf8(name->text().trimmed()), gui::utf8(instruction->toPlainText()),
                    static_cast<RecipeCategory>(category->currentIndex()), portions->value());
                if (manager.findRecipeByName(recipe.getRecipeName()) && (!original || original->getRecipeName() != recipe.getRecipeName()))
                    throw std::invalid_argument("Рецепт с таким названием уже существует.");
                if (table->rowCount() == 0) throw std::invalid_argument("Добавьте хотя бы один ингредиент.");
                for (int index = 0; index < table->rowCount(); ++index) {
                    auto cell = [&](int column) { const auto* item = table->item(index, column); return item ? item->text().trimmed() : QString(); };
                    if (cell(1).isEmpty()) recipe.addIngredient(Ingredient(gui::utf8(cell(0)), gui::utf8(cell(3))));
                    else recipe.addIngredient(Ingredient(gui::utf8(cell(0)), gui::amount(cell(1)), gui::utf8(cell(2)), gui::utf8(cell(3))));
                }
                result = std::move(recipe);
                dialog.accept();
            } catch (const std::exception& exception) { gui::error(&dialog, exception); }
        });
        if (original) {
            name->setText(gui::qstr(original->getRecipeName()));
            category->setCurrentIndex(static_cast<int>(original->getCategory()));
            portions->setValue(original->getPortions());
            instruction->setPlainText(gui::qstr(original->getRecipeInstruction()));
            for (const auto& ingredient : original->getRecipeIngredients()) addIngredient(&ingredient);
        } else addIngredient(nullptr);
        name->setFocus();
        dialog.exec();
        return result;
    }
}
