#include "recipe_card.h"

#include <QCursor>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QVBoxLayout>

RecipeCard::RecipeCard(const Recipe &recipe, QWidget *parent)
    : QFrame(parent), recipeId(recipe.id) {
  setupUI(recipe);

  setObjectName("recipeCard");
  setFrameShape(QFrame::StyledPanel);

  setCursor(Qt::PointingHandCursor);

  setStyleSheet("#recipeCard {"
                "   border: 1px solid #555;"
                "   border-radius: 8px;"
                "   background-color: #303030;"
                "}"
                "#recipeCard:hover {"
                "   border: 1px solid #3584e4;"
                "   background-color: #383838;"
                "}");
}

void RecipeCard::setupUI(const Recipe &recipe) {
  auto *layout = new QVBoxLayout(this);

  layout->setSpacing(8);
  layout->setContentsMargins(12, 12, 12, 12);

  auto *name = new QLabel(recipe.name);

  name->setStyleSheet("font-size: 16px;"
                      "font-weight: bold;"
                      "border: none;"
                      "background: transparent;");

  auto *description = new QLabel(recipe.description);

  description->setWordWrap(true);

  description->setStyleSheet("border: none;"
                             "background: transparent;");

  auto *category = new QLabel(recipe.category);

  category->setStyleSheet("font-size: 11px;"
                          "color: #999;"
                          "border: none;"
                          "background: transparent;");

  layout->addWidget(name);
  layout->addWidget(description);
  layout->addStretch();
  layout->addWidget(category);

  setMinimumSize(180, 140);
}

void RecipeCard::mousePressEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    pressed = true;
    event->accept();
    return;
  }

  QFrame::mousePressEvent(event);
}

void RecipeCard::mouseReleaseEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton && pressed) {
    pressed = false;

    if (rect().contains(event->pos())) {
      emit clicked(recipeId);
    }

    event->accept();
    return;
  }

  QFrame::mouseReleaseEvent(event);
}

void RecipeCard::enterEvent(QEnterEvent *event) {
  setCursor(Qt::PointingHandCursor);
  QFrame::enterEvent(event);
}

void RecipeCard::leaveEvent(QEvent *event) {
  pressed = false;
  QFrame::leaveEvent(event);
}