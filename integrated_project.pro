QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# 添加子目录到头文件搜索路径
INCLUDEPATH += \
    $$PWD/camera/inc \
    $$PWD/gpio/inc   \
    $$PWD/hx711/inc

SOURCES += \
    integrated_main.cpp \
    integrated_mainwindow.cpp \
    camera/src/camera_display.cpp \
    camera/src/camera_view.cpp \
    hx711/src/hx711.cpp \
    gpio/src/gpio_input.cpp \
    gpio/src/gpio_output.cpp

HEADERS += \
    integrated_mainwindow.h \
    camera/inc/camera_config.hpp \
    camera/inc/camera_display.h \
    camera/inc/camera_view.h \
    camera/inc/yuyv_to_rgb.h \
    hx711/inc/hx711.h \
    hx711/inc/hx711_config.hpp \
    gpio/inc/gpio_input.h \
    gpio/inc/gpio_output.h

FORMS += \
    integrated_mainwindow.ui

# GPIO lib for HX711
LIBS += -lgpiod

# 指定构建目录
DESTDIR = $$PWD/build

# 中间文件也放到 build 目录
OBJECTS_DIR = $$DESTDIR/.obj
MOC_DIR = $$DESTDIR/.moc
RCC_DIR = $$DESTDIR/.rcc
UI_DIR = $$DESTDIR/.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
