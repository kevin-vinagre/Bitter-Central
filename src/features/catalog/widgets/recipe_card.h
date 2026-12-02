#ifndef RECIPE_CARD_H
#define RECIPE_CARD_H

#include "../../recipes/models/recipe.h"

#include <QFrame>

class QLabel;
class QMouseEvent;

class RecipeCard : public QFrame {
  Q_OBJECT

public:
  explicit RecipeCard(const Recipe &recipe, QWidget *parent = nullptr);

signals:
  void clicked(const QString &recipeId);

protected:
  void mousePressEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;
  void enterEvent(QEnterEvent *event) override;
  void leaveEvent(QEvent *event) override;

private:
  QString recipeId;
  bool pressed = false;

  void setupUI(const Recipe &recipe);
};

#endif