#include "ImageViewer.hpp"

ImageViewer::ImageViewer(QWidget *parent) : QGraphicsView(parent) {
  setScene(&m_scene);
  m_scene.addItem(&m_item);
  setDragMode(ScrollHandDrag);
  setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  setResizeAnchor(AnchorViewCenter);
  setStyleSheet("background: transparent;");
}

void ImageViewer::setPixmap(const QPixmap &pixmap, int desiredWidth,
                            int desiredHeight) {
  // Reset transformation before setting the new pixmap
  m_item.resetTransform();

  // Set the QGraphicsPixmapItem's pixmap
  m_item.setPixmap(pixmap);

  // Enable smooth transformation by setting interpolation mode
  m_item.setTransformationMode(Qt::SmoothTransformation);

  // Calculate the scale factors to achieve the desired width and height while
  // maintaining aspect ratio
  if (pixmap.width() > desiredWidth || pixmap.height() > desiredHeight) {
    qreal scaleFactorWidth = static_cast<qreal>(desiredWidth) / pixmap.width();
    qreal scaleFactorHeight =
        static_cast<qreal>(desiredHeight) / pixmap.height();
    qreal scaleFactor = qMin(scaleFactorWidth, scaleFactorHeight);

    // Scale the QGraphicsPixmapItem
    resetTransform();
    scale(scaleFactor, scaleFactor);
  } else {
    resetTransform();
  }

  // Center the QGraphicsPixmapItem in the window
  auto offset = -QRectF(pixmap.rect()).center();
  m_item.setOffset(offset);

  // Set the scene rect
  m_scene.setSceneRect(-pixmap.width() / 2.0, -pixmap.height() / 2.0,
                       pixmap.width(), pixmap.height());
}

QPixmap ImageViewer::pixmap() const { return m_item.pixmap(); }

void ImageViewer::resize(int desiredWidth, int desiredHeight) {
  const auto &pixmap = m_item.pixmap();

  if (pixmap.width() > desiredWidth || pixmap.height() > desiredHeight) {
    qreal scaleFactorWidth = static_cast<qreal>(desiredWidth) / pixmap.width();
    qreal scaleFactorHeight =
        static_cast<qreal>(desiredHeight) / pixmap.height();
    qreal scaleFactor = qMin(scaleFactorWidth, scaleFactorHeight);
    resetTransform();
    scale(scaleFactor, scaleFactor);
  } else {
    resetTransform();
  }

  // Center the QGraphicsPixmapItem in the window
  auto offset = -QRectF(pixmap.rect()).center();
  m_item.setOffset(offset);

  // Set the scene rect
  m_scene.setSceneRect(-pixmap.width() / 2.0, -pixmap.height() / 2.0,
                       pixmap.width(), pixmap.height());
}

bool ImageViewer::event(QEvent *event) {
  if (event->type() == QEvent::Wheel) {
    wheelEvent(static_cast<QWheelEvent *>(event));
    return true;
  } else {
    return QGraphicsView::event(event);
  }
}

void ImageViewer::wheelEvent(QWheelEvent *event) {
  if (event->angleDelta().y() > 0) {
    scale(ZOOM_IN_SCALE, ZOOM_IN_SCALE);
  } else {
    scale(ZOOM_OUT_SCALE, ZOOM_OUT_SCALE);
  }

  QGraphicsView::wheelEvent(event);
}

void ImageViewer::keyPressEvent(QKeyEvent *event) {
  if (parentWidget()) {
    QApplication::sendEvent(parentWidget(), event);
  }
}