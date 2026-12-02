#include "category_service.h"

QStringList CategoryService::getCategories(const QList<Recipe> &recipes) const {
  QStringList categories;

  for (const Recipe &recipe : recipes) {
    if (!recipe.category.isEmpty() && !categories.contains(recipe.category)) {
      categories.append(recipe.category);
    }
  }

  categories.sort(Qt::CaseInsensitive);

  return categories;
}