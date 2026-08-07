#include "mainwindow.h"
#include <QFont>  //字体类
#include <QRandomGenerator>  //随机数生成
#include <QInputDialog>  //输入对话框
#include <QMessageBox>  //消息对话框
#include <QGroupBox>  //分组框控件
#include <QDirIterator>
#include <QMovie>
#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsSimpleTextItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    firstIndex(-1),
    waiting(false),
    matchTimer(nullptr),
    retIdx1(-1),retIdx2(-1),
    matchedCount(0),
    gameTimer(nullptr),
    elapsedSeconds(0),
    stepCount(0),
    totalPairs(0),
    dragonAnimation(nullptr)
{
    //窗口基本设置
    setWindowTitle("奶龙翻翻乐");
    resize(1000,700);
    setMinimumSize(1000,700);

    //创建界面切换容器
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    //第0页，开始主界面
    mainPage = new QWidget();
    // 背景：奶龙黄色到藕粉色渐变
    mainPage->setStyleSheet(
        "QWidget {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "                                stop:0 #FFF2CC, stop:0.5 #FCE6B4, stop:1 #F4CCCC);"
        "}"
        );

    // 标题
    titleLabel = new QLabel("🍼🐉 奶龙翻翻乐 🍼🐉");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 42px;"
        "    font-weight: bold;"
        "    color: #D2691E;"
        "    background: rgba(255,255,200,0.8);"
        "    border-radius: 30px;"
        "    padding: 20px;"
        "}"
        );
    QGraphicsDropShadowEffect *titleShadow = new QGraphicsDropShadowEffect();
    titleShadow->setBlurRadius(10);
    titleShadow->setOffset(3, 3);
    titleShadow->setColor(QColor(100, 50, 0, 80));
    titleLabel->setGraphicsEffect(titleShadow);

    // 开始按钮
    startBtn = new QPushButton("开始游戏");
    startBtn->setFixedSize(220, 70);
    startBtn->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFE066, stop:1 #FFB347);"
        "    border: 2px solid white;"
        "    border-radius: 35px;"
        "    font-size: 20px;"
        "    font-weight: bold;"
        "    color: #5C3B1F;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFF0A3, stop:1 #FFCA6F);"
        "}"
        "QPushButton:pressed {"
        "    padding-top: 5px;"
        "    padding-bottom: 5px;"
        "}"
        );

    // 最佳成绩按钮
    highScoreBtn = new QPushButton("🏆 最佳成绩");
    highScoreBtn->setFixedSize(220, 70);
    highScoreBtn->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFF0E0, stop:1 #FFD9B5);"
        "    border: 2px solid white;"
        "    border-radius: 35px;"
        "    font-size: 20px;"
        "    font-weight: bold;"
        "    color: #2E1E4D;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFF5EE, stop:1 #FFE4C4);"
        "}"
        "QPushButton:pressed {"
        "    padding-top: 5px;"
        "    padding-bottom: 5px;"
        "}"
        );

    //主界面布局
    QVBoxLayout *mainPageLayout = new QVBoxLayout(mainPage);
    mainPageLayout->addStretch();  //顶部弹性空间
    mainPageLayout->addWidget(titleLabel);
    mainPageLayout->addSpacing(50);  //固定间距
    mainPageLayout->addWidget(startBtn,0,Qt::AlignCenter);
    mainPageLayout->addSpacing(20);
    mainPageLayout->addWidget(highScoreBtn, 0, Qt::AlignCenter);
    mainPageLayout->addStretch();  //底部弹性空间

    //第1页，难度选择
    difficultyPage = new QWidget();
    difficultyPage->setStyleSheet(
        "QWidget {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFF2CC, stop:1 #FFE5B4);"
        "}"
        );

    //标题
    difficultyTitle = new QLabel("选择难度");
    difficultyTitle->setAlignment(Qt::AlignCenter);
    difficultyTitle->setStyleSheet(
        "QLabel {"
        "    font-size: 32px;"
        "    font-weight: bold;"
        "    color: #D2691E;"
        "    background: rgba(255,250,210,0.8);"
        "    border-radius: 30px;"
        "    padding: 12px 25px;"
        "}"
        );
    QGraphicsDropShadowEffect *diffShadow = new QGraphicsDropShadowEffect();
    diffShadow->setBlurRadius(8);
    diffShadow->setOffset(2, 2);
    diffShadow->setColor(QColor(0,0,0,50));
    difficultyTitle->setGraphicsEffect(diffShadow);

    //难度选择按钮
    easyBtn = new QRadioButton("简单（4×4）");
    mediumBtn = new QRadioButton("中等（6×6）");
    hardBtn = new QRadioButton("困难（8×8）");
    randomBtn = new QRadioButton("🎲 随机难度");
    customBtn = new QRadioButton("⚙ 自定义");
    //初始默认为简单
    easyBtn->setChecked(true);

    QString radioStyle =
        "QRadioButton {"
        "    font-size: 16px;"
        "    color: #8B5A2B;"
        "    spacing: 8px;"
        "}"
        "QRadioButton::indicator {"
        "    width: 18px;"
        "    height: 18px;"
        "    border-radius: 9px;"
        "    border: 2px solid #FFB347;"
        "    background: white;"
        "}"
        "QRadioButton::indicator:checked {"
        "    background: #FFB347;"
        "    border: 2px solid #FF8C00;"
        "}";
    easyBtn->setStyleSheet(radioStyle);
    mediumBtn->setStyleSheet(radioStyle);
    hardBtn->setStyleSheet(radioStyle);
    randomBtn->setStyleSheet(radioStyle);
    customBtn->setStyleSheet(radioStyle);


    // 将单选按钮放入一个分组框
    QGroupBox *diffGroup = new QGroupBox();
    QVBoxLayout *groupLayout = new QVBoxLayout(diffGroup);
    groupLayout->addWidget(easyBtn);
    groupLayout->addWidget(mediumBtn);
    groupLayout->addWidget(hardBtn);
    groupLayout->addWidget(randomBtn);
    groupLayout->addWidget(customBtn);
    groupLayout->setAlignment(Qt::AlignLeft);  //左对齐
    groupLayout->setSpacing(10);  //按钮间距

    diffGroup->setStyleSheet(
        "QGroupBox {"
        "    border: none;"
        "    margin-top: 10px;"
        "}"
        );

    //确认按钮
    confirmBtn = new QPushButton("确认开始");
    confirmBtn->setFixedSize(200,50);

    confirmBtn->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFB347, stop:1 #FF8C00);"
        "    border: none;"
        "    border-radius: 25px;"
        "    font-size: 18px;"
        "    font-weight: bold;"
        "    color: white;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFC66E, stop:1 #FFA500);"
        "}"
        "QPushButton:pressed {"
        "    padding-top: 3px;"
        "    padding-bottom: 3px;"
        "}"
        );

    //返回按钮
    backBtn = new QPushButton("⬅ 返回");
    backBtn->setFixedSize(100,30);

    backBtn->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFE0CC, stop:1 #FFC8A2);"
        "    border: none;"
        "    border-radius: 15px;"
        "    font-size: 14px;"
        "    color: #8B5A2B;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFEBD6, stop:1 #FFD9B5);"
        "}"
        );

    //难度页面布局
    QVBoxLayout *difficultyPageLayout = new QVBoxLayout(difficultyPage);
    difficultyPageLayout->addSpacing(20);
    difficultyPageLayout->addWidget(backBtn,0,Qt::AlignLeft);  //左上角
    difficultyPageLayout->addStretch();
    difficultyPageLayout->addWidget(difficultyTitle);
    difficultyPageLayout->addSpacing(30);
    difficultyPageLayout->addWidget(diffGroup,0,Qt::AlignCenter);
    difficultyPageLayout->addSpacing(40);
    difficultyPageLayout->addWidget(confirmBtn,0,Qt::AlignCenter);
    difficultyPageLayout->addStretch();

    //第2页，游戏界面
    gamePage = new QWidget();
    gamePage->setStyleSheet(
        "QWidget {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFF8E7, stop:1 #FFEFD6);"
        "}"
        );

    gameLayout = new QGridLayout();

    //顶部
    gameBackBtn = new QPushButton("🏠 返回主菜单");
    gameBackBtn->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFE0CC, stop:1 #FFC8A2);"
        "    border: none;"
        "    border-radius: 18px;"
        "    font-size: 14px;"
        "    color: #8B5A2B;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 #FFEBD6, stop:1 #FFD9B5);"
        "}"
        );
    gameBackBtn->setFixedSize(150,35);

    // 计时器标签
    timerLabel = new QLabel("⏱ 00:00");
    timerLabel->setAlignment(Qt::AlignCenter);
    timerLabel->setFixedSize(150, 54);
    timerLabel->setStyleSheet(
        "QLabel {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "                                stop:0 rgba(255,245,220,0.95), stop:1 rgba(255,230,180,0.95));"
        "    border-radius: 27px;"
        "    border: 2px solid #FFB347;"
        "    font-size: 20px;"
        "    font-weight: bold;"
        "    color: #B45F1B;"
        "    padding: 0 12px;"
        "}"
        );

    // 步数标签
    stepLabel = new QLabel("🐾 0 步");
    stepLabel->setAlignment(Qt::AlignCenter);
    stepLabel->setFixedSize(130, 54);
    stepLabel->setStyleSheet(timerLabel->styleSheet());

    //顶部水平布局
    QHBoxLayout *topBar = new QHBoxLayout();
    topBar->addWidget(gameBackBtn);
    topBar->addStretch();  //推到右侧
    topBar->addWidget(timerLabel);
    topBar->addSpacing(20);
    topBar->addWidget(stepLabel);


    //进度条容器
    QWidget *progressContainer = new QWidget();
    progressContainer->setFixedHeight(60);

    progressBar = new QProgressBar(progressContainer);
    progressBar->setGeometry(10,20,progressContainer->width()-20,30);
    progressBar->setTextVisible(true);
    progressBar->setRange(0,1);
    progressBar->setStyleSheet(
        "QProgressBar {"
        "    border: none;"
        "    background-color: #FFE0CC;"
        "    border-radius: 15px;"
        "    height: 30px;"
        "    text-align: center;"
        "    color: #8B5A2B;"
        "    font-weight: bold;"
        "}"
        "QProgressBar::chunk {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
        "                                      stop:0 #FFB347, stop:1 #FF8C00);"
        "    border-radius: 15px;"
        "}"
        );

    gifLabel = new QLabel(progressContainer);
    gifLabel->setFixedSize(40,40);
    gifLabel->setScaledContents(true);
    QMovie *movie = new QMovie(":/images/images/run.gif");
    if(movie->isValid()){
        gifLabel->setMovie(movie);
        movie->start();
        qDebug() << "Movie loaded, frame count:" << movie->frameCount();
    }
    else{
        gifLabel->setText("🐉");
        qDebug() << "Failed to load run.gif, error:" << movie->lastErrorString();
    }
    gifLabel->move(10,15);
    gifLabel->raise();

    //整体垂直布局
    QVBoxLayout *gameMainLayout = new QVBoxLayout(gamePage);
    gameMainLayout->addLayout(topBar);
    gameMainLayout->addWidget(progressContainer);
    gameMainLayout->addStretch();
    gameMainLayout->addLayout(gameLayout,1); // 拉伸因子1，使网格区尽量占据中间空间
    gameMainLayout->addStretch();
    gameMainLayout->setAlignment(gameLayout, Qt::AlignCenter);  //网格居中

    //添加到页面容器
    stackedWidget->addWidget(mainPage);
    stackedWidget->addWidget(difficultyPage);
    stackedWidget->addWidget(gamePage);

    //定时器
    matchTimer = new QTimer(this);
    matchTimer->setSingleShot(true);  //单次触发
    connect(matchTimer,&QTimer::timeout,this,&MainWindow::onMatchTimeout);

    gameTimer = new QTimer(this);
    connect(gameTimer,&QTimer::timeout,this,&MainWindow::onGameTimerout);

    // 初始化提示相关变量
    m_hintActive = false;
    m_hintRemaining = 3;

    // 创建提示按钮
    m_hintButton = new QPushButton("💡", gamePage);
    m_hintButton->setFixedSize(70, 70);
    m_hintButton->setStyleSheet(
        "QPushButton {"
        "    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5,"
        "                                stop:0 #FFF4E0, stop:1 #FFD9B5);"
        "    border-radius: 35px;"
        "    border: 2px solid #FFB347;"
        "    font-size: 32px;"
        "    font-weight: bold;"
        "    color: #D2691E;"
        "}"
        "QPushButton:hover {"
        "    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5,"
        "                                stop:0 #FFE8CC, stop:1 #FFCA6F);"
        "}"
        "QPushButton:pressed {"
        "    padding-top: 3px;"
        "}"
        );
    m_hintButton->setToolTip("提示一对未匹配的卡片（本局剩余3次）");
    m_hintButton->hide();


    //信号槽
    connect(startBtn, &QPushButton::clicked, this, [this]() { if (clickSound) clickSound->play(); });
    connect(startBtn,&QPushButton::clicked,this,&MainWindow::onStartClicked);

    connect(confirmBtn, &QPushButton::clicked, this, [this]() { if (clickSound) clickSound->play(); });
    connect(confirmBtn,&QPushButton::clicked,this,&MainWindow::onConfirmClicked);

    connect(backBtn, &QPushButton::clicked, this, [this]() { if (clickSound) clickSound->play(); });
    connect(backBtn,&QPushButton::clicked,this,&MainWindow::onBackClicked);

    connect(gameBackBtn, &QPushButton::clicked, this, [this]() { if (clickSound) clickSound->play(); });
    connect(gameBackBtn,&QPushButton::clicked,this,&MainWindow::onGameBackClicked);

    connect(highScoreBtn, &QPushButton::clicked, this, [this]() { if (clickSound) clickSound->play(); });
    connect(highScoreBtn, &QPushButton::clicked, this, &MainWindow::onViewHighScores);

    connect(m_hintButton, &QPushButton::clicked, this, [this]() {
        if (clickSound) clickSound->play();
        showHint();
    });

    //初始化玩家名和成绩
    QSettings settings("YourCompany", "NaiLong-Flippy");  //打开/创建持久化存储
    defaultPlayerName = settings.value("LastPlayerName", "玩家").toString();  //读取上次玩家名
    loadHighScores();  //从存储中加载历史成绩

    loadImages();

    clickSound = new QSoundEffect(this);
    clickSound->setSource(QUrl("qrc:/sounds/sounds/click1.wav"));
    clickSound->setVolume(0.5f);   // 音量 0~1

    failSound = new QSoundEffect(this);
    failSound->setSource(QUrl("qrc:/sounds/sounds/fail.wav"));
    failSound->setVolume(0.6f);


    correctSound = new QSoundEffect(this);
    correctSound->setSource(QUrl("qrc:/sounds/sounds/correct.wav"));
    correctSound->setVolume(0.6f);


    winSound = new QSoundEffect(this);
    winSound->setSource(QUrl("qrc:/sounds/sounds/win.wav"));
    winSound->setVolume(0.8f);
}

