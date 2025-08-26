#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushbutton>
#include <QString>
#include <QTimer>
#include <QDir>
#include <QMediaPlayer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

enum PlayMode
{
    OrderMode,RandomMode,CircleMode
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_volumeBtn_valueChanged(int value);

    /**
     * @brief handle play or pause;
     */

    void on_playBtn_clicked();

    /**
     * @brief load local music list
     * @param filepath
     */
    int loadAppointMusicDir(const QString& filepath);

    void on_listMusic_currentRowChanged(int currentRow);

    void on_modeBtn_clicked();

    void on_listBtn_clicked();

    void on_sliderMusic_sliderMoved(int position);

    void on_prevBtn_clicked();

    void on_nextBtn_clicked();

    void on_volumeControl_clicked();

    void resizeEvent(QResizeEvent* event);

    void on_thmeBox_currentIndexChanged(int index);

    void showAnimation(QWidget*  window);

    void hideAnimation(QWidget*  window);

private:


    /**
     * @brief Set Background
     */
    void  setBackground(const  QString&  filename);

    /**
     * @brief  Initialization button
     */
    void initButtons();

    /**
     * @brief Set the button style
     */
    void setButtonStyle(QPushButton* button, const QString& filename);




private:
    Ui::MainWindow* ui;

    QTimer* timer;

    QMediaPlayer* _M_player; // lisening misic

    QDir _M_musicsDir;

    PlayMode _M_mode;
};
#endif // MAINWINDOW_H
