/** @file gui.cpp
 * @brief Styled Qt catalog and meal planner with explicit plan saving.
 */
#include "gui.h"
#include "gui_common.h"
#include "recipe_editor.h"
#include "data_storage.h"
#include "validation.h"
#include <QMainWindow>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QLineEdit>
#include <QListWidget>
#include <QTextBrowser>
#include <QPushButton>
#include <QTabWidget>
#include <QCalendarWidget>
#include <QPalette>
#include <QDialog>
#include <QDialogButtonBox>
#include <QCloseEvent>
#include <QSplitter>
#include <QFrame>
#include <QStatusBar>
#include <QSignalBlocker>
#include <QScreen>
#include <QStyleFactory>
#include <functional>
#include <algorithm>
#ifdef _WIN32
#include <windows.h>
#pragma comment(lib, "user32.lib")
#endif

namespace mealplanner {
    namespace {
        QString recipeHtml(const Recipe& recipe) {
            auto escaped = [](const std::string& value) { return gui::qstr(value).toHtmlEscaped(); };
            QString html = QStringLiteral("<html><body style='font-family:Segoe UI;color:#233c32;font-size:14px;'>");
            html += QStringLiteral("<h1 style='font-size:25px;font-weight:600;'>") + escaped(recipe.getRecipeName()) + QStringLiteral("</h1>");
            html += QStringLiteral("<p style='color:#75847b;'>") + escaped(getCategoryName(recipe.getCategory())) + QStringLiteral(" &nbsp; · &nbsp; ");
            html += recipe.getPortions() > 0 ? QStringLiteral("Порций: %1").arg(recipe.getPortions()) : QStringLiteral("Количество порций не указано");
            html += QStringLiteral("</p><h3>Ингредиенты</h3><table width='100%' cellspacing='0' cellpadding='7'>");
            for (const auto& ingredient : recipe.getRecipeIngredients()) {
                html += QStringLiteral("<tr><td>") + escaped(ingredient.getIngredientName()) +
                    QStringLiteral("</td><td align='right' style='color:#54715e;'>") + escaped(ingredient.getFormattedAmount()) + QStringLiteral("</td></tr>");
            }
            QString instruction = escaped(recipe.getRecipeInstruction());
            instruction.remove('\r');
            instruction.replace('\n', QStringLiteral("<br><br>"));
            html += QStringLiteral("</table><h3>Приготовление</h3><p style='line-height:150%;'>") + instruction + QStringLiteral("</p></body></html>");
            return html;
        }

        QString mealName(MealType type) { return gui::qstr(getCategoryName(static_cast<RecipeCategory>(static_cast<int>(type) + 1))); }
        QPushButton* button(const QString& text, const char* role = "") {
            auto* result = new QPushButton(text);
            result->setObjectName(role);
            result->setCursor(Qt::PointingHandCursor);
            return result;
        }
        QLabel* label(const QString& text, const char* role = "muted") {
            auto* result = new QLabel(text);
            result->setObjectName(role);
            result->setWordWrap(true);
            return result;
        }

        class Window : public QMainWindow {
            RecipeManager& manager;
            MealPLan& plan;
            MealPLan savedPlan;
            bool planChanged = false;
            QDate chosenDate = QDate::currentDate();
            std::string filename;
            QLineEdit* search = nullptr;
            QComboBox *mode = nullptr, *category = nullptr, *kind = nullptr, *days = nullptr;
            QListWidget *recipes = nullptr, *meals = nullptr;
            QTextBrowser *detail = nullptr, *plannedDetail = nullptr;
            QPushButton *date = nullptr, *savePlan = nullptr;
            QPushButton *edit = nullptr, *remove = nullptr, *addMeal = nullptr, *removeMeal = nullptr, *clearDay = nullptr;
            QLabel *counter = nullptr, *planCount = nullptr, *saveState = nullptr;

