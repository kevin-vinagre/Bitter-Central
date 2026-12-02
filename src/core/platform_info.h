
#ifndef PLATFORM_INFO_H
#define PLATFORM_INFO_H

#include <QString>

struct PlatformInfo {
  QString operatingSystem;
  QString distribution;
  QString version;
  QString architecture;
  QString packageManager;

  bool isWindows() const { return operatingSystem == "windows"; }

  bool isLinux() const { return operatingSystem == "linux"; }
};

#endif
