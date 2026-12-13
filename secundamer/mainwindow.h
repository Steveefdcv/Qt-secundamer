#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class Stopwatch;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartStopClicked();
    void onClearClicked();
    void onTimeChanged(double seconds);
    void onLapRecorded(int lapNumber, double lapSeconds);

private:
    Ui::MainWindow *ui;
    Stopwatch *m_stopwatch;
};

#endif // MAINWINDOW_H
