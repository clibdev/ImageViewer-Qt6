#pragma once

#include "ImageViewer.hpp"
#include <iostream>

class MainWindow : public QMainWindow {
  Q_OBJECT

  static constexpr qreal SCALE_FACTOR = 0.90;

public:
  MainWindow();
  ~MainWindow() = default;

public slots:
  void openImage();

  void settingChangedBackgroundColor(const QColor& color);

protected:
  void resizeEvent(QResizeEvent* event) override;
  void mouseDoubleClickEvent(QMouseEvent *event) override;

signals:
  void resetImageFilePaths();
  void loadImage(const QString &imagePath);

private:
  qreal getScaleFactor() const;

  QLabel canvasLabel;

  bool m_sidebarVisible{false};
  ImageViewer *imageViewer;

  QWidget* m_toolbarWidget;

  QIcon m_leftArrowIcon;
  QPushButton *m_leftArrowButton;

  QIcon m_rightArrowIcon;
  QPushButton *m_rightArrowButton;

  QWidget * m_centralWidget;
  std::atomic<bool> m_fullScreen{false};
};