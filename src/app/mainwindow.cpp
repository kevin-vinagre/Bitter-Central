#include "../features/catalog/services/category_service.h"
#include "../features/catalog/widgets/recipe_card.h"

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>
#include <QPixmap>

#include <QGridLayout>
#include <QScrollArea>
#include <QWidget>

MainWindow::MainWindow(const PlatformInfo &platform, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
  setWindowTitle("Bitter Central");
  loadRecipes();
  buildCategoryTabs();

  updatePlatformLogo(platform);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::updatePlatformLogo(const PlatformInfo &platform) {
  QString imagePath;

  if (platform.isWindows()) {
    imagePath = ":/images/windows.png";
  } else if (platform.distribution == "ubuntu") {
    imagePath = ":/images/ubuntu.png";
  } else if (platform.distribution == "fedora" ||
             platform.distribution == "nobara") {
    imagePath = ":/images/fedora.png";
  } else {
    imagePath = ":/images/linux.png";
  }

  QPixmap pixmap(imagePath);

  if (pixmap.isNull()) {
    qWarning() << "Não foi possível carregar:" << imagePath;
    return;
  }

  ui->platform_logo->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

  ui->platform_logo->setPixmap(
      pixmap.scaled(42, 42, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void MainWindow::loadRecipes() {
  RecipeRepository repository("recipes");

  recipes = repository.getAll();

  qDebug() << "Receitas carregadas:" << recipes.size();
}
void MainWindow::buildCategoryTabs() {
  ui->categoryTabs->clear();

  ui->categoryTabs->addTab(createCategoryPage("all"), "Todos");

  CategoryService categoryService;

  const QStringList categories = categoryService.getCategories(recipes);

  for (const QString &category : categories) {
    ui->categoryTabs->addTab(createCategoryPage(category), category);
  }
}

QWidget *MainWindow::createCategoryPage(const QString &category) {
  auto *scrollArea = new QScrollArea();

  scrollArea->setWidgetResizable(true);
  scrollArea->setFrameShape(QFrame::NoFrame);

  auto *container = new QWidget();

  auto *grid = new QGridLayout(container);

  grid->setSpacing(15);
  grid->setContentsMargins(15, 15, 15, 15);
  grid->setAlignment(Qt::AlignTop | Qt::AlignLeft);

  const int columns = 3;

  int position = 0;

  for (const Recipe &recipe : recipes) {
    if (category != "all" && recipe.category != category) {
      continue;
    }

    auto *card = new RecipeCard(recipe);

    const int row = position / columns;
    const int column = position % columns;

    grid->addWidget(card, row, column);

    position++;
  }

  scrollArea->setWidget(container);

  return scrollArea;
}
