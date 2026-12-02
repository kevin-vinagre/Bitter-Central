#include "recipe_loader.h"

#include <yaml-cpp/yaml.h>

#include <QDebug>
#include <QDirIterator>

QList<Recipe> RecipeLoader::load(const QString &directory) const {
  QList<Recipe> recipes;

  QDirIterator iterator(directory, QStringList() << "*.yaml" << "*.yml",
                        QDir::Files, QDirIterator::Subdirectories);

  while (iterator.hasNext()) {
    const QString filePath = iterator.next();

    try {
      recipes.append(loadFile(filePath));
    } catch (const std::exception &e) {
      qWarning() << "Erro ao carregar receita:" << filePath << e.what();
    }
  }

  return recipes;
}

Recipe RecipeLoader::loadFile(const QString &filePath) const {
  YAML::Node yaml = YAML::LoadFile(filePath.toStdString());

  const YAML::Node application = yaml["application"];

  if (!application)
    throw std::runtime_error("Campo application não encontrado");

  Recipe recipe;

  recipe.id = QString::fromStdString(application["id"].as<std::string>());

  recipe.name = QString::fromStdString(application["name"].as<std::string>());

  recipe.description =
      QString::fromStdString(application["description"].as<std::string>(""));

  recipe.category =
      QString::fromStdString(application["category"].as<std::string>());

  recipe.version =
      QString::fromStdString(application["version"].as<std::string>("latest"));

  recipe.icon = QString::fromStdString(application["icon"].as<std::string>(""));

  const YAML::Node platforms = yaml["compatibility"]["platforms"];

  if (platforms) {
    for (const auto &platform : platforms) {
      recipe.compatiblePlatforms.append(
          QString::fromStdString(platform.as<std::string>()));
    }
  }

  return recipe;
}