#include "ObjCvVideo.h"
#include <QDebug>
#include <windows.h>

ObjCvVideo::ObjCvVideo(QObject *parent)
    : QObject(parent)
{
  //  SetDllDirectory(L"C:\\opencv\\build\\x64\\vc16\\bin");

}

ObjCvVideo::~ObjCvVideo()
{
    stop();
    close();
}

bool ObjCvVideo::open(int index)
{
    usingRtsp = false;
    currentUrl.clear();

    if (cap.isOpened())
        cap.release();

    if (!cap.open(index)) {
        emit cameraError(QString("無法開啟攝影機 index: %1").arg(index));
        return false;
    }

    cap.set(cv::CAP_PROP_FRAME_WIDTH, frameWidth);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, frameHeight);

    qDebug() << "Camera opened (index:" << index << ")"
             << frameWidth << "x" << frameHeight;
    return true;
}

bool ObjCvVideo::open(const QString &rtspUrl)
{
    usingRtsp = true;
    currentUrl = rtspUrl;

     //   qDebug() << "Backend:" << cap.getBackendName().c_str();
    if (cap.isOpened())
        cap.release();

    if (!cap.open(rtspUrl.toStdString())) {
        emit cameraError(QString("無法開啟 RTSP 串流: %1").arg(rtspUrl));
        return false;
    }

    // 嘗試套用目前設定的大小（可能不被所有 RTSP 支援）
    cap.set(cv::CAP_PROP_FRAME_WIDTH, frameWidth);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, frameHeight);

    qDebug() << "RTSP stream opened:" << rtspUrl
             << "(" << frameWidth << "x" << frameHeight << ")";
    return true;
}

bool ObjCvVideo::openAuto(const QString &input)
{
    bool ok;
    int index = input.toInt(&ok);
    if (ok)
        return open(index);
    else
        return open(input);
}

void ObjCvVideo::resize(int width, int height)
{
    frameWidth = width;
    frameHeight = height;

    if (cap.isOpened()) {
        cap.set(cv::CAP_PROP_FRAME_WIDTH, frameWidth);
        cap.set(cv::CAP_PROP_FRAME_HEIGHT, frameHeight);
        qDebug() << "Camera resized to:" << frameWidth << "x" << frameHeight;
    } else {
        qDebug() << "Set default resolution:" << frameWidth << "x" << frameHeight;
    }
}

void ObjCvVideo::close()
{
    if (cap.isOpened())
        cap.release();
}

bool ObjCvVideo::isOpened() const
{
    return cap.isOpened();
}

void ObjCvVideo::start(double fps)
{
    if (!cap.isOpened()) {
        emit cameraError("未開啟攝影機或串流，無法 start()");
        return;
    }

    if (fps <= 0.0)
        fps = 30.0;

    int intervalMs = static_cast<int>(1000.0 / fps);
    connect(&timer, &QTimer::timeout, this, &ObjCvVideo::captureFrame, Qt::UniqueConnection);
    timer.start(intervalMs);

    qDebug() << (usingRtsp ? "RTSP" : "Camera") << "started at"
             << fps << "fps (" << intervalMs << "ms)"
             << frameWidth << "x" << frameHeight;
}

void ObjCvVideo::stop()
{
    timer.stop();
}

void ObjCvVideo::captureFrame()
{
    if (!cap.isOpened()) return;

    cv::Mat frame;
    if (!cap.read(frame)) {
        emit cameraError("影像讀取失敗（可能串流中斷）");
        stop();
        return;
    }

    lastFrame = frame.clone();
    emit frameReady(lastFrame);
}

cv::Mat ObjCvVideo::currentFrame() const
{
    return lastFrame.clone();
}
