#ifndef BOOKINGMODEL_H
#define BOOKINGMODEL_H

#include <QObject>
#include <QList>
#include <QString>

struct Booking {
    QString guestName;
    QString roomType;
    int roomNumber;
    int nights;
    bool hasBreakfast;
};

class BookingModel : public QObject
{
    Q_OBJECT
public:
    explicit BookingModel(QObject *parent = nullptr);

    void addBooking(const Booking &booking);
    void updateBooking(int index, const Booking &booking);
    void removeBooking(int index);
    void clearAll();

    QList<Booking> getBookings() const { return m_bookings; }
    Booking getBookingAt(int index) const;
    int getCount() const { return m_bookings.size(); }

    bool saveToText(const QString &fileName);
    bool loadFromText(const QString &fileName);
    bool saveToBinary(const QString &fileName);
    bool loadFromBinary(const QString &fileName);

    QList<int> searchByName(const QString &name) const;
    QList<int> searchByRoom(int roomNumber) const;

    void sortByName();
    void sortByRoom();
    void sortByNights();

signals:
    void dataChanged();

private:
    QList<Booking> m_bookings;
};

#endif // BOOKINGMODEL_H