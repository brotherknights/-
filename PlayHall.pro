QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ckernel.cpp \
    fiveinlinezone.cpp \
    loginedialog.cpp \
    main.cpp \
    maindialog.cpp \
    roomdialog.cpp \
    roomeitem.cpp

HEADERS += \
    ckernel.h \
    fiveinlinezone.h \
    loginedialog.h \
    maindialog.h \
    roomdialog.h \
    roomeitem.h

FORMS += \
    fiveinlinezone.ui \
    loginedialog.ui \
    maindialog.ui \
    roomdialog.ui \
    roomeitem.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

include(./netapi/netapi.pri)
include(./md5/md5.pri)
include(./wuziqi/fiveinline.pri)
include(./Snake/Snake.pri)
include(./Plane/PlaneGame.pri)
INCLUDEPATH +=./netapi/net
INCLUDEPATH +=./netapi/mediator
INCLUDEPATH +=./md5/
INCLUDEPATH +=./fiveinline/
INCLUDEPATH +=./Snake/
INCLUDEPATH +=./Plane/

RESOURCES += \
    resource.qrc

