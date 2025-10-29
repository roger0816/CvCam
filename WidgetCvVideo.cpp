#include "WidgetCvVideo.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QResizeEvent>
#include <QDebug>
#include <opencv2/opencv.hpp>

WidgetCvVideo::WidgetCvVideo(QWidget *parent)
    : QWidget(parent),
      display(new QLabel(this))
{
    display->setAlignment(Qt::AlignCenter);
    display->setStyleSheet("background-color: black;");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(display);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);

    connect(&video, &ObjCvVideo::frameReady,
            this, &WidgetCvVideo::onFrameReady);
    connect(&video, &ObjCvVideo::cameraError,
            this, &WidgetCvVideo::onCameraError);
}

WidgetCvVideo::~WidgetCvVideo()
{
    video.stop();
}

bool WidgetCvVideo::open(int index)
{
    return video.open(index);
}

bool WidgetCvVideo::open(const QString &rtspUrl)
{
    return video.open(rtspUrl);
}

bool WidgetCvVideo::openAuto(const QString &input)
{
    return video.openAuto(input);
}

void WidgetCvVideo::start(double fps)
{
    video.start(fps);
}

void WidgetCvVideo::stop()
{
    video.stop();
}

void WidgetCvVideo::resizeCamera(int width, int height)
{
    video.resize(width, height);
    qDebug() << "Camera capture resized to:" << width << "x" << height;
}

cv::Mat WidgetCvVideo::currentFrame() const
{
    return video.currentFrame();
}

void WidgetCvVideo::onFrameReady(const cv::Mat &frame)
{
    if (frame.empty()) return;

    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);

    QImage qimg((const uchar*)rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888);
    QPixmap pix = QPixmap::fromImage(qimg)
                      .scaled(display->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);

    display->setPixmap(pix);
}

void WidgetCvVideo::onCameraError(const QString &msg)
{
    display->setText("⚠️ " + msg);
}

void WidgetCvVideo::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    display->resize(event->size());
}
