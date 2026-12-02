#ifndef RECIPE_REPOSITORY_H
#define RECIPE_REPOSITORY_H

#include "../models/recipe.h"
#include "../services/recipe_loader.h"

#include <QList>
#include <QString>

class RecipeRepository {
public:
  explicit RecipeRepository(const QString &directory);

  QList<Recipe> getAll() const;

private:
  QString directory;
  RecipeLoader loader;
};

#endif