MainWindow::~MainWindow(){
    if (matchTimer->isActive()) matchTimer->stop();
    if (gameTimer->isActive()) gameTimer->stop();
    clearGame();
}

//调整奶龙位置
void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if(progressBar && progressBar->parentWidget()){
        QWidget *container = progressBar->parentWidget();
        int margin = 10;
        progressBar->setGeometry(margin,20,container->width()-2*margin,30);
    }
    // 如果在游戏页面且提示按钮可见，更新位置
    if (stackedWidget->currentIndex() == 2 && m_hintButton && m_hintButton->isVisible()) {
        updateHintButtonPosition();
    }
}

void MainWindow::onStartClicked()
{
    stackedWidget->setCurrentIndex(1);
}

void MainWindow::onConfirmClicked()
{
    QString difficulty;
    //根据所选按钮设置rows＆cols
    if(easyBtn->isChecked()){
        difficulty = "简单（4×4）";
        rows = 4;
        cols = 4;
    }
    else if(mediumBtn->isChecked()){
        difficulty = "中等（6×6）";
        rows = 6;
        cols = 6;
    }
    else if(hardBtn->isChecked()){
        difficulty = "困难（8×8）";
        rows = 8;
        cols = 8;
    }
    else if(randomBtn->isChecked()){
        int diffCode = QRandomGenerator::global()->bounded(3);//随机0，1，2
        QString randomDiff;
        if(diffCode == 0){
            randomDiff = "简单（4×4）";
            rows = 4;
            cols = 4;
        }
        else if(diffCode == 1){
            randomDiff = "中等（6×6）";
            rows = 6;
            cols = 6;
        }
        else if(diffCode == 2){
            randomDiff = "困难（8×8）";
            rows = 8;
            cols = 8;
        }
        difficulty = QString("🎲 随机结果：%1").arg(randomDiff);
        //同时更新单选按钮的选中状态，保持界面一致
        easyBtn->setChecked(diffCode == 0);
        mediumBtn->setChecked(diffCode == 1);
        hardBtn->setChecked(diffCode == 2);
    }
    else if(customBtn->isChecked()){
        bool ok1,ok2;
        //弹出对话框
        int r = QInputDialog::getInt(this,"自定义难度","行数（2-10）",4,2,10,1,&ok1);
        if(!ok1) return;
        int c = QInputDialog::getInt(this,"自定义难度","列数（2-14）",4,2,14,1,&ok2);
        if(!ok2) return;

        if((r * c) % 2 != 0){
            QMessageBox::warning(this,"错误","卡片总数必须是偶数！\n请重新选择。");
            return;
        }
        int neededPairs = r * c / 2;
        int availableIcons = frontPixmaps.size();
        if (neededPairs > availableIcons) {
            QMessageBox::warning(this, "注意",
                                 QString("当前难度需要 %1 对不同的图标，但资源中只有 %2 种图片。\n"
                                         "请减小行列数或添加更多图片。").arg(neededPairs).arg(availableIcons));
            return;
        }
        difficulty = QString("⚙ 自定义：%1 × %2").arg(r).arg(c);
        cols = c;
        rows = r;
    }
    else{
        //理论上不会到这
        difficulty = "简单（4×4）";
        rows = 4;
        cols = 4;
    }
    //再次确认
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "确认难度",
        QString("选择的难度：%1\n\n是否开始游戏？").arg(difficulty),
        QMessageBox::Yes | QMessageBox::No
        );
    if (reply != QMessageBox::Yes) {
        return;  // 用户取消或关闭对话框，不进入游戏
    }

    //初始化游戏，并切换界面
    setupGame(rows, cols);
    stackedWidget->setCurrentIndex(2);
}