            void guarded(const std::function<void()>& action) {
                try { action(); } catch (const std::exception& exception) { gui::error(this, exception); }
            }
            void persistRecipes(const std::function<void()>& change) {
                // catalog edits must not save an unfinished meal-plan draft
                const auto oldManager = manager;
                try { change(); saveData(filename, manager, savedPlan); }
                catch (...) { manager = oldManager; throw; }
                statusBar()->showMessage(QStringLiteral("Каталог рецептов сохранён"), 3500);
            }
            void setPlanChanged(bool changed) {
                planChanged = changed;
                savePlan->setEnabled(changed);
                saveState->setText(changed ? QStringLiteral("Есть несохранённые изменения в плане") : QStringLiteral("План сохранён"));
            }
            void storePlan() {
                // mark the plan as saved only after the write succeeds
                auto snapshot = plan;
                saveData(filename, manager, snapshot);
                savedPlan = std::move(snapshot);
                setPlanChanged(false);
                statusBar()->showMessage(QStringLiteral("План питания сохранён"), 3500);
            }
            void selectDate(const QDate& value) {
                chosenDate = value;
                date->setText(QStringLiteral("Выбрать дату: %1").arg(value.toString(QStringLiteral("dd.MM.yyyy"))));
                refreshPlan();
            }
            void chooseDate() {
                QDialog dialog(this);
                dialog.setWindowTitle(QStringLiteral("Выберите дату меню"));
                auto* layout = new QVBoxLayout(&dialog);
                auto* calendar = new QCalendarWidget;
                QPalette calendarPalette = calendar->palette();
                calendarPalette.setColor(QPalette::Window, QColor("#f4f6f1"));
                calendarPalette.setColor(QPalette::WindowText, QColor("#233c32"));
                calendarPalette.setColor(QPalette::Base, Qt::white);
                calendarPalette.setColor(QPalette::AlternateBase, QColor("#eaf0e5"));
                calendarPalette.setColor(QPalette::Text, QColor("#233c32"));
                calendarPalette.setColor(QPalette::Button, QColor("#eaf0e5"));
                calendarPalette.setColor(QPalette::ButtonText, QColor("#233c32"));
                calendarPalette.setColor(QPalette::Highlight, QColor("#3c674b"));
                calendarPalette.setColor(QPalette::HighlightedText, Qt::white);
                calendarPalette.setColor(QPalette::Disabled, QPalette::Text, QColor("#78867d"));
                calendarPalette.setColor(QPalette::Disabled, QPalette::WindowText, QColor("#78867d"));
                calendarPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor("#78867d"));
                calendar->setPalette(calendarPalette);
                calendar->setSelectedDate(chosenDate);
                calendar->setFirstDayOfWeek(Qt::Monday);
                calendar->setDateEditEnabled(false);
                layout->addWidget(calendar);
                auto* buttons = new QDialogButtonBox;
                buttons->addButton(QStringLiteral("Выбрать"), QDialogButtonBox::AcceptRole);
                buttons->addButton(QStringLiteral("Отмена"), QDialogButtonBox::RejectRole);
                layout->addWidget(buttons);
                connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
                connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
                if (dialog.exec() == QDialog::Accepted) selectDate(calendar->selectedDate());
            }
        protected:
            void closeEvent(QCloseEvent* event) override {
                if (!planChanged) { event->accept(); return; }
                QMessageBox question(QMessageBox::Question, QStringLiteral("Сохранить план питания?"),
                    QStringLiteral("В плане есть несохранённые изменения."), QMessageBox::NoButton, this);
                auto* save = question.addButton(QStringLiteral("Сохранить"), QMessageBox::AcceptRole);
                auto* discard = question.addButton(QStringLiteral("Не сохранять"), QMessageBox::DestructiveRole);
                question.addButton(QStringLiteral("Отмена"), QMessageBox::RejectRole);
                question.setDefaultButton(save);
                question.exec();
                if (question.clickedButton() == save) {
                    try { storePlan(); event->accept(); }
                    catch (const std::exception& exception) { gui::error(this, exception); event->ignore(); }
                } else if (question.clickedButton() == discard) {
                    plan = savedPlan;
                    setPlanChanged(false);
                    event->accept();
                } else event->ignore();
            }
        private:
            std::optional<Recipe> selectedRecipe() const {
                const auto* item = recipes->currentItem();
                return item ? manager.findRecipeByName(gui::utf8(item->data(Qt::UserRole).toString())) : std::nullopt;
            }
            std::string selectedDate() const { return gui::utf8(chosenDate.toString(Qt::ISODate)); }
            void showRecipe() {
                const auto recipe = selectedRecipe();
                if (recipe) detail->setHtml(recipeHtml(*recipe));
                else detail->setHtml(QStringLiteral("<h2>Пока ничего не найдено</h2><p>Попробуйте другой запрос или добавьте свой рецепт.</p>"));
                edit->setEnabled(recipe.has_value());
                remove->setEnabled(recipe.has_value());
                addMeal->setEnabled(recipe.has_value());
            }
            void refreshRecipes(const QString& preferred = {}) {
                QString previous = preferred;
                if (previous.isEmpty() && recipes->currentItem()) previous = recipes->currentItem()->data(Qt::UserRole).toString();
                QSignalBlocker block(recipes);
                recipes->clear();
                const std::string query = gui::utf8(search->text());
                auto candidates = manager.getRecipes();
                if (!isBlank(query)) {
                    if (mode->currentIndex() == 1) candidates = manager.findRecipes(IngredientRecipeFilter(query));
                    else candidates = manager.findRecipes(NameRecipeFilter(query));
                }
                QListWidgetItem* selected = nullptr;
                for (const auto& recipe : candidates) {
                    if (category->currentIndex() > 0 && static_cast<int>(recipe.getCategory()) != category->currentIndex() - 1) continue;
                    const QString name = gui::qstr(recipe.getRecipeName());
                    QString subtitle = gui::qstr(getCategoryName(recipe.getCategory()));
                    if (recipe.getPortions()) subtitle += QStringLiteral(" · Порций: %1").arg(recipe.getPortions());
                    auto* item = new QListWidgetItem(name + QStringLiteral("\n") + subtitle, recipes);
                    item->setData(Qt::UserRole, name);
                    item->setToolTip(name);
                    item->setSizeHint(QSize(250, 76));
                    if (name == previous) selected = item;
                }
                if (selected) recipes->setCurrentItem(selected);
                else if (recipes->count()) recipes->setCurrentRow(0);
                counter->setText(QStringLiteral("%1 из %2 рецептов").arg(recipes->count()).arg(manager.getRecipes().size()));
                showRecipe();
            }
            void showMeal() {
                const auto day = plan.findDayByDate(selectedDate());
                const int index = meals->currentRow();
                const bool valid = day && index >= 0 && static_cast<size_t>(index) < day->getMeals().size();
                removeMeal->setEnabled(valid);
                if (valid) plannedDetail->setHtml(recipeHtml(day->getMeals()[index].getRecipe()));
                else plannedDetail->setHtml(QStringLiteral("<h2>День начинается с плана</h2><p>Выберите рецепт в каталоге слева, тип приёма пищи и нажмите «Добавить в меню».</p>"));
            }
            void refreshPlan() {
                QSignalBlocker mealsBlock(meals), daysBlock(days);
                meals->clear();
                const auto selected = selectedDate();
                const auto day = plan.findDayByDate(selected);
                if (day) {
                    for (const auto& meal : day->getMeals()) {
                        auto* item = new QListWidgetItem(mealName(meal.getMealType()) + QStringLiteral("\n") + gui::qstr(meal.getRecipe().getRecipeName()), meals);
                        item->setSizeHint(QSize(200, 80));
                    }
                }
                planCount->setText(QStringLiteral("Блюд на этот день: %1").arg(day ? day->getMeals().size() : 0));
                clearDay->setEnabled(day.has_value());
                if (meals->count()) meals->setCurrentRow(0);
                days->clear();
                days->addItem(QStringLiteral("Даты с готовым меню"), QString());
                std::vector<std::string> dates;
                for (const auto& entry : plan.getDays()) dates.push_back(entry.getDate());
                std::sort(dates.begin(), dates.end());
                for (const auto& entry : dates) {
                    days->addItem(QDate::fromString(gui::qstr(entry), Qt::ISODate).toString(QStringLiteral("dd.MM.yyyy")), gui::qstr(entry));
                    if (entry == selected) days->setCurrentIndex(days->count() - 1);
                }
                showMeal();
            }
            void changeRecipe(bool existing) {
                const auto original = existing ? selectedRecipe() : std::nullopt;
                if (existing && !original) return;
                auto draft = original;
                // keep the completed draft available if writing the file fails
                while (true) {
                    const auto result = editRecipe(this, draft, manager);
                    if (!result) return;
                    try {
                        persistRecipes([&] {
                            if (original) {
                                if (!manager.updateRecipeByName(original->getRecipeName(), *result)) throw std::invalid_argument("Рецепт с таким названием уже существует.");
                            } else manager.addRecipe(*result);
                        });
                        { QSignalBlocker first(search), second(category); search->clear(); category->setCurrentIndex(0); }
                        refreshRecipes(gui::qstr(result->getRecipeName()));
                        return;
                    } catch (const std::exception& exception) { gui::error(this, exception); draft = result; }
                }
            }
        public:
            Window(RecipeManager& recipesManager, MealPLan& mealPlan, std::string dataFile)
                : manager(recipesManager), plan(mealPlan), savedPlan(mealPlan), filename(std::move(dataFile)) {
                setWindowTitle(QStringLiteral("Рецептник — рецепты и план питания"));
                resize(1180, 800);
                setMinimumSize(900, 620);
                auto* central = new QWidget;
                setCentralWidget(central);
                auto* root = new QVBoxLayout(central);
                root->setContentsMargins(26, 22, 26, 18);
                root->setSpacing(18);
                auto* header = new QHBoxLayout;
                auto* brand = new QVBoxLayout;
                brand->addWidget(label(QStringLiteral("Рецептник"), "brand"));
                brand->addWidget(label(QStringLiteral("Готовьте с удовольствием. Планируйте с лёгкостью.")));
                header->addLayout(brand, 1);
                auto* badge = label(QStringLiteral("МОЯ КУЛИНАРНАЯ КНИГА"), "badge");
                badge->setWordWrap(false);
                header->addWidget(badge);
                root->addLayout(header);
                auto* split = new QSplitter(Qt::Horizontal);
                split->setChildrenCollapsible(false);
                root->addWidget(split, 1);
                auto* sidebar = new QFrame;
                sidebar->setObjectName("sidebar");
                sidebar->setMinimumWidth(280);
                auto* side = new QVBoxLayout(sidebar);
                side->setContentsMargins(18, 18, 18, 18);
                side->setSpacing(12);
                side->addWidget(label(QStringLiteral("Каталог рецептов"), "sectionTitle"));
                counter = label(QString());
                side->addWidget(counter);
                search = new QLineEdit;
                search->setObjectName("recipeSearch");
                search->setClearButtonEnabled(true);
                search->setPlaceholderText(QStringLiteral("Найти рецепт…"));
                side->addWidget(search);
                mode = new QComboBox;
                mode->addItems({QStringLiteral("По названию"), QStringLiteral("По ингредиенту")});
                side->addWidget(mode);
                category = new QComboBox;
                category->setObjectName("categoryFilter");
                category->addItem(QStringLiteral("Все категории"));
                for (int i = 0; i <= 4; ++i) category->addItem(gui::qstr(getCategoryName(static_cast<RecipeCategory>(i))));
                side->addWidget(category);
                auto* reset = button(QStringLiteral("Сбросить фильтры"), "quietButton");
                side->addWidget(reset);
                recipes = new QListWidget;
                recipes->setObjectName("recipeList");
                recipes->setWordWrap(true);
                recipes->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                recipes->setSpacing(5);
                side->addWidget(recipes, 1);
                auto* add = button(QStringLiteral("+ Новый рецепт"), "primaryButton");
                side->addWidget(add);
                side->addWidget(label(QStringLiteral("Поиск учитывает регистр букв.")));
                split->addWidget(sidebar);
                auto* tabs = new QTabWidget;
                tabs->setObjectName("mainTabs");
                split->addWidget(tabs);
                split->setSizes({330, 790});
                auto* recipePage = new QWidget;
                auto* recipeLayout = new QVBoxLayout(recipePage);
                recipeLayout->setContentsMargins(20, 18, 20, 18);
                auto* actions = new QHBoxLayout;
                actions->addWidget(label(QStringLiteral("На вашей кухне"), "sectionTitle"));
                actions->addStretch();
                edit = button(QStringLiteral("Изменить"));
                remove = button(QStringLiteral("Удалить"), "dangerButton");
                actions->addWidget(edit); actions->addWidget(remove);
                recipeLayout->addLayout(actions);
                detail = new QTextBrowser;
                detail->setOpenExternalLinks(false);
                recipeLayout->addWidget(detail, 1);
                tabs->addTab(recipePage, QStringLiteral("Рецепт"));
                auto* planPage = new QWidget;
                auto* planLayout = new QVBoxLayout(planPage);
                planLayout->setContentsMargins(20, 18, 20, 18);
                planLayout->setSpacing(14);
                planLayout->addWidget(label(QStringLiteral("Ваш план питания"), "sectionTitle"));
                auto* dateRow = new QHBoxLayout;
                date = button(QString());
                date->setObjectName("choosePlanDate");
                days = new QComboBox;
                days->setObjectName("planDays");
                dateRow->addWidget(date); dateRow->addWidget(days, 1);
                planLayout->addLayout(dateRow);
                auto* addRow = new QHBoxLayout;
                kind = new QComboBox;
                for (int i = 0; i < 4; ++i) kind->addItem(mealName(static_cast<MealType>(i)));
                addMeal = button(QStringLiteral("+ Добавить в меню"), "primaryButton");
                addRow->addWidget(kind, 1); addRow->addWidget(addMeal);
                planLayout->addLayout(addRow);
                planLayout->addWidget(label(QStringLiteral("В меню добавляется рецепт, выбранный в каталоге слева.")));
                planCount = label(QString()); planLayout->addWidget(planCount);
                auto* planSplit = new QSplitter(Qt::Horizontal);
                planSplit->setChildrenCollapsible(false);
                meals = new QListWidget;
                meals->setObjectName("mealList");
                meals->setWordWrap(true);
                meals->setMinimumWidth(180);
                plannedDetail = new QTextBrowser;
                planSplit->addWidget(meals); planSplit->addWidget(plannedDetail);
                planSplit->setSizes({230, 430});
                planLayout->addWidget(planSplit, 1);
                auto* planButtons = new QHBoxLayout;
                removeMeal = button(QStringLiteral("Убрать блюдо"));
                removeMeal->setObjectName("removeMeal");
                clearDay = button(QStringLiteral("Очистить день"), "dangerButton");
                planButtons->addWidget(removeMeal); planButtons->addWidget(clearDay); planButtons->addStretch();
                savePlan = button(QStringLiteral("Сохранить"), "primaryButton");
                savePlan->setObjectName("savePlan");
                planButtons->addWidget(savePlan);
                planLayout->addLayout(planButtons);
                saveState = label(QString());
                saveState->setObjectName("planSaveState");
                planLayout->addWidget(saveState);
                tabs->addTab(planPage, QStringLiteral("План питания"));
                statusBar()->setSizeGripEnabled(false);
                statusBar()->addPermanentWidget(label(QStringLiteral("Рецепты сохраняются сразу. План — по кнопке «Сохранить».")));

                connect(search, &QLineEdit::textChanged, this, [this] { guarded([this] { refreshRecipes(); }); });
                connect(mode, &QComboBox::currentIndexChanged, this, [this] { guarded([this] { refreshRecipes(); }); });
                connect(category, &QComboBox::currentIndexChanged, this, [this] { guarded([this] { refreshRecipes(); }); });
                connect(recipes, &QListWidget::currentRowChanged, this, [this] { showRecipe(); });
                connect(meals, &QListWidget::currentRowChanged, this, [this] { guarded([this] { showMeal(); }); });
                connect(reset, &QPushButton::clicked, this, [this] {
                    { QSignalBlocker first(search), second(category); search->clear(); category->setCurrentIndex(0); }
                    refreshRecipes();
                });
                connect(add, &QPushButton::clicked, this, [this] { guarded([this] { changeRecipe(false); }); });
                connect(edit, &QPushButton::clicked, this, [this] { guarded([this] { changeRecipe(true); }); });
                connect(remove, &QPushButton::clicked, this, [this] { guarded([this] {
                    const auto recipe = selectedRecipe(); if (!recipe) return;
                    if (QMessageBox::question(this, QStringLiteral("Удалить рецепт?"), QStringLiteral("Удалить «%1» из каталога? Блюда, уже добавленные в план, сохранятся.").arg(gui::qstr(recipe->getRecipeName()))) != QMessageBox::Yes) return;
                    persistRecipes([&] { manager.removeRecipeByName(recipe->getRecipeName()); }); refreshRecipes();
                }); });
                connect(date, &QPushButton::clicked, this, [this] { guarded([this] { chooseDate(); }); });
                connect(savePlan, &QPushButton::clicked, this, [this] { guarded([this] { storePlan(); }); });
                connect(days, &QComboBox::activated, this, [this](int index) {
                    if (!days->itemData(index).toString().isEmpty()) selectDate(QDate::fromString(days->itemData(index).toString(), Qt::ISODate));
                });
                connect(addMeal, &QPushButton::clicked, this, [this] { guarded([this] {
                    const auto recipe = selectedRecipe(); if (!recipe) return;
                    const auto value = selectedDate();
                    DayPlan day = plan.findDayByDate(value).value_or(DayPlan(value));
                    day.addMeal(Meal(static_cast<MealType>(kind->currentIndex()), *recipe));
                    if (!plan.updateDayByDate(value, day)) plan.addDay(day);
                    setPlanChanged(true); refreshPlan();
                }); });
                connect(removeMeal, &QPushButton::clicked, this, [this] { guarded([this] {
                    const int index = meals->currentRow();
                    const auto value = selectedDate(); const auto oldDay = plan.findDayByDate(value);
                    if (index < 0 || !oldDay) return;
                    DayPlan day(value);
                    for (size_t i = 0; i < oldDay->getMeals().size(); ++i) if (i != static_cast<size_t>(index)) day.addMeal(oldDay->getMeals()[i]);
                    if (day.getMeals().empty()) plan.removeDayByDate(value); else plan.updateDayByDate(value, day);
                    setPlanChanged(true); refreshPlan();
                }); });
                connect(clearDay, &QPushButton::clicked, this, [this] { guarded([this] {
                    if (QMessageBox::question(this, QStringLiteral("Очистить день?"), QStringLiteral("Убрать все блюда выбранного дня из плана?")) != QMessageBox::Yes) return;
                    plan.removeDayByDate(selectedDate()); setPlanChanged(true); refreshPlan();
                }); });
                refreshRecipes();
                if (!plan.findDayByDate(selectedDate()) && !plan.getDays().empty()) {
                    std::string latest;
                    for (const auto& day : plan.getDays()) latest = std::max(latest, day.getDate());
                    chosenDate = QDate::fromString(gui::qstr(latest), Qt::ISODate);
                }
                selectDate(chosenDate);
                setPlanChanged(false);
            }
        };

