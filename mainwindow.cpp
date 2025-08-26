#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPropertyAnimation>

#include <QIcon>
#include <QPixmap> //photo class
#include <QPalette>
#include <QAudioOutput>

/*File system*/
#include <QDir>
#include <QFile>
#include <QFileInfo>

/*commuication windown*/
#include <QMessageBox>

#include <random>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , timer(new QTimer(this))
    , _M_player (new QMediaPlayer(this))
    , _M_mode (OrderMode)
{
    ui->setupUi(this);

    /*设置窗口标题*/
    setWindowTitle("Homemade Music Player");

    resize(1020,720); setMinimumSize(800,600); // set window size and min window size

    initButtons();

    connect(timer, &QTimer::timeout, [&](){

        QVector<QString> qv{
            ":/image/a.jpg",
            ":/image/b.jpg",
            ":/image/c.jpg",
            ":/image/d.jpg",
            ":/image/e.jpg",
            ":/image/f.jpg",
            ":/image/g.jpg",
            ":/image/h.jpg",
            ":/image/i.jpg",
            ":/image/j.jpg",
            ":/image/k.jpg",
            ":/image/i.jpg",
            ":/image/m.jpg",
            ":/image/n.jpg",
            ":/image/p.jpg"
        };

        static int num = -1;

        if (ui->thmeBox->currentText() == "Pink")
            setBackground(qv[++num %= qv.size()]);
    });

    timer->start(3000);

    _M_player->setAudioOutput(new QAudioOutput(_M_player));
    _M_player->audioOutput()->setVolume(ui->volumeBtn->value() * 0.01);
    ui->volumeBtn->setToolTip(QString::number(ui->volumeBtn->value()));

    QString musicDir = R"(C:\Users\余霏霞\Downloads\Music\Music\)";
    if (loadAppointMusicDir(musicDir) != 0)
    {
        ui->listMusic->setCurrentRow(0);
    }

    ui->listMusic->hide();
    ui->volumeBtn->hide();

    connect(_M_player,&QMediaPlayer::durationChanged,this,[this](qint64 duration) {
        ui->sliderMusic->setRange(0,duration);

        qint32 a = duration / 60000 ;
        qint32 b = duration / 1000 - a * 60;
        ui->sliderMusic->setToolTip("00:00");
        ui->labelTotal->setText(QString("%0:%1").arg(a).arg(b));
    });

    connect(_M_player,&QMediaPlayer::positionChanged,this,[&](qint64 pos)
    {
        ui->sliderMusic->setValue(pos); // Update playback progress to slider

        qint32 a = ui->sliderMusic->value() / 60000;
        qint32 b = ui->sliderMusic->value() / 1000 - a *60;
        ui->sliderMusic->setToolTip(QString("%0:%1").arg(a,2,10,QChar('0')).arg(b,2,10,QChar('0')));
        ui->labelCurrent->setText(QString("%0:%1").arg(a,2,10,QChar('0')).arg(b,2,10,QChar('0')));

        if (pos == _M_player->duration())
        {
            switch (_M_mode)
            {
            case PlayMode::OrderMode:
            {
                ui->listMusic->setCurrentRow((ui->listMusic->currentRow() + 1) % ui->listMusic->count());
                break;
            }
            case PlayMode::RandomMode:
            {
                static std::random_device rng;
                ui->listMusic->setCurrentRow(rng() % ui->listMusic->count());
                break;
            }
            case PlayMode::CircleMode:
            {
                _M_player->play();
                _M_player->setLoops(QMediaPlayer::Infinite);
                break;
            }
            }
        }
    });

    ui->playBtn->setToolTip("播放");
    ui->modeBtn->setToolTip("顺序播放");
    ui->volumeControl->setToolTip("音量");

    ui->thmeBox->addItem(QIcon(":/icon/Dark.png"),"Dark");
    ui->thmeBox->addItem(QIcon(":/icon/light.png"),"Light");
    ui->thmeBox->addItem(QIcon(":/icon/thme.png"),"Pink");

    ui->thmeBox->setCurrentIndex(0);
    setBackground(":/icon/Dark.png");
}