void MainWindow::onBackClicked()
{
    stackedWidget->setCurrentIndex(0);
}

void MainWindow::onGameBackClicked()
{
    if(matchTimer->isActive()) matchTimer->stop();
    stopGameTimer();
    waiting = false;
    firstIndex = -1;
    stackedWidget->setCurrentIndex(0);
    if (m_hintButton) m_hintButton->hide();
}

void MainWindow::onCardClicked()
{
    if(waiting) return;  //如果在失败动画中，拒绝点击

    QPushButton *btn = qobject_cast<QPushButton*>(sender());  //获取发送信号的按钮
    if(!btn) return;
    int idx = btn->property("index").toInt();  //取出之前存储卡片的索引
    if(idx < 0 || idx >= cards.size()) return;
    if(matched[idx]) return;
    if(revealed[idx]) return;
    if (clickSound && clickSound->isLoaded() && firstIndex == -1) clickSound->play();

    stepCount++;
    updateStepDisplay();

    if(firstIndex == -1){
        firstIndex = idx;
        revealCard(idx);
    }
    else if(firstIndex !=idx){
        revealCard(idx);
        checkMatch(firstIndex,idx);
    }
}

void MainWindow::onMatchTimeout()
{
    //配对失败延迟结束后，返回背面
    if(retIdx1 >= 0 && retIdx2 >= 0){
        hideCard(retIdx1);
        hideCard(retIdx2);
    }
    //重置
    retIdx1 = -1;
    retIdx2 = -1;
    waiting = false;  //解除等待状态
}