        const char* theme = R"QSS(
            QWidget { font-family: 'Segoe UI'; font-size: 14px; color: #233c32; }
            QMainWindow, QDialog { background: #f4f6f1; }
            QLabel { background: transparent; }
            QLabel#brand { font-size: 34px; font-weight: 700; color: #204d39; }
            QLabel#sectionTitle { font-size: 21px; font-weight: 600; }
            QLabel#subheading { font-size: 16px; font-weight: 600; }
            QLabel#muted { color: #78867d; font-size: 12px; }
            QLabel#badge { color: #54755b; background: #e4ecdf; border-radius: 12px; padding: 10px 15px; font-size: 11px; font-weight: 600; }
            QFrame#sidebar { background: #eaf0e5; border: 1px solid #e0e8da; border-radius: 16px; }
            QLineEdit, QComboBox, QSpinBox { background: white; border: 1px solid #dce5d8; border-radius: 8px; padding: 9px; selection-background-color: #d9e8d2; selection-color: #233c32; }
            QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QPlainTextEdit:focus { border: 1px solid #6c9573; }
            QComboBox::drop-down { border: none; width: 23px; }
            QComboBox QAbstractItemView { background: white; selection-background-color: #e2eddb; selection-color: #233c32; }
            QCalendarWidget { background: #f4f6f1; color: #233c32; }
            QCalendarWidget QWidget#qt_calendar_navigationbar { background: #eaf0e5; border-radius: 8px; }
            QCalendarWidget QToolButton { background: transparent; color: #233c32; border: none; border-radius: 6px; padding: 8px; }
            QCalendarWidget QToolButton:hover { background: #ccddbf; }
            QCalendarWidget QMenu { background: white; color: #233c32; border: 1px solid #dce5d8; }
            QCalendarWidget QMenu::item:selected { background: #e2eddb; color: #233c32; }
            QCalendarWidget QAbstractItemView { background: white; alternate-background-color: #f4f6f1; color: #233c32; selection-background-color: #3c674b; selection-color: white; border: 1px solid #dce5d8; outline: none; }
            QListWidget { background: transparent; border: none; outline: none; }
            QListWidget::item { border-radius: 10px; padding: 9px; margin: 2px 0; background: #f8faf5; }
            QListWidget::item:hover { background: #e1eadb; }
            QListWidget::item:selected { background: #ccddbf; color: #20432d; }
            QPushButton { background: white; border: 1px solid #d7e1d2; border-radius: 8px; padding: 10px 15px; font-weight: 600; }
            QPushButton:hover { background: #edf3e7; border-color: #9eb598; }
            QPushButton:pressed { background: #dbe8d2; }
            QPushButton#primaryButton, QPushButton#savePlan { background: #3c674b; border-color: #3c674b; color: white; }
            QPushButton#primaryButton:hover, QPushButton#savePlan:hover { background: #2e553c; }
            QPushButton#quietButton { background: transparent; border: none; color: #60755f; }
            QPushButton#dangerButton { color: #a25b51; background: #fffaf7; border-color: #eeded8; }
            QPushButton:disabled, QPushButton#primaryButton:disabled, QPushButton#savePlan:disabled, QPushButton#dangerButton:disabled { background: #eef0eb; color: #a6aea5; border-color: #e3e7df; }
            QTabWidget::pane { background: white; border: 1px solid #e1e7dd; border-radius: 12px; top: -1px; }
            QTabBar::tab { background: #e9eee4; color: #71816e; border: none; padding: 12px 25px; margin-right: 5px; border-top-left-radius: 9px; border-top-right-radius: 9px; font-weight: 600; }
            QTabBar::tab:selected { background: white; color: #2e583d; }
            QTextBrowser, QPlainTextEdit { background: white; border: 1px solid #e8ede4; border-radius: 10px; padding: 12px; }
            QScrollBar:vertical { background: transparent; width: 9px; margin: 2px; }
            QScrollBar::handle:vertical { background: #c4d2be; border-radius: 3px; min-height: 28px; }
            QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
            QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }
            QTableWidget { background: white; alternate-background-color: #f6f8f2; border: 1px solid #dfe7da; border-radius: 8px; gridline-color: #edf0e9; selection-background-color: #deebd5; selection-color: #233c32; }
            QHeaderView::section { background: #e9f0e2; color: #526950; padding: 10px; border: none; font-weight: 600; }
            QStatusBar { background: #f4f6f1; color: #75816f; }
            QStatusBar::item { border: none; }
            QSplitter::handle { background: transparent; width: 18px; }
        )QSS";
    }

    int runGui(RecipeManager& manager, MealPLan& plan, const std::string& filename) {
        int argc = 1;
        char name[] = "MealPlanner";
        char* argv[] = {name, nullptr};
        QApplication application(argc, argv);
        application.setApplicationName(QStringLiteral("Рецептник"));
        application.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
        application.setStyleSheet(QString::fromUtf8(theme));
        Window window(manager, plan, filename);
        const auto available = application.primaryScreen()->availableGeometry();
        window.resize(std::min(1180, available.width() - 30), std::min(820, available.height() - 50));
#ifdef _WIN32
        FreeConsole();
#endif
        window.show();
        return application.exec();
    }
}
