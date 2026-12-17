#include "stopwatch.h"

Stopwatch::Stopwatch(QObject *parent)
    : QObject(parent)
    , m_timer(new QTimer(this))
    , m_ticks(0)
    , m_lastLapTicks(0)
    , m_lapCount(0)
{
    m_timer->setInterval(kIntervalMs);
    connect(m_timer, &QTimer::timeout, this, &Stopwatch::onTick);
}

void Stopwatch::start()
{
    if (!m_timer->isActive())
        m_timer->start();
}

void Stopwatch::stop()
{
    m_timer->stop();
}

void Stopwatch::reset()
{
    m_timer->stop();
    m_ticks = 0;
    m_lastLapTicks = 0;
    m_lapCount = 0;
    emit timeChanged(0.0);
}

Stopwatch::Lap Stopwatch::lap()
{
    // Время круга — от предыдущего круга, а не от начала работы
    ++m_lapCount;
    const int lapTicks = m_ticks - m_lastLapTicks;
    m_lastLapTicks = m_ticks;
    return { m_lapCount, lapTicks * kIntervalMs / 1000.0 };
}

bool Stopwatch::isRunning() const
{
    return m_timer->isActive();
}

double Stopwatch::elapsedSeconds() const
{
    return m_ticks * kIntervalMs / 1000.0;
}

void Stopwatch::onTick()
{
    ++m_ticks;
    emit timeChanged(elapsedSeconds());
}
