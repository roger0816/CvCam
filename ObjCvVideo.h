#pragma once
#include <QObject>
#include <QTimer>
#include <opencv2/opencv.hpp>

class ObjCvVideo : public QObject
{
    Q_OBJECT
public:
    explicit ObjCvVideo(QObject *parent = nullptr);
    ~ObjCvVideo();

    // 開啟攝影機或 RTSP 串流
    bool open(int index = 0);
    bool open(const QString &rtspUrl);
    bool openAuto(const QString &input);

    // 可在開啟後調整影像大小
    void resize(int width, int height);

    void close();
    bool isOpened() const;

    // 啟動擷取（可指定 FPS）
    void start(double fps = 30.0);
    void stop();

    cv::Mat currentFrame() const;

signals:
    void frameReady(const cv::Mat &frame);
    void cameraError(const QString &msg);

private slots:
    void captureFrame();

private:
    cv::VideoCapture cap;
    QTimer timer;
    cv::Mat lastFrame;
    bool usingRtsp = false;
    QString currentUrl;
    int frameWidth = 640;
    int frameHeight = 480;
};