//计时器更新
void MainWindow::onGameTimerout()
{
    elapsedSeconds++;
    updateTimerDisplay();
}

//查看历史成绩
void MainWindow::onViewHighScores()
{
    showHighScores();
}

void MainWindow::loadImages()
{
    // 加载背面图片
    if (!backPixmap.load(":/images/images/back.png")) {
        qDebug() << "警告：加载背面图片失败";
    }

    // 加载所有 nai_XX.png，从 00 开始，直到文件不存在
    frontPixmaps.clear();
    int index = 0;
    while (true) {
        QString path = QString(":/images/images/nai_%1.png").arg(index, 2, 10, QChar('0'));
        QPixmap pix;
        if (pix.load(path)) {
            frontPixmaps.append(pix);
            index++;
        } else {
            break;
        }
    }

    if (frontPixmaps.isEmpty()) {
        qDebug() << "错误：没有加载到任何正面图片，请检查资源路径";
        // 创建一个占位图，防止崩溃
        QPixmap placeholder(80, 80);
        placeholder.fill(Qt::gray);
        frontPixmaps.append(placeholder);
    } else {
        qDebug() << "成功加载" << frontPixmaps.size() << "张正面图片";
    }
}

void MainWindow::updateDragonPosition(int pairedCount)
{
    if(!progressBar || !gifLabel) return;
    if(totalPairs <=0) return;

    int barWidth = progressBar->width();
    int dragonW = gifLabel->width();
    if(barWidth <= 0){
        QTimer::singleShot(50,this,[this,pairedCount](){
            updateDragonPosition(pairedCount);
        });
        return;
    }
    int leftX = progressBar->x();
    int rightX = leftX + barWidth - dragonW;
    double ratio = double(pairedCount) /totalPairs;
    int targetX = leftX +int(ratio * (barWidth - dragonW));
    targetX = qBound(leftX, targetX, rightX);

    if(dragonAnimation){
        disconnect(dragonAnimation,nullptr,this,nullptr);
        delete dragonAnimation;
    }
    dragonAnimation = new QPropertyAnimation(gifLabel,"pos",this);
    dragonAnimation->setDuration(300);
    dragonAnimation->setEasingCurve(QEasingCurve::OutQuad);
    dragonAnimation->setEndValue(QPoint(targetX,gifLabel->y()));
    dragonAnimation->start();
}

