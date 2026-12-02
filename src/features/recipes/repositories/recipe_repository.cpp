#include "recipe_repository.h"

RecipeRepository::RecipeRepository(const QString &directory)
    : directory(directory) {}

QList<Recipe> RecipeRepository::getAll() const {
  return loader.load(directory);
}