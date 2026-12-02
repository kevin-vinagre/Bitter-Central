#ifndef RECIPE_LOADER_H
#define RECIPE_LOADER_H

#include "../models/recipe.h"

#include <QList>
#include <QString>

class RecipeLoader {
public:
  QList<Recipe> load(const QString &directory) const;

private:
  Recipe loadFile(const QString &filePath) const;
};

#endif