void MainWindow::setupGame(int r, int c)
{
    clearGame();
    rows = r;
    cols = c;
    int totalCards = rows * cols;
    totalPairs = totalCards / 2;

    progressBar->setRange(0,totalPairs);
    progressBar->setValue(0);
    progressBar->setFormat(QString("配对进度：%v / %m"));

    QTimer::singleShot(0,this,[this](){
        if (progressBar && progressBar->parentWidget()) {
            QWidget *container = progressBar->parentWidget();
            int margin = 10;
            progressBar->setGeometry(margin, 20, container->width() - 2 * margin, 30);
        }
        updateDragonPosition(0);
    });

    //重置
    firstIndex = -1;
    waiting = false;
    matchedCount = 0;
    matched.fill(false,totalCards);
    revealed.fill(false,totalCards);
    pairIds.resize(totalCards);
    cards.resize(totalCards);

    // //初始化有序的配对列表
    // QVector<int> tempIds;
    // for(int i = 0;i < totalPairs;++i){
    //     tempIds.append(i);
    //     tempIds.append(i);
    // }

    // 从 40 张图片中随机选择 totalPairs 对不同的图标
    QVector<int> selectedIcons;
    if (totalPairs <= frontPixmaps.size()) {
        // 创建一个包含所有可用图片索引的列表
        QVector<int> allIcons;
        for (int i = 0; i < frontPixmaps.size(); ++i) {
            allIcons.append(i);
        }
        // 随机打乱 allIcons
        std::shuffle(allIcons.begin(), allIcons.end(), std::mt19937{QRandomGenerator::global()->generate()});
        // 取前 totalPairs 个作为选中的图标索引
        for (int i = 0; i < totalPairs; ++i) {
            selectedIcons.append(allIcons[i]);
        }
    }
    else {
        // 如果总对数量超过图片数（理论上自定义已限制，但安全起见），循环使用图片
        for (int i = 0; i < totalPairs; ++i) {
            selectedIcons.append(i % frontPixmaps.size());
        }
    }

    // 构建有序配对列表：每个选中图标出现两次
    QVector<int> tempIds;
    for (int i = 0; i < totalPairs; ++i) {
        int iconIdx = selectedIcons[i];
        tempIds.append(iconIdx);
        tempIds.append(iconIdx);
    }

    //Fisher-Yates 洗牌算法，随机打乱 tempIds 顺序
    for(int i = totalCards - 1;i > 0;--i){
        int j = QRandomGenerator::global()->bounded(i+1);
        qSwap(tempIds[i],tempIds[j]);
    }
    // 将打乱后的配对ID赋值给每张卡片
    for(int i = 0;i < totalCards;++i){
        pairIds[i] = tempIds[i];
    }


    gameLayout->setSpacing(10);  //设置网格间距

    int btnSize = qMin(80, 600 / qMax(cols, rows));  //计算卡片大小：不超过80，且保证在窗口内能显示完整
    int fontSize = btnSize / 3;  //文字大小约为卡片边长1/3

     // 创建所有卡片按钮
    for(int i = 0;i < totalCards;++i){
        QPushButton *btn = new QPushButton();
        btn->setFixedSize(btnSize, btnSize);
        btn->setFont(QFont("", fontSize));
        if (!backPixmap.isNull()) {
            btn->setIcon(QIcon(backPixmap));
            btn->setIconSize(btn->size());
            btn->setText("");
        } else {
            btn->setText("❓");
        }
        //btn->setStyleSheet("background-color: lightgray; border-radius: 8px;");
        btn->setStyleSheet(
            "QPushButton {"
            "    background-color: #FFF3E0;"
            "    border-radius: 12px;"
            "    border: 2px solid #FFD2A5;"
            "    font-size: 20px;"
            "    font-weight: bold;"
            "    color: #8B5A2B;"
            "}"
            "QPushButton:hover {"
            "    background-color: #FFE8CC;"
            "    border: 2px solid #FFB347;"
            "}"
            );
        btn->setProperty("index",i);  //保存索引，以便点击时知道是哪张卡片
        connect(btn,&QPushButton::clicked,this,&MainWindow::onCardClicked);
        cards[i] = btn;

        //计算位置
        int row = i / cols;
        int col = i % cols;
        gameLayout->addWidget(btn, row, col);
    }
    //更新配对进度列表
    //statusLabel->setText(QString("配对进度：0 / %1").arg(totalPairs));

    stopGameTimer();
    elapsedSeconds = 0;
    stepCount = 0;
    updateTimerDisplay();
    updateStepDisplay();
    gameTimer->start(1000);//每秒触发一次

    // 显示提示按钮，重置剩余次数
    if (m_hintButton) {
        m_hintRemaining = 3;
        m_hintButton->setEnabled(true);
        m_hintButton->setText("💡3");
        m_hintButton->setToolTip("提示一对未匹配的卡片（本局剩余3次）");
        // 恢复样式（如果之前被置灰过）
        m_hintButton->setStyleSheet(
            "QPushButton {"
            "    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5,"
            "                                stop:0 #FFF4E0, stop:1 #FFD9B5);"
            "    border-radius: 35px;"
            "    border: 2px solid #FFB347;"
            "    font-size: 32px;"
            "    font-weight: bold;"
            "    color: #D2691E;"
            "}"
            "QPushButton:hover {"
            "    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5,"
            "                                stop:0 #FFE8CC, stop:1 #FFCA6F);"
            "}"
            "QPushButton:pressed {"
            "    padding-top: 3px;"
            "}"
            );
        m_hintButton->show();
        // 延迟一帧更新位置，确保布局已计算完成
        QTimer::singleShot(0, this, &MainWindow::updateHintButtonPosition);
    }
}

void MainWindow::clearGame()
{
    for(QPushButton *btn : cards){
        if(btn){
            gameLayout->removeWidget(btn);  //从布局中移除
            delete btn;
        }
    }
    cards.clear();
    pairIds.clear();
    matched.clear();
    revealed.clear();
    if (m_hintButton) m_hintButton->hide();
    totalPairs = 0;
}

void MainWindow::revealCard(int idx)
{
    if(matched[idx]) return;
    QPushButton *btn = cards[idx];
    int pid = pairIds[idx];
    int imgIndex = pid % frontPixmaps.size(); // 安全起见，循环使用图片
    if (!frontPixmaps.isEmpty() && !frontPixmaps[imgIndex].isNull()) {
        btn->setIcon(QIcon(frontPixmaps[imgIndex]));
        btn->setIconSize(btn->size());
        btn->setText("");
    } else {
        btn->setText(getPairSymbol(pid));
    }
    btn->setStyleSheet("background-color: white; border-radius: 8px;");
    revealed[idx] = true;
}

void MainWindow::hideCard(int idx)
{
    if(matched[idx]) return;
    QPushButton *btn = cards[idx];
    if (!backPixmap.isNull()) {
        btn->setIcon(QIcon(backPixmap));
        btn->setIconSize(btn->size());
        btn->setText("");
    } else {
        btn->setText("❓");
    }
    btn->setStyleSheet("background-color: lightgray; border-radius: 8px;");
    revealed[idx] = false;
}

