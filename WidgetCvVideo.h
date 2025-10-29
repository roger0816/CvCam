#pragma once
#include <QWidget>
#include "ObjCvVideo.h"

class QLabel;

class WidgetCvVideo : public QWidget
{
    Q_OBJECT
public:
    explicit WidgetCvVideo(QWidget *parent = nullptr);
    ~WidgetCvVideo();

    bool open(int index = 0);
    bool open(const QString &rtspUrl);
    bool openAuto(const QString &input);

    void start(double fps = 30.0);
    void stop();

    // ✅ 專用於鏡頭解析度調整
    void resizeCamera(int width, int height);

    cv::Mat currentFrame() const;

private slots:
    void onFrameReady(const cv::Mat &frame);
    void onCameraError(const QString &msg);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    QLabel *display;
    ObjCvVideo video;
};
