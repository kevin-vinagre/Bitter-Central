#include "app/mainwindow.h"
#include "core/platform_detector.h"
#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);

  PlatformInfo platform = PlatformDetector::detect();

  MainWindow w(platform);
  w.show();

  return a.exec();
}