void MainWindow::checkMatch(int idx1, int idx2)
{
    if(pairIds[idx1] == pairIds[idx2]){
        matched[idx1] = true;
        matched[idx2] = true;
        revealed[idx1] = true;
        revealed[idx2] = true;

        QString matchStyle =
            "background-color: #F0E68C;"
            "border: 2px solid #FFB347;"
            "border-radius: 12px;";
        cards[idx1]->setStyleSheet(matchStyle);
        cards[idx2]->setStyleSheet(matchStyle);
        // cards[idx1]->setStyleSheet("background-color: lightgreen; border-radius: 8px;");
        // cards[idx2]->setStyleSheet("background-color: lightgreen; border-radius: 8px;");


        matchedCount++;

        showMatchAnimation(idx1, idx2);   // 弹出动画

        progressBar->setValue(matchedCount);
        updateDragonPosition(matchedCount);

        //statusLabel->setText(QString("配对进度：%1 / %2").arg(matchedCount).arg(totalPairs));
        firstIndex = -1;

        if (matchedCount < totalPairs) {
            if (correctSound && correctSound->isLoaded()) correctSound->play();
        }

        checkVictory();
    }
    else{
        waiting = true;
        retIdx1 = idx1;
        retIdx2 = idx2;
        firstIndex = -1;
        matchTimer->start(800);  //0.8秒后翻回
        if (failSound && failSound->isLoaded()) failSound->play();
    }
}

void MainWindow::showMatchAnimation(int idx1, int idx2)
{
    // 获取两个按钮的中心点（全局坐标）
    QPushButton *btn1 = cards[idx1];
    QPushButton *btn2 = cards[idx2];
    QPoint center1 = btn1->mapToGlobal(btn1->rect().center());
    QPoint center2 = btn2->mapToGlobal(btn2->rect().center());
    QPoint midPoint = (center1 + center2) / 2;

    // 将全局坐标转换为 gamePage 的局部坐标
    QPoint localPos = gamePage->mapFromGlobal(midPoint);

    // 创建动画标签
    QLabel *animLabel = new QLabel(gamePage);
    animLabel->setText("🎉✨  ✨🎉");   // 可以换成你喜欢的 emoji 或文字
    animLabel->setAlignment(Qt::AlignCenter);
    animLabel->setStyleSheet(
        "font-size: 36px;"
        "color: #FF6600;"
        "font-weight: bold;"
        "background: transparent;"
        );

    // 设置初始位置和大小
    animLabel->adjustSize();
    animLabel->move(localPos.x() - animLabel->width() / 2,
                    localPos.y() - animLabel->height() / 2);

    int origW = animLabel->width();
    int origH = animLabel->height();
    int origX = animLabel->x();
    int origY = animLabel->y();

    // ----- 缩放动画：先放大到 1.3 倍，再弹回原大小（弹性曲线）-----
    QPropertyAnimation *scaleAnim = new QPropertyAnimation(animLabel, "geometry");
    scaleAnim->setDuration(800);                     // 缩放部分总时长 0.5 秒
    scaleAnim->setEasingCurve(QEasingCurve::OutElastic);  // 弹性效果

    QRect startRect(origX, origY, origW, origH);
    int midW = origW * 1.3;
    int midH = origH * 1.3;
    int midX = origX - (midW - origW) / 2;
    int midY = origY - (midH - origH) / 2;
    QRect midRect(midX, midY, midW, midH);

    scaleAnim->setKeyValueAt(0.0, startRect);
    scaleAnim->setKeyValueAt(0.3, midRect);
    scaleAnim->setKeyValueAt(0.7, midRect);
    scaleAnim->setKeyValueAt(1.0, startRect);

    // ----- 淡出动画：缓慢消失（总时长 0.8 秒）-----
    QGraphicsOpacityEffect *opacityEffect = new QGraphicsOpacityEffect(animLabel);
    animLabel->setGraphicsEffect(opacityEffect);
    opacityEffect->setOpacity(1.0);

    QPropertyAnimation *fadeOut = new QPropertyAnimation(opacityEffect, "opacity");
    fadeOut->setDuration(1200);                     // 淡出总时长 0.8 秒
    fadeOut->setStartValue(1.0);
    fadeOut->setEndValue(0.0);
    fadeOut->setEasingCurve(QEasingCurve::OutQuad);

    // 并行执行缩放和淡出
    QParallelAnimationGroup *group = new QParallelAnimationGroup();
    group->addAnimation(scaleAnim);
    group->addAnimation(fadeOut);

    // 动画结束后删除标签
    connect(fadeOut, &QPropertyAnimation::finished, [animLabel]() {
        animLabel->deleteLater();
    });

    animLabel->show();
    fadeOut->start();
}

void MainWindow::checkVictory()
{
    if(matchedCount == totalPairs){
        if(gameTimer->isActive()) gameTimer->stop();

        if (winSound && winSound->isLoaded()) winSound->play();

        bool isNewRecord = isHighScore(elapsedSeconds, stepCount);

        QString msg = QString("🎉 恭喜你完成了所有配对！🎉\n\n用时：%1 秒\n步数：%2\n")
                          .arg(elapsedSeconds).arg(stepCount);

        if (isNewRecord) {
            QString playerName = getPlayerName();
            addHighScore(rows, cols, elapsedSeconds, stepCount,playerName);
            msg += "\n✨ 恭喜！你创造了新的最佳成绩！ ✨\n";
        }
        msg += "\n是否再玩一局？";

        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "胜利", msg, QMessageBox::Yes | QMessageBox::No);

        if(reply == QMessageBox::Yes){
            onGameBackClicked();
            onStartClicked();
        }
        else{
            onGameBackClicked();
        }
    }
}

//计数显示
void MainWindow::updateTimerDisplay()
{
    int minutes = elapsedSeconds / 60;
    int seconds = elapsedSeconds % 60;
    //格式化
    QString timeStr = QString("⏱️ %1:%2")
                          .arg(minutes, 2, 10, QChar('0'))
                          .arg(seconds, 2, 10, QChar('0'));
    timerLabel->setText(timeStr);
}

//步数显示
void MainWindow::updateStepDisplay()
{
    stepLabel->setText(QString("🐾 %1 步").arg(stepCount));
}

//停止重置计时
void MainWindow::stopGameTimer()
{
    if(gameTimer->isActive()){
        gameTimer->stop();
    }
    elapsedSeconds = 0;
    stepCount = 0;
    updateTimerDisplay();
    updateStepDisplay();
}

