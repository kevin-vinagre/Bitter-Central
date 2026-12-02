
#include "platform_detector.h"

#include <QDebug>
#include <QFile>
#include <QStandardPaths>
#include <QSysInfo>

PlatformInfo PlatformDetector::detect() {
  PlatformInfo info;

  info.architecture = QSysInfo::currentCpuArchitecture();

  QString kernel = QSysInfo::kernelType().toLower();

  if (kernel == "windows") {
    info.operatingSystem = "windows";
    info.distribution = "windows";
    info.version = QSysInfo::productVersion();

    if (!QStandardPaths::findExecutable("winget").isEmpty())
      info.packageManager = "winget";
  } else if (kernel == "linux") {
    info.operatingSystem = "linux";

    info.distribution = QSysInfo::productType();

    info.version = QSysInfo::productVersion();

    if (!QStandardPaths::findExecutable("dnf").isEmpty())
      info.packageManager = "dnf";

    else if (!QStandardPaths::findExecutable("apt-get").isEmpty())
      info.packageManager = "apt";

    else if (!QStandardPaths::findExecutable("pacman").isEmpty())
      info.packageManager = "pacman";
  }

  return info;
}