void MainWindow::on_thmeBox_currentIndexChanged(int index)
{
    QString arg1 = ui->thmeBox->itemText(index);

    if(arg1 == "Dark")
        setBackground(":/themeQIcon/Dark.jpg");
    else if(arg1 == "Light")
        setBackground(":/themeQIcon/light.jpg");
    else if(arg1 == "Pink")
        setBackground(":/themeQIcon/pink.jpg");

}

/**
 * @brief MainWindow::resizeEvent 事件处理函数，当窗口大小发生变化时，QT会自动加载它
 * @param event  存储了窗口变化前和变化后的大小信息； event->size() 新尺寸  event->Oldsize() 旧尺寸
 */

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);  // 调用父类，保证正常处理 窗口先自己调整一下

    // 加载背景图
    static QPixmap pix(":/themeQIcon/Dark.jpg");  // 这里可以写你当前显示的背景

    // 把原始照片pix缩放成窗口大小 得到一张和窗口一样大的图片scaled
    QPixmap scaled = pix.scaled(this->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

    QPalette pal = this->palette(); // 获取当前窗口的调色板；
    pal.setBrush(QPalette::Window, QBrush(scaled)); // 只是改变了调色板对象 把缩放后的背景图scaled，作为一个画刷QBrush,准备设置到窗口的背景
    this->setPalette(pal); // 把pal真正应用在窗口上
}

void  MainWindow::setBackground(const  QString&  filename)
{
    QPixmap pixmap(filename); // set pthotos;
    QSize  windowSieze = this ->size(); //  Get current window size
    QPixmap scalePixmap = pixmap.scaled(windowSieze,Qt::IgnoreAspectRatio,Qt::SmoothTransformation); // make  background suit for windown size

    QPalette palette = this -> palette(); // Set QPalette object and background photos;
    palette.setBrush(QPalette::Window,QBrush(scalePixmap));

    this -> setPalette(palette);
}

void MainWindow::setButtonStyle(QPushButton* button, const QString& filename)
{
    button->setFixedSize(50,50); //设置按钮的大小；
    button->setIcon(QIcon(filename)); //按钮设置图标
    button->setStyleSheet("background-color:transparent"); //设置图标背景色为透明
    button->setIconSize(QSize( button->width(), button->height()));
}

void MainWindow::initButtons()
{
    setButtonStyle(ui->prevBtn,":/icon/prev.png");
    setButtonStyle(ui->playBtn,":/icon/play.png");
    setButtonStyle(ui->nextBtn,":/icon/next.png");
    setButtonStyle(ui->modeBtn,":/icon/order.png");
    setButtonStyle(ui->listBtn,":/icon/list.png");
    setButtonStyle(ui->volumeControl,":/icon/volume.png");
}

void MainWindow::on_volumeBtn_valueChanged(int value)
{
    _M_player->audioOutput()->setVolume(value * 0.01);
    ui->volumeBtn->setToolTip(QString::number(value));
}

void MainWindow::on_playBtn_clicked()
{
    if(_M_player->isPlaying())
    {
        _M_player->pause();
        ui->playBtn->setIcon(QIcon(":/icon/play.png"));
        ui->playBtn->setToolTip("播放");
    }
    else
    {
        _M_player->play();
        ui->playBtn->setIcon(QIcon(":/icon/stop.png"));
        ui->playBtn->setToolTip("暂停");
    }
}

int MainWindow::loadAppointMusicDir(const QString& filepath)
{
    _M_musicsDir.setCurrent(filepath);

    if(!_M_musicsDir.exists())
    {
        QMessageBox::warning(this,"File","Unable to open the folder");
        return 0;
    }

    QFileInfoList fileList = _M_musicsDir.entryInfoList(QDir::Files);

    for(const auto& element : fileList)
    {
        if(element.suffix() == "mp3")
        {
            // 1. 获取完整路径，用于播放
            QString fullPath = element.filePath();

            // 2. 获取去掉后缀的文件名，用于显示
            QString nameWithoutSuffix = element.completeBaseName();

            // 3. 添加到列表
            ui->listMusic->addItem(nameWithoutSuffix);

            // 4. 存储完整路径在 item 的 UserRole
            ui->listMusic->item(ui->listMusic->count() - 1)->setData(Qt::UserRole, fullPath);
        }
    }

    return ui->listMusic->count();
}

