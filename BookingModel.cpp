#include "BookingModel.h"
#include <QFile>
#include <QTextStream>
#include <QDataStream>
#include <QDebug>
#include <QDateTime>

BookingModel::BookingModel(QObject *parent) : QObject(parent) {}

void BookingModel::addBooking(const Booking &booking)
{
    m_bookings.append(booking);
    emit dataChanged();
}

void BookingModel::updateBooking(int index, const Booking &booking)
{
    if (index >= 0 && index < m_bookings.size()) {
        m_bookings[index] = booking;
        emit dataChanged();
    }
}

void BookingModel::removeBooking(int index)
{
    if (index >= 0 && index < m_bookings.size()) {
        m_bookings.removeAt(index);
        emit dataChanged();
    }
}

void BookingModel::clearAll()
{
    m_bookings.clear();
    emit dataChanged();
}

Booking BookingModel::getBookingAt(int index) const
{
    if (index >= 0 && index < m_bookings.size()) {
        return m_bookings[index];
    }
    return Booking();
}

// ТЕКСТОВЫЙ ФОРМАТ
bool BookingModel::saveToText(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out << "=== БРОНИРОВАНИЕ ГОСТИНИЦЫ ===\n";
    out << "Дата: " << QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss") << "\n";
    out << "Всего броней: " << m_bookings.size() << "\n\n";

    for (int i = 0; i < m_bookings.size(); ++i) {
        const Booking &b = m_bookings[i];
        out << "Запись " << i + 1 << ":\n";
        out << "Гость: " << b.guestName << "\n";
        out << "Тип номера: " << b.roomType << "\n";
        out << "Номер комнаты: " << b.roomNumber << "\n";
        out << "Кол-во ночей: " << b.nights << "\n";
        out << "Завтрак: " << (b.hasBreakfast ? "Да" : "Нет") << "\n";
        out << "------------------------\n";
    }

    file.close();
    return true;
}

bool BookingModel::loadFromText(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);
    QString line;
    Booking booking;
    bool readingBooking = false;
    QList<Booking> loadedBookings;

    while (!in.atEnd()) {
        line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith("===") || line.startsWith("Дата") || line.startsWith("Всего")) {
            continue;
        }

        if (line.startsWith("Запись")) {
            if (readingBooking && !booking.guestName.isEmpty()) {
                loadedBookings.append(booking);
            }
            readingBooking = true;
            booking = Booking();
        } else if (line.startsWith("Гость:")) {
            booking.guestName = line.mid(6).trimmed();
        } else if (line.startsWith("Тип номера:")) {
            booking.roomType = line.mid(12).trimmed();
        } else if (line.startsWith("Номер комнаты:")) {
            booking.roomNumber = line.mid(15).trimmed().toInt();
        } else if (line.startsWith("Кол-во ночей:")) {
            booking.nights = line.mid(14).trimmed().toInt();
        } else if (line.startsWith("Завтрак:")) {
            booking.hasBreakfast = line.mid(9).trimmed() == "Да";
        }
    }

    if (readingBooking && !booking.guestName.isEmpty()) {
        loadedBookings.append(booking);
    }

    file.close();

    if (!loadedBookings.isEmpty()) {
        m_bookings = loadedBookings;
        emit dataChanged();
        return true;
    }
    return false;
}

// БИНАРНЫЙ ФОРМАТ
bool BookingModel::saveToBinary(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Ошибка открытия для записи:" << file.errorString();
        return false;
    }

    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_6_0);

    // Пишем магическое число для проверки формата
    quint32 magic = 0x48424F4F; // "HBOO"
    out << magic;

    // Пишем количество записей
    qint32 count = m_bookings.size();
    out << count;

    qDebug() << "Сохраняем" << count << "записей в бинарный файл";

    for (const Booking &b : m_bookings) {
        out << b.guestName;
        out << b.roomType;
        out << b.roomNumber;
        out << b.nights;
        out << b.hasBreakfast;
    }

    file.close();
    qDebug() << "Бинарный файл сохранён:" << fileName << "размер:" << file.size();
    return true;
}

bool BookingModel::loadFromBinary(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Ошибка открытия для чтения:" << file.errorString();
        return false;
    }

    qDebug() << "Загрузка бинарного файла:" << fileName << "размер:" << file.size();

    if (file.size() == 0) {
        qDebug() << "Файл пуст";
        file.close();
        return false;
    }

    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_6_0);

    // Читаем магическое число
    quint32 magic;
    in >> magic;

    // Проверяем магическое число
    if (magic != 0x48424F4F) {
        qDebug() << "Неверный формат файла (magic:" << QString::number(magic, 16) << ")";
        file.close();
        return false;
    }

    // Читаем количество записей
    qint32 count;
    in >> count;

    if (in.status() != QDataStream::Ok) {
        qDebug() << "Ошибка чтения количества записей";
        file.close();
        return false;
    }

    qDebug() << "Читаем" << count << "записей из бинарного файла";

    if (count <= 0 || count > 10000) {
        qDebug() << "Некорректное количество записей:" << count;
        file.close();
        return false;
    }

    QList<Booking> loadedBookings;
    loadedBookings.reserve(count);

    for (int i = 0; i < count; ++i) {
        Booking b;
        in >> b.guestName;
        in >> b.roomType;
        in >> b.roomNumber;
        in >> b.nights;
        in >> b.hasBreakfast;

        if (in.status() != QDataStream::Ok) {
            qDebug() << "Ошибка чтения записи" << i;
            file.close();
            return false;
        }

        loadedBookings.append(b);
    }

    file.close();

    if (loadedBookings.isEmpty()) {
        qDebug() << "Не загружено ни одной записи";
        return false;
    }

    m_bookings = loadedBookings;
    emit dataChanged();
    qDebug() << "Загружено" << m_bookings.size() << "записей из бинарного файла";
    return true;
}

QList<int> BookingModel::searchByName(const QString &name) const
{
    QList<int> results;
    for (int i = 0; i < m_bookings.size(); ++i) {
        if (m_bookings[i].guestName.contains(name, Qt::CaseInsensitive)) {
            results.append(i);
        }
    }
    return results;
}

QList<int> BookingModel::searchByRoom(int roomNumber) const
{
    QList<int> results;
    for (int i = 0; i < m_bookings.size(); ++i) {
        if (m_bookings[i].roomNumber == roomNumber) {
            results.append(i);
        }
    }
    return results;
}

void BookingModel::sortByName()
{
    std::sort(m_bookings.begin(), m_bookings.end(),
              [](const Booking &a, const Booking &b) {
                  return a.guestName < b.guestName;
              });
    emit dataChanged();
}

void BookingModel::sortByRoom()
{
    std::sort(m_bookings.begin(), m_bookings.end(),
              [](const Booking &a, const Booking &b) {
                  return a.roomNumber < b.roomNumber;
              });
    emit dataChanged();
}

void BookingModel::sortByNights()
{
    std::sort(m_bookings.begin(), m_bookings.end(),
              [](const Booking &a, const Booking &b) {
                  return a.nights < b.nights;
              });
    emit dataChanged();
}