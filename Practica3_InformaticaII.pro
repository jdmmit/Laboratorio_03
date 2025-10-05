# Project type
QT += core
CONFIG += console
CONFIG -= app_bundle
TEMPLATE = app

# Compiler settings
CONFIG += c++11

# Project name
TARGET = Practica3_InformaticaII

# Source files
SOURCES += \
    encode.cpp \
    decode.cpp \
    user_system.cpp \
    generar_sudo.cpp

# Header files
HEADERS += \
    bit_utils.h \
    sudo_generator.h

# PDF documentation
OTHER_FILES += \
    inforII-u4-practica-3.pdf

# README
DISTFILES += \
    README.md