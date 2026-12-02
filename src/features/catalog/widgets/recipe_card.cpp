#include "recipe_card.h"

#include <QCursor>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPixmap>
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

  layout->setSpacing(6);
  layout->setContentsMargins(12, 12, 12, 12);

  // Ícone
  auto *icon = new QLabel(this);
  icon->setFixedSize(64, 64);
  icon->setAlignment(Qt::AlignCenter);
  icon->setScaledContents(false);

  QPixmap pixmap(recipe.icon);

  if (!pixmap.isNull()) {
    icon->setPixmap(pixmap.scaled(icon->size(), Qt::KeepAspectRatio,
                                  Qt::SmoothTransformation));
  }

  icon->setStyleSheet("border: none;"
                      "background: transparent;");

  // Nome
  auto *name = new QLabel(recipe.name, this);
  name->setWordWrap(true);
  name->setAlignment(Qt::AlignCenter);
  name->setStyleSheet("font-size: 15px;"
                      "font-weight: bold;"
                      "border: none;"
                      "background: transparent;");

  // Descrição
  auto *description = new QLabel(recipe.description, this);
  description->setWordWrap(true);
  description->setAlignment(Qt::AlignCenter);
  description->setMaximumHeight(40);
  description->setStyleSheet("font-size: 11px;"
                             "border: none;"
                             "background: transparent;");

  // Categoria
  auto *category = new QLabel(recipe.category, this);
  category->setAlignment(Qt::AlignCenter);
  category->setStyleSheet("font-size: 10px;"
                          "color: #999;"
                          "border: none;"
                          "background: transparent;");

  layout->addWidget(icon, 0, Qt::AlignHCenter);
  layout->addWidget(name);
  layout->addWidget(description);
  layout->addStretch();
  layout->addWidget(category);

  setFixedSize(180, 190);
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