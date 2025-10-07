QT       += core gui
QT += sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

TEMPLATE = app #Delete this when you don't need console

CONFIG += console #Delete this when you don't need console


SOURCES += \
    addCollege.cpp \
    addSouvenir.cpp \
    adminWindow.cpp \
    college.cpp \
    collegeManager.cpp \
    databaseManager.cpp \
    login.cpp \
    main.cpp \
    mainWindow.cpp \
    progress.cpp \
    souvenir.cpp \
    sqlite/sqlite3.c \
    summary.cpp

HEADERS += \
    addCollege.h \
    addSouvenir.h \
    adminWindow.h \
    college.h \
    collegeManager.h \
    databaseManager.h \
    login.h \
    mainWindow.h \
    progress.h \
    souvenir.h \
    sqlite/sqlite3.h \
    summary.h

FORMS += \
    addCollege.ui \
    addSouvenir.ui \
    adminWindow.ui \
    login.ui \
    mainWindow.ui \
    progress.ui \
    summary.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    input/inputDistances.txt \
    input/inputDistancesAdditional.txt \
    input/inputSouvenirs.txt \
    sqlite/sqlite3.dll

RESOURCES += \
    images.qrc
