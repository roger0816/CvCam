QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# 解決 msvc版本 中文顯示問題
win32-msvc*:QMAKE_CXXFLAGS += /utf-8



# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ObjCvVideo.cpp \
    WidgetCvVideo.cpp \
    main.cpp \
    widget.cpp

HEADERS += \
    ObjCvVideo.h \
    WidgetCvVideo.h \
    widget.h

FORMS += \
    widget.ui





OPENCV_INC = C:/work/OpenCV-MinGW-Build/include
OPENCV_LIB = C:/work/OpenCV-MinGW-Build/x64/mingw/lib

INCLUDEPATH += $$OPENCV_INC
LIBS += -L$$OPENCV_LIB \
    -lopencv_core452 \
    -lopencv_imgproc452 \
    -lopencv_highgui452 \
    -lopencv_imgcodecs452 \
    -lopencv_videoio452