//图案
QString MainWindow::getPairSymbol(int pairId)
{
    static const QString baseSymbols[] = {
        "🍼", "🐉", "⭐", "❤️", "😊", "🎈",
        "🍎", "🐱", "🌸", "🌈", "🐶", "🍕",
        "🐸", "🐼", "🐧", "🐌", "🌻", "🍉",
        "⚽", "🏀", "🎵", "📚", "✈️", "🚗",
        "⌚", "☕", "🍔", "🎁", "🔔", "💎",
        "🐙", "🦄", "🐝", "🌙", "☀️", "🔥",
        "❄️", "💧", "🍀", "🎃"          // 共 40 个
    };
    const int baseCount = sizeof(baseSymbols) / sizeof(baseSymbols[0]);
    if (pairId < baseCount) {
        return baseSymbols[pairId];
    } else {
        // 理论上不会超过 40，但万一自定义行列超过，用编号兜底
        return QString("🐉%1").arg(pairId - baseCount + 1);
    }
}

void MainWindow::updateHintButtonPosition()
{
    if (!m_hintButton || !gameLayout || cards.isEmpty()) return;

    QPushButton *firstCard = cards[0];
    if (!firstCard) return;

    // 获取第一张卡片在 gamePage 中的位置
    QPoint cardPos = firstCard->mapTo(gamePage, QPoint(0, 0));
    int cardWidth = firstCard->width();
    int spacing = gameLayout->spacing();
    int cols = this->cols;   // 使用成员变量 cols

    // 网格右边界
    int gridRight = cardPos.x() + cardWidth * cols + spacing * (cols - 1);
    int gridTop   = cardPos.y();

    // 按钮放在网格右侧 20px，上端对齐
    int btnX = gridRight + 60;
    int btnY = gridTop;

    // 边界保护：不超出 gamePage 右边界
    if (btnX + m_hintButton->width() > gamePage->width()) {
        btnX = gamePage->width() - m_hintButton->width() - 10;
    }

    m_hintButton->move(btnX, btnY);
}

QString MainWindow::getPlayerName()
{
    bool ok;
    QString name = QInputDialog::getText(this, "记录成绩", "请输入你的名字：",QLineEdit::Normal, defaultPlayerName,&ok);
    if(ok && !name.trimmed().isEmpty()){
        defaultPlayerName = name.trimmed();  //更新成员变量
        QSettings settings("YourCompany","NaiLong-Flippy");
        settings.setValue("LastPlayerName",defaultPlayerName);  //保存到注册表
    }
        return defaultPlayerName;
}

void MainWindow::loadHighScores()
{
    QSettings settings("YourCompany","NaiLong-Flippy");
    int size = settings.beginReadArray("HighScores");
    highScores.clear();
    for(int i = 0; i<size; i++){
        settings.setArrayIndex(i);
        scoreEntry entry;
        entry.difficulty = settings.value("difficulty").toString();
        entry.seconds = settings.value("seconds").toInt();
        entry.steps = settings.value("steps").toInt();
        entry.timestamp = settings.value("timestamp").toDateTime();
        entry.playerName = settings.value("playerName").toString();
        if(!entry.timestamp.isValid()){
            entry.timestamp = QDateTime::fromString("2026-06-01 00:00:00","yyyy-MM-dd hh:mm:ss");
        }
        if (entry.playerName.isEmpty()){
            entry.playerName = "匿名";
        }
        highScores.append(entry);
    }
    settings.endArray();
}

void MainWindow::saveHighScores()
{
    QSettings settings("YourCompany","NaiLong-Flippy");
    settings.beginWriteArray("HighScores");
    for(int i = 0; i<highScores.size(); i++){
        settings.setArrayIndex(i);
        settings.setValue("difficulty",highScores[i].difficulty);
        settings.setValue("seconds",highScores[i].seconds);
        settings.setValue("steps",highScores[i].steps);
        settings.setValue("timestamp",highScores[i].timestamp);
        settings.setValue("playerName",highScores[i].playerName);
    }
        settings.endArray();
}

bool MainWindow::isHighScore(int seconds, int steps)
{
    if(highScores.size() < maxScoreNumber) return true;
    scoreEntry &last = highScores.last();
    if(seconds < last.seconds) return true;
    if(seconds == last.seconds && steps <last.steps) return true;
    return false;
}

void MainWindow::addHighScore(int rows, int cols, int seconds, int steps,QString &playerName)
{
    scoreEntry newEntry;
    newEntry.difficulty = formatDifficulty(rows,cols);
    newEntry.seconds = seconds;
    newEntry.steps = steps;
    newEntry.timestamp = QDateTime::currentDateTime();
    newEntry.playerName = playerName;

    highScores.append(newEntry);
    std::sort(highScores.begin(),highScores.end(),[](scoreEntry & a,scoreEntry &b){
        if(a.seconds != b.seconds) return a.seconds <b.seconds;
        if(a.steps != b.steps) return a.steps <b.steps;
        return a.timestamp <b.timestamp;
    });
    while (highScores.size() > maxScoreNumber) highScores.removeLast();
    saveHighScores();
}

QString MainWindow::formatDifficulty(int rows, int cols)
{
    if (rows == 4 && cols == 4) return "简单 (4x4)";
    if (rows == 6 && cols == 6) return "中等 (6x6)";
    if (rows == 8 && cols == 8) return "困难 (8x8)";
    return QString("自定义 (%1x%2)").arg(rows).arg(cols);
}

