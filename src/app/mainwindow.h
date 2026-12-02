
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "../features/recipes/models/recipe.h"
#include "../features/recipes/repositories/recipe_repository.h"

#include "../core/platform_info.h"
#include <QList>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(const PlatformInfo &platform, QWidget *parent = nullptr);

  ~MainWindow();

private:
  Ui::MainWindow *ui;

  void updatePlatformLogo(const PlatformInfo &platform);

  QList<Recipe> recipes;

  void loadRecipes();
  void buildCategoryTabs();

  QWidget *createCategoryPage(const QString &category);
};

#endif
