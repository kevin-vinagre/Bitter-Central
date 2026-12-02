#ifndef RECIPE_H
#define RECIPE_H

#include <QString>
#include <QStringList>

struct Recipe {
  QString id;
  QString name;
  QString description;
  QString category;
  QString icon;
  QString version;

  QStringList compatiblePlatforms;
};

#endif