void MainWindow::showHighScores()
{
    QDialog dialog(this);
    dialog.setWindowTitle("历史最佳成绩");
    dialog.setMinimumSize(800,300);

    QVBoxLayout *mainLayout = new QVBoxLayout(&dialog);

    QTableWidget *table = new QTableWidget(&dialog);
    table->setColumnCount(6);
    QStringList headers;
    headers << "排名" << "玩家" << "难度" << "用时(秒)" << "步数" << "完成时间";
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);  //列宽自动拉伸
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);  //禁止编辑
    table->setSelectionBehavior(QAbstractItemView::SelectRows);  //点击时选择整行
    table->setAlternatingRowColors(true);  //交替行背景色

    if(highScores.isEmpty()){
        table->setRowCount(1);
        QTableWidgetItem *item = new QTableWidgetItem("暂无成绩");
        item->setTextAlignment(Qt::AlignCenter);
        table->setSpan(0,0,1,6);  //合并六列
        table->setItem(0,0,item);
    }
    else{
        table->setRowCount(highScores.size());
        for(int i = 0; i < highScores.size(); i++){
            scoreEntry &e = highScores[i];
            table->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
            table->setItem(i, 1, new QTableWidgetItem(e.playerName));
            table->setItem(i, 2, new QTableWidgetItem(e.difficulty));
            table->setItem(i, 3, new QTableWidgetItem(QString::number(e.seconds)));
            table->setItem(i, 4, new QTableWidgetItem(QString::number(e.steps)));
            table->setItem(i, 5, new QTableWidgetItem(e.timestamp.toString("yyyy-MM-dd hh:mm:ss")));
        }
    }

    mainLayout->addWidget(table);

    // 底部按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *clearBtn = new QPushButton("清除所有记录");
    QPushButton *closeBtn = new QPushButton("关闭");
    buttonLayout->addStretch();
    buttonLayout->addWidget(clearBtn);
    buttonLayout->addWidget(closeBtn);
    mainLayout->addLayout(buttonLayout);

    // 清除按钮功能
    connect(clearBtn, &QPushButton::clicked, [&]() {
        QMessageBox::StandardButton reply = QMessageBox::question(
            &dialog, "确认清除", "确定要清除所有历史最佳成绩吗？此操作不可恢复。",
            QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::Yes) {
            highScores.clear();
            saveHighScores();
            dialog.accept();          // 关闭当前对话框
            showHighScores();         // 重新打开刷新后的表格
        }
    });

    connect(closeBtn, &QPushButton::clicked, &dialog, &QDialog::accept);

    dialog.exec();

}

void MainWindow::showHint()
{
    if (m_hintActive) return;
    if (waiting) return;
    if(firstIndex != -1) return;

    if (m_hintRemaining <= 0) {
        QMessageBox::information(this, "提示", "本局游戏的提示次数已用完！");
        return;
    }

    // 收集未匹配且未翻开的卡片
    QVector<int> candidates;
    for (int i = 0; i < cards.size(); ++i) {
        if (!matched[i] && !revealed[i]) {
            candidates.append(i);
        }
    }
    if (candidates.size() < 2) {
        QMessageBox::information(this, "提示", "没有可提示的卡片了，继续努力吧！");
        return;
    }

    // 寻找一对相同 pairId 的未匹配卡片
    int first = -1, second = -1;
    for (int i = 0; i < candidates.size(); ++i) {
        int id1 = candidates[i];
        for (int j = i + 1; j < candidates.size(); ++j) {
            int id2 = candidates[j];
            if (pairIds[id1] == pairIds[id2]) {
                first = id1;
                second = id2;
                break;
            }
        }
        if (first != -1) break;
    }

    if (first == -1) {
        QMessageBox::information(this, "提示", "没有找到可配对的卡片？");
        return;
    }

    // 消耗提示次数
    m_hintRemaining--;
    if (m_hintButton) {
        m_hintButton->setText(QString("💡%1").arg(m_hintRemaining));
        m_hintButton->setToolTip(QString("提示剩余 %1 次").arg(m_hintRemaining));
        if (m_hintRemaining == 0) {
            m_hintButton->setEnabled(false);
            m_hintButton->setStyleSheet(
                "QPushButton {"
                "    background: #CCCCCC;"
                "    border-radius: 35px;"
                "    border: 2px solid #999999;"
                "    font-size: 32px;"
                "    font-weight: bold;"
                "    color: #666666;"
                "}"
                );
        }
    }

    // 灯泡闪烁提示
    m_hintActive = true;
    QPushButton *btn1 = cards[first];
    QPushButton *btn2 = cards[second];

    auto createBulb = [this](QPushButton *btn) -> QLabel* {
        QPoint topLeft = btn->mapTo(gamePage, QPoint(0, 0));
        QPoint bulbPos = topLeft + QPoint(-25, -25);
        QLabel *bulb = new QLabel(gamePage);
        bulb->setText("💡");
        bulb->setAlignment(Qt::AlignCenter);
        bulb->setStyleSheet(
            "font-size: 32px;"
            "font-weight: bold;"
            "color: red;"
            "background: transparent;"
            );
        bulb->adjustSize();
        bulb->move(bulbPos);
        bulb->show();
        bulb->raise();
        return bulb;
    };

    QLabel *bulb1 = createBulb(btn1);
    QLabel *bulb2 = createBulb(btn2);

    QGraphicsOpacityEffect *opacity1 = new QGraphicsOpacityEffect(bulb1);
    QGraphicsOpacityEffect *opacity2 = new QGraphicsOpacityEffect(bulb2);
    bulb1->setGraphicsEffect(opacity1);
    bulb2->setGraphicsEffect(opacity2);

    QPropertyAnimation *anim1 = new QPropertyAnimation(opacity1, "opacity");
    QPropertyAnimation *anim2 = new QPropertyAnimation(opacity2, "opacity");

    anim1->setDuration(900);
    anim2->setDuration(900);
    anim1->setKeyValueAt(0.0, 1.0);
    anim1->setKeyValueAt(0.33, 0.0);
    anim1->setKeyValueAt(0.66, 1.0);
    anim1->setKeyValueAt(1.0, 0.0);
    anim2->setKeyValueAt(0.0, 1.0);
    anim2->setKeyValueAt(0.33, 0.0);
    anim2->setKeyValueAt(0.66, 1.0);
    anim2->setKeyValueAt(1.0, 0.0);

    connect(anim1, &QPropertyAnimation::finished, [bulb1, bulb2, this]() {
        bulb1->deleteLater();
        bulb2->deleteLater();
        m_hintActive = false;
    });

    anim1->start();
    anim2->start();
}




