#include "MainWindow.hpp"

MainWindow::MainWindow() {
  qputenv("QT_QPA_FONTDIR", QLibraryInfo::path(QLibraryInfo::LibrariesPath).toUtf8());
  QFontDatabase::addApplicationFont(":/font/OpenSans-Regular.ttf");
  QApplication::setFont(QFont("Open Sans"));

  // Create a fixed-size QPixmap on startup
  QRect primaryScreenGeometry = QApplication::primaryScreen()->geometry();
  setGeometry(primaryScreenGeometry);

  // Create a imageViewer to display the image
  imageViewer = new ImageViewer(this);

  m_centralWidget = new QWidget(this);
  auto vstackLayout = new QVBoxLayout();
  vstackLayout->addWidget(imageViewer);
  m_centralWidget->setLayout(vstackLayout);

  auto savedColor = QRect(25, 25, 25, 255);
  auto r = savedColor.x();
  auto g = savedColor.y();
  auto b = savedColor.width();
  auto a = savedColor.height();
  settingChangedBackgroundColor(QColor(r, g, b, a));

  setCentralWidget(m_centralWidget);

  openImage();
}

void MainWindow::openImage() {
  QString imagePath = "./test.png";

  QImageReader imageReader(imagePath);
  imageReader.setAllocationLimit(0);
  imageReader.setAutoTransform(true);

  QImage image = imageReader.read();

  imageViewer->setPixmap(QPixmap::fromImage(image), width() * getScaleFactor(),
                         height() * getScaleFactor());
}

void MainWindow::resizeEvent(QResizeEvent *event) {
  auto desiredWidth = width() * getScaleFactor();
  auto desiredHeight = height() * getScaleFactor();
  imageViewer->resize(desiredWidth, desiredHeight);

  QMainWindow::resizeEvent(event);
}

void MainWindow::mouseDoubleClickEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    auto desiredWidth = width() * getScaleFactor();
    auto desiredHeight = height() * getScaleFactor();
    imageViewer->resize(desiredWidth, desiredHeight);
  }

  QMainWindow::mouseDoubleClickEvent(event);
}

qreal MainWindow::getScaleFactor() const { return 1; }

void MainWindow::settingChangedBackgroundColor(const QColor &color) {
  QString styleSheet =
      QString("background-color: %1; padding: 0px;").arg(color.name());
  m_centralWidget->setStyleSheet(styleSheet);
}
