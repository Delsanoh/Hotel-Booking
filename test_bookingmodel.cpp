#include <QtTest>
#include <QFile>
#include <QDir>
#include "BookingModel.h"

class TestBookingModel : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    void testAddBooking();
    void testUpdateBooking();
    void testDeleteBooking();
    void testSearchByName();
    void testSearchByRoom();
    void testSaveToText();
    void testLoadFromText();
    void testSaveToBinary();
    void testLoadFromBinary();
    void testValidation();

private:
    BookingModel *m_model;
    QString m_testFile;
    QString m_binFile;
};

void TestBookingModel::initTestCase()
{
    m_model = new BookingModel(this);
    m_testFile = QDir::temp().filePath("test_bookings.txt");
    m_binFile = QDir::temp().filePath("test_bookings.dat");
}

void TestBookingModel::cleanupTestCase()
{
    QFile::remove(m_testFile);
    QFile::remove(m_binFile);
    delete m_model;
}

void TestBookingModel::init()
{
    m_model->clearAll();
}

void TestBookingModel::cleanup()
{
    QFile::remove(m_testFile);
    QFile::remove(m_binFile);
}

void TestBookingModel::testAddBooking()
{
    QCOMPARE(m_model->getCount(), 0);

    Booking b;
    b.guestName = "Иванов Иван";
    b.roomType = "Люкс";
    b.roomNumber = 101;
    b.nights = 3;
    b.hasBreakfast = true;
    m_model->addBooking(b);

    QCOMPARE(m_model->getCount(), 1);
    Booking loaded = m_model->getBookingAt(0);
    QCOMPARE(loaded.guestName, QString("Иванов Иван"));
    QCOMPARE(loaded.roomNumber, 101);
    QCOMPARE(loaded.nights, 3);
    QCOMPARE(loaded.hasBreakfast, true);
}

void TestBookingModel::testUpdateBooking()
{
    Booking b;
    b.guestName = "Петров Петр";
    b.roomType = "Стандарт";
    b.roomNumber = 202;
    b.nights = 2;
    b.hasBreakfast = false;
    m_model->addBooking(b);

    Booking updated;
    updated.guestName = "Петров Петр";
    updated.roomType = "Люкс";
    updated.roomNumber = 303;
    updated.nights = 5;
    updated.hasBreakfast = true;
    m_model->updateBooking(0, updated);

    Booking loaded = m_model->getBookingAt(0);
    QCOMPARE(loaded.roomNumber, 303);
    QCOMPARE(loaded.nights, 5);
    QCOMPARE(loaded.hasBreakfast, true);
}

void TestBookingModel::testDeleteBooking()
{
    Booking b1, b2;
    b1.guestName = "Сидоров Сидор";
    b2.guestName = "Козлов Козел";
    m_model->addBooking(b1);
    m_model->addBooking(b2);
    QCOMPARE(m_model->getCount(), 2);

    m_model->removeBooking(0);
    QCOMPARE(m_model->getCount(), 1);
    Booking loaded = m_model->getBookingAt(0);
    QCOMPARE(loaded.guestName, QString("Козлов Козел"));
}

void TestBookingModel::testSearchByName()
{
    Booking b1, b2, b3;
    b1.guestName = "Иванов Иван";
    b2.guestName = "Петров Петр";
    b3.guestName = "Иванова Мария";
    m_model->addBooking(b1);
    m_model->addBooking(b2);
    m_model->addBooking(b3);

    QList<int> results = m_model->searchByName("Иван");
    QCOMPARE(results.size(), 2);
}

void TestBookingModel::testSearchByRoom()
{
    Booking b1, b2, b3;
    b1.roomNumber = 101;
    b2.roomNumber = 202;
    b3.roomNumber = 101;
    m_model->addBooking(b1);
    m_model->addBooking(b2);
    m_model->addBooking(b3);

    QList<int> results = m_model->searchByRoom(101);
    QCOMPARE(results.size(), 2);
}

void TestBookingModel::testSaveToText()
{
    Booking b;
    b.guestName = "Тестов Тест";
    b.roomType = "Эконом";
    b.roomNumber = 10;
    b.nights = 1;
    b.hasBreakfast = false;
    m_model->addBooking(b);

    bool result = m_model->saveToText(m_testFile);
    QVERIFY(result);
    QVERIFY(QFile::exists(m_testFile));
    QVERIFY(QFile(m_testFile).size() > 0);
}

void TestBookingModel::testLoadFromText()
{
    m_model->clearAll();
    Booking b;
    b.guestName = "Тестов Тест";
    b.roomType = "Эконом";
    b.roomNumber = 10;
    b.nights = 1;
    b.hasBreakfast = false;
    m_model->addBooking(b);
    m_model->saveToText(m_testFile);

    m_model->clearAll();
    QCOMPARE(m_model->getCount(), 0);

    bool result = m_model->loadFromText(m_testFile);
    QVERIFY(result);
    QCOMPARE(m_model->getCount(), 1);
    Booking loaded = m_model->getBookingAt(0);
    QCOMPARE(loaded.guestName, QString("Тестов Тест"));
    QCOMPARE(loaded.roomNumber, 10);
}

void TestBookingModel::testSaveToBinary()
{
    Booking b;
    b.guestName = "Бинарный Тест";
    b.roomType = "Люкс";
    b.roomNumber = 505;
    b.nights = 7;
    b.hasBreakfast = true;
    m_model->addBooking(b);

    bool result = m_model->saveToBinary(m_binFile);
    QVERIFY(result);
    QVERIFY(QFile::exists(m_binFile));
    QVERIFY(QFile(m_binFile).size() > 0);
}

void TestBookingModel::testLoadFromBinary()
{
    m_model->clearAll();
    Booking b;
    b.guestName = "Бинарный Тест";
    b.roomType = "Люкс";
    b.roomNumber = 505;
    b.nights = 7;
    b.hasBreakfast = true;
    m_model->addBooking(b);
    m_model->saveToBinary(m_binFile);

    m_model->clearAll();
    QCOMPARE(m_model->getCount(), 0);

    bool result = m_model->loadFromBinary(m_binFile);
    QVERIFY(result);
    QCOMPARE(m_model->getCount(), 1);
    Booking loaded = m_model->getBookingAt(0);
    QCOMPARE(loaded.guestName, QString("Бинарный Тест"));
    QCOMPARE(loaded.roomNumber, 505);
    QCOMPARE(loaded.nights, 7);
    QCOMPARE(loaded.hasBreakfast, true);
}

void TestBookingModel::testValidation()
{
    Booking b;
    b.guestName = "";
    b.roomType = "Стандарт";
    b.roomNumber = 0;
    b.nights = 0;
    b.hasBreakfast = false;
    m_model->addBooking(b);

    Booking loaded = m_model->getBookingAt(0);
    QVERIFY(loaded.guestName.isEmpty());
    QCOMPARE(loaded.roomNumber, 0);
    QCOMPARE(loaded.nights, 0);
}

QTEST_MAIN(TestBookingModel)
#include "test_bookingmodel.moc"