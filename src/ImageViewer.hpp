#pragma once

#include <QtWidgets>

class ImageViewer : public QGraphicsView {
  Q_OBJECT
  
  QGraphicsScene m_scene;
  QGraphicsPixmapItem m_item;

  static constexpr inline qreal ZOOM_IN_SCALE = 1.04;
  static constexpr inline qreal ZOOM_OUT_SCALE = 0.96;

public:
  ImageViewer(QWidget *parent = nullptr);
  void setPixmap(const QPixmap &pixmap, int desiredWidth, int desiredHeight);
  QPixmap pixmap() const;
  void resize(int desiredWidth, int desiredHeight);

protected:
  bool event(QEvent *event) override;
  void wheelEvent(QWheelEvent *event) override;
  void keyPressEvent(QKeyEvent *event) override;
};
