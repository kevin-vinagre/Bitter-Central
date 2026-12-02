#ifndef CATEGORY_SERVICE_H
#define CATEGORY_SERVICE_H

#include "../../recipes/models/recipe.h"

#include <QList>
#include <QStringList>

class CategoryService {
public:
  QStringList getCategories(const QList<Recipe> &recipes) const;
};

#endif