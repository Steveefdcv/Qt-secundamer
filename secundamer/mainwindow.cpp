#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "stopwatch.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_stopwatch(new Stopwatch(this))
{
    ui->setupUi(this);

    ui->lapButton->setEnabled(false);   // «Круг» активна только при запущенном секундомере
    ui->timeValueLabel->setText("0.0");

    // Кнопки -> слоты окна
    connect(ui->startStopButton, &QPushButton::clicked, this, &MainWindow::onStartStopClicked);
    connect(ui->clearButton,     &QPushButton::clicked, this, &MainWindow::onClearClicked);

    // Кнопка «Круг» -> слот класса Stopwatch напрямую
    connect(ui->lapButton, &QPushButton::clicked, m_stopwatch, &Stopwatch::lap);

    // Stopwatch -> форма (только значения для отображения)
    connect(m_stopwatch, &Stopwatch::timeChanged, this, &MainWindow::onTimeChanged);
    connect(m_stopwatch, &Stopwatch::lapRecorded, this, &MainWindow::onLapRecorded);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onStartStopClicked()
{
    if (m_stopwatch->isRunning()) {
        m_stopwatch->stop();
        ui->startStopButton->setText("Старт");
        ui->lapButton->setEnabled(false);
    } else {
        m_stopwatch->start();
        ui->startStopButton->setText("Стоп");
        ui->lapButton->setEnabled(true);
    }
}

void MainWindow::onClearClicked()
{
    m_stopwatch->reset();                 // остановит секундомер и обнулит время/круги
    ui->lapsBrowser->clear();
    ui->startStopButton->setText("Старт");
    ui->lapButton->setEnabled(false);
}

void MainWindow::onTimeChanged(double seconds)
{
    ui->timeValueLabel->setText(QString::number(seconds, 'f', 1));
}

void MainWindow::onLapRecorded(int lapNumber, double lapSeconds)
{
    ui->lapsBrowser->append(
        QString("Круг %1, время: %2 сек")
            .arg(lapNumber)
            .arg(lapSeconds, 0, 'f', 1));
}
