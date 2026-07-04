QT += core widgets testlib
CONFIG += c++11 testcase

TARGET = HotelBooking_test
TEMPLATE = app

SOURCES += test_bookingmodel.cpp \
           BookingModel.cpp

HEADERS += BookingModel.h