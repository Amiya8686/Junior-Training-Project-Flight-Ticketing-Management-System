QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    TicketInfoFillingWindow.cpp \
    TicketPayWindow.cpp \
    TicketQueryWindow.cpp \
    accountmanagement.cpp \
    log_in.cpp \
    main.cpp \
    newswindow.cpp \
    servicehall.cpp \
    severicehallpaywindow.cpp \
    sign_in.cpp \
    ticketrecordwindow.cpp

HEADERS += \
    TicketInfoFillingWindow.h \
    TicketPayWindow.h \
    TicketQueryWindow.h \
    accountmanagement.h \
    log_in.h \
    newswindow.h \
    servicehall.h \
    severicehallpaywindow.h \
    sign_in.h \
    ticketrecordwindow.h

FORMS += \
    TicketInfoFillingWindow.ui \
    TicketPayWindow.ui \
    TicketQueryWindow.ui \
    accountmanagement.ui \
    log_in.ui \
    newswindow.ui \
    servicehall.ui \
    severicehallpaywindow.ui \
    sign_in.ui \
    ticketrecordwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Resource.qrc
