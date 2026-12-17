#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <QObject>
#include <QTimer>

// Вся логика секундомера. Главной форме передаются только значения для отображения.
class Stopwatch : public QObject
{
    Q_OBJECT

public:
    // Результат фиксации круга
    struct Lap
    {
        int number;       // номер круга
        double seconds;   // время круга (от предыдущего круга)
    };

    explicit Stopwatch(QObject *parent = nullptr);

    void start();   // запуск
    void stop();    // остановка
    void reset();   // сброс (время, круги)
    Lap lap();      // зафиксировать круг и вернуть его данные

    bool isRunning() const;
    double elapsedSeconds() const;   // общее время в секундах

signals:
    void timeChanged(double seconds);   // новое значение для лейбла

private slots:
    void onTick();

private:
    static constexpr int kIntervalMs = 100;   // обновление каждые 0.1 сек

    QTimer *m_timer;
    int m_ticks;           // количество тиков по 0.1 сек
    int m_lastLapTicks;    // значение тиков в момент предыдущего круга
    int m_lapCount;        // число зафиксированных кругов
};

#endif // STOPWATCH_H