void MainWindow::on_listMusic_currentRowChanged(int currentRow)
{
    if(currentRow < 0) return; // 防止无效索引

    // 从 item 中获取完整路径
    QString fullPath = ui->listMusic->item(currentRow)->data(Qt::UserRole).toString();

    if(fullPath.isEmpty()) return;

    bool play = (_M_player->playbackState() == QMediaPlayer::PlayingState);

    _M_player->setSource(QUrl::fromLocalFile(fullPath));

    if(play)
        _M_player->play();
}

void MainWindow::on_modeBtn_clicked()
{
    if(_M_mode == OrderMode)
    {
        _M_mode = RandomMode;
        ui->modeBtn->setIcon(QIcon(":/icon/random.png"));
        ui->modeBtn->setToolTip("顺序播放");

        _M_player->setLoops(1);
    }
    else if(_M_mode == RandomMode)
    {
        _M_mode = CircleMode;
        ui->modeBtn->setIcon(QIcon(":/icon/single.png"));
        ui->modeBtn->setToolTip("随机播放");

        _M_player->setLoops(1);
    }
    else if(_M_mode == CircleMode)
    {
        _M_mode = OrderMode;
        ui->modeBtn->setIcon(QIcon(":/icon/order.png"));
        ui->modeBtn->setToolTip("单曲循环");
    }
}

void MainWindow::showAnimation(QWidget *w)
{
    w->show(); // 先显示再动
    auto anim = new QPropertyAnimation(w, "pos");

    anim->setDuration(100);
    anim->setStartValue(QPoint(this->width(),w->y()));          // 从父控件右外侧开始
    anim->setEndValue(QPoint(this->width() - ui->listMusic->width(), w->y()));
    // 滑到贴右侧
   anim->setEasingCurve(QEasingCurve::OutCubic);
    connect(anim, &QPropertyAnimation::finished, anim, &QObject::deleteLater);

    anim->start();
}

void MainWindow::hideAnimation(QWidget *w)
{
    // QWidget *p = w->parentWidget();
    // int pw = p->width();
    // [[maybe_unused]] int ww = w->width();

    // // Q_UNUSED(ww)

    auto anim = new QPropertyAnimation(w, "pos");
    anim->setDuration(100);
    anim->setStartValue(QPoint(this->width() - ui->listMusic->width(), w->y()));
    anim->setEndValue(QPoint(this->width(), w->y()));
    // 滑出到右外侧
    anim->setEasingCurve(QEasingCurve::InCubic);

    connect(anim, &QPropertyAnimation::finished, this, [w, anim](){
        w->hide();
        anim->deleteLater();
    });

    anim->start();
}

void MainWindow::on_listBtn_clicked()
{
    if (ui->listMusic->isVisible()) {
        hideAnimation(ui->listMusic);
    } else {
        showAnimation(ui->listMusic);
    }
}

void MainWindow::on_volumeControl_clicked()
{
    if(ui->volumeBtn->isVisible())
        ui->volumeBtn->hide();
    else
        ui->volumeBtn->show();
}

void MainWindow::on_sliderMusic_sliderMoved(int position)
{
    if(ui->sliderMusic->value() != position)
         _M_player->setPosition(position);

    if (_M_player->playbackState() != QMediaPlayer::PlayingState) {
        _M_player->play();
        ui->playBtn->setIcon(QIcon(":/icon/stop.png"));
    }
}

void MainWindow::on_prevBtn_clicked()
{
    ui->listMusic->setCurrentRow((ui->listMusic->currentRow() - 1 + ui->listMusic->count()) % ui->listMusic->count());
}


void MainWindow::on_nextBtn_clicked()
{
    ui->listMusic->setCurrentRow((ui->listMusic->currentRow() + 1) % ui->listMusic->count());
}

MainWindow::~MainWindow()
{
    delete ui;
}



