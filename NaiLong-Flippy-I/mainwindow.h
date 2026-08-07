#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>  //主窗口基类
#include <QPushButton> //按钮控件
#include <QLabel>  //文本图片标签
#include <QRadioButton>  //单选按钮
#include <QVBoxLayout>  //垂直布局管理器
#include <QHBoxLayout>  //水平布局管理器
#include <QGridLayout>  //网格布局管理器
#include <QStackedWidget> //堆叠窗口部件
#include <QWidget>  //所有ui控件的基类
#include <QTimer>  //定时器类
#include <QVector>
#include <QSettings>  //保存和恢复程序的运行状态、配置参数
#include <QDateTime>  //日期时间类
#include <QHeaderView>  //表格表头视图
#include <QTableWidgetItem>  //表格单元格项
#include <QTableWidget>  //表格控件
#include <QDialog>  //对话框基类
#include <QSoundEffect>
#include <QProgressBar>
#include <QPropertyAnimation>
#include <QResizeEvent>
#include <QParallelAnimationGroup>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void onStartClicked(); //点击开始按钮
    void onConfirmClicked();  //点击确认开始
    void onBackClicked();  //点击返回按钮
    void onGameBackClicked(); //点击游戏页的返回按钮

    void onCardClicked();  //点击卡片时
    void onMatchTimeout();  //配对失败延迟后翻回背面
    void onGameTimerout();  //计时器每秒更新
    void onViewHighScores();  //查看最佳成绩

private:
    QStackedWidget *stackedWidget; //界面切换容器

    //第0页，开始主界面
    QWidget *mainPage;  //中央控件
    QLabel *titleLabel; //标题
    QPushButton *startBtn;
    QPushButton *highScoreBtn;



    //第1页，难度选择
    QWidget *difficultyPage;  //难度选择界面中央控件
    QLabel *difficultyTitle;  //难度标题标签
    QRadioButton *easyBtn;
    QRadioButton *mediumBtn;
    QRadioButton *hardBtn;
    QRadioButton *randomBtn;
    QRadioButton *customBtn;
    QPushButton *confirmBtn;
    QPushButton *backBtn;

    //第2页，游戏界面
    QWidget *gamePage;  //游戏页中央控件
    QGridLayout *gameLayout;  //卡片网格布局
    QPushButton *gameBackBtn;
    QLabel *timerLabel;  //显示游戏用时
    QLabel *stepLabel;  //显示步数

    QPixmap backPixmap;  //背面图片
    QVector<QPixmap> frontPixmaps;   // 正面图片列表
    void loadImages();               // 加载所有图片

    QProgressBar *progressBar;   // 配对进度条
    QLabel       *gifLabel;      // 显示奶龙动图的标签
    QPropertyAnimation *dragonAnimation;   // 移动动画
    void updateDragonPosition(int pairedCount);  // 更新奶龙位置函数声明

    //游戏数据
    int rows,cols;  //行数、列数
    int totalPairs;  //总配对数
    QVector<QPushButton*> cards;  //所有卡片按钮的指针列表
    QVector<int> pairIds;  //每张卡片的配对id（相同id为一对）
    QVector<bool> matched;  //卡片是否配对成功（已消除）
    QVector<bool> revealed;  //卡片是否朝上（翻开状态）
    int firstIndex;  //翻开的第一张卡片索引，-1表示无
    bool waiting;  //等待动画延迟中，禁止点击
    QTimer *matchTimer;  //配对失败延迟定时器
    int retIdx1,retIdx2;  //延迟后需要翻回的卡片索引
    int matchedCount;  //已配对数

    QTimer *gameTimer;  //计时器
    int elapsedSeconds;  //已用秒数
    int stepCount;  //步数计数

    void setupGame(int r,int c);  //初始化游戏
    void clearGame();  //清空游戏
    void revealCard(int idx);  //翻开卡片
    void hideCard(int idx);  //返回背面
    void checkMatch(int idx1,int idx2);  //检查是否配对
    void showMatchAnimation(int idx1, int idx2);  //匹配成功小动画
    void checkVictory();  //检查是否胜利
    void updateTimerDisplay();  //更新时间
    void updateStepDisplay();  //更新步数
    void stopGameTimer();  //停止计时器并重置
    QString getPairSymbol(int pairId);  //根据配对id返回对应图案

    QSoundEffect *clickSound;
    QSoundEffect *failSound;
    QSoundEffect *correctSound;   // 配对成功音效
    QSoundEffect *winSound;

    QPushButton *m_hintButton;          // 提示按钮
    bool m_hintActive;                  // 防止连续点击
    int  m_hintRemaining;               // 本局剩余提示次数
    void showHint();                    // 提示功能函数
    void updateHintButtonPosition();    // 更新按钮位置

    //历史成绩记录
    struct scoreEntry{  //单条成绩
        QString difficulty;
        int seconds;
        int steps;
        QDateTime timestamp;
        QString playerName;
    };
    const int maxScoreNumber = 10;
    QList<scoreEntry> highScores;  //所有成绩
    QString defaultPlayerName;  //默认玩家名
    QString getPlayerName();  //输入玩家名对话框
    void loadHighScores();  //加载历史成绩
    void saveHighScores();  //保存历史成绩
    bool isHighScore(int seconds, int steps);  //检查是否进入成绩
    void addHighScore(int rows, int cols, int seconds, int steps,QString &playerName);  //加入
    QString formatDifficulty(int rows, int cols);  //格式化
    void showHighScores();  //显示

};
#endif // MAINWINDOW